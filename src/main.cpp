#include <iostream>
#include <string>
#include <iterator>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <cmath>
#include <format>
#include <iomanip>
#include <sstream>

bool arrotonda = true;


double stprecision(double incertezza) {
    std::stringstream str;
    str << std::setprecision(1) << incertezza << std::defaultfloat;
    return std::stod(str.str());
}
std::string replaceNotazione(std::string input) {
    std::string output;
    for(char c: input) {
        if(c == '+') continue;
        if(c == 'e') output += "*10^";
        else output += c;
    }
    return output;
}
std::string replaceNotazione(double input) {
    return replaceNotazione(std::format("{}", input));
}
std::string incertezzaArr(double incertezza) {
   return arrotonda ? replaceNotazione(stprecision(incertezza)):std::format("{}",incertezza);
}
int cifreDecimali(double numero) {
    std::string cifre= std::format("{:.15f}", numero);
    cifre.erase(cifre.find_last_not_of('0')+1);
    int indexVirgola = cifre.find('.'); 
    return cifre.size()-1-indexVirgola;
}
std::string valoreAttesoArr(double valoreAtteso, double incertezza) {
    if(arrotonda) {
    std::stringstream str;
    str << std::fixed << std::setprecision(cifreDecimali(stprecision(incertezza))) << valoreAtteso << std::defaultfloat;
    return replaceNotazione(str.str());
    }else return std::format("{}", valoreAtteso);
}
std::string misura(double valoreAtteso, double incertezza) {
    std::stringstream str;
    str  << "(" << valoreAttesoArr(valoreAtteso, incertezza) << " ± " << incertezzaArr(incertezza) << ")";
    return str.str();
}
double calcolaErroreRelativo(double valoreAtteso, double incertezza) {
    if(valoreAtteso == 0) {
        std::cout  << "Il valore atteso è 0, l'errore relativo non è definito";
        throw std::invalid_argument("Il valore atteso non può essere 0");
    }
    return incertezza/valoreAtteso;
}
void erroreRelativo(double valoreAtteso, double incertezza) {
    double erroreRelativo = calcolaErroreRelativo(valoreAtteso, incertezza);
      std::cout << "L'errore relativo di essa è Δx/x̄, quindi " << incertezzaArr(incertezza) << "/" << valoreAttesoArr(valoreAtteso, incertezza) <<", ovvero " << replaceNotazione(erroreRelativo) << "\n";
      std::cout << "L'errore percentuale è l'errore relativo * 100: " << erroreRelativo*100 << "%\n";
}
double ottieniDouble() {
    std::string datoString;
    std::getline(std::cin, datoString);
    std::replace(datoString.begin(), datoString.end(), ',','.');
    try{
        return std::stod(datoString);
    }catch(std::invalid_argument &e) {
        std::cout << "Valore invalido!\n";
    }
    return 0;
}
void misuraDiretta() {
    std::cout <<"Inserisci la sensibilita dello strumento\n";
        double sensibilita = ottieniDouble();
        std::cin.ignore(1000, '\n');
        std::cout << "Ottimo! adesso inserisci il valore, o i valori, che vuoi misurare,\nnel caso di misure ripetute, inseriscile una ad una premendo invio ogni volta, \npoi premi invio 2 volte\n";
        std::vector<double> misure;
        try{
        while(true) {
            std::string misura;
            std::getline(std::cin, misura);
            misure.push_back(std::stod(misura));
        }
        }catch(const std::invalid_argument &e) {
            if(std::size(misure) < 1) {
                std::cout << "Nessuna misura inserita\n";
            }else if(std::size(misure) >10) {
                std::cout << "Le misure inserite sono maggiori di 10,\nnon so come procedere\n";
            }else if(std::size(misure) <2) {
                std::cout << "Il risultato della misurazione è:\n" << misura(misure[0], sensibilita) << "\n"; 
                erroreRelativo(misure[0], sensibilita);
            }else{
                double media = 0;
                double minValore = misure[0];
                double maxValore = misure[0];
                for(double misura:misure) {
                    media+=misura;
                    if(misura <= minValore) minValore = misura;
                    if(misura >= maxValore) maxValore = misura;
                }
                media /= std::size(misure);
                double semidispersione = (maxValore-minValore)/2;
                std::cout << "Usiamo la più grande fra la semidispersione " << replaceNotazione(semidispersione) << "\ne la sensibilità " << replaceNotazione(sensibilita) << "\n il valore atteso è "<<replaceNotazione(media)<<"\n";
                double erroreAssoluto = std::max(semidispersione,sensibilita);
                std::cout << "Il risultato della misura è "<< misura(media, erroreAssoluto) << "\n";
                erroreRelativo(media, erroreAssoluto);
            }
        }
}
void misuraIndiretta() {
    std::cout << "Inserire valore atteso della prima misura, poi premere invio\n";
    double valoreAttesoA = ottieniDouble();
    std::cout << "Inserire errore assoluto della prima misura, poi premere invio\n";
    double erroreAssolutoA = ottieniDouble();

     std::cout << "Inserire valore atteso della seconda misura, poi premere invio\n";
    double valoreAttesoB = ottieniDouble();
    std::cout << "Inserire errore assoluto della secondamisura, poi premere invio\n";
    double erroreAssolutoB = ottieniDouble();

    std::cout << "Vuoi fare un'addizione (+), una sottrazione (-) una moltiplicazione (*) o un divisione (/)?\n";
    std::string operazione;
    std::cin >> operazione;
    if(operazione == "+" || operazione == "addizione") {
        double valoreAttesoTot = valoreAttesoA+valoreAttesoB;
        double erroreAssolutoTot = erroreAssolutoA+erroreAssolutoB;
        std::cout << misura(valoreAttesoA, erroreAssolutoA)<<" + "
        << misura(valoreAttesoB, erroreAssolutoB)<<" = " << misura(valoreAttesoTot, erroreAssolutoTot)<<"\n";
    } else if(operazione == "-" || operazione == "sottrazione") {
        double valoreAttesoTot = valoreAttesoA-valoreAttesoB;
        double erroreAssolutoTot = erroreAssolutoA+erroreAssolutoB;
        std::cout <<misura(valoreAttesoA, erroreAssolutoA)<<" - "
        << misura(valoreAttesoB, erroreAssolutoB)<<" = " << misura(valoreAttesoTot, erroreAssolutoTot)<<"\n";
    } else if(operazione == "*" || operazione == "moltiplicazione") {
        double valoreAttesoTot = valoreAttesoA*valoreAttesoB;
        double erroreAssolutoTot = (calcolaErroreRelativo(valoreAttesoA, erroreAssolutoA)+calcolaErroreRelativo(valoreAttesoB,erroreAssolutoB))*valoreAttesoTot;
        std::cout <<misura(valoreAttesoA, erroreAssolutoA)<<" * "
        << misura(valoreAttesoB, erroreAssolutoB)<<" = " << misura(valoreAttesoTot, erroreAssolutoTot)<<"\n";
    } else if(operazione == "/" || operazione == "divisione") {
        double valoreAttesoTot = valoreAttesoA/valoreAttesoB;
        double erroreAssolutoTot = (calcolaErroreRelativo(valoreAttesoA, erroreAssolutoA)+calcolaErroreRelativo(valoreAttesoB,erroreAssolutoB))*valoreAttesoTot;
        std::cout <<misura(valoreAttesoA, erroreAssolutoA)<<" / "
        << misura(valoreAttesoB, erroreAssolutoB)<<" = " << misura(valoreAttesoTot, erroreAssolutoTot)<<"\n";
    }
}
int main(int argc, char *argv[]) {
    using namespace std::string_literals;
    if(argc > 0 && argv[1] == "--noround"s) {
        arrotonda = false;
        std::cout <<"In questa sessione non verranno eseguite arrotondamenti\n";
    }; 
    while(true) {
    std::cout << "Vuoi una misura diretta o indiretta? \nRispondi con 'diretta' o 'indiretta'\n";
    std::string risposta;
    std::cin >> risposta;
    std::cin.ignore(1000,'\n');
    int r = risposta == "diretta" ? 0: risposta == "indiretta"?1:2;
    if(r == 2) {
        std::cout << "Risposta sconosciuta\n";
    }
    if(r == 0) {
        misuraDiretta();
    }else if(r == 1) {
        misuraIndiretta();
    }
    std::cout << "Vuoi fare un altra misura? (Si/No)\n";
    std::string continuare;
    std::cin >> continuare;
        if(continuare != "Si" && continuare != "Sì" && continuare != "si" && continuare != "sì") {
            break;
        }
    }
    return 0;
}