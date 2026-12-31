#include <iostream>
#include <string>
#include <iterator>
#include <vector>
#include <stdexcept>
#include <algorithm>

void erroreRelativo(double valoreAtteso, double incertezza) {
      double erroreRelativo = incertezza/valoreAtteso;
      std::cout << "L'errore relativo di essa è Δx/x̄, quindi " << incertezza << "/" << valoreAtteso <<", ovvero " << erroreRelativo << "\n";
      std::cout << "L'errore percentuale è l'errore relativo * 100: " << erroreRelativo*100 << "%\n";
}
void misuraDiretta() {
    std::cout <<"Inserisci la sensibilita dello strumento\n";
        double sensibilita;
        std::cin >> sensibilita;
        std::cin.ignore(1000,'\n');
        std::cout << "Ottimo! adesso inserisci il valore, o i valori, che vuoi misurare,\nnel caso di misure ripetute, inseriscile una ad una premendo invio ogni volta, \npoi premi invio 2 volte\n";
        std::vector<double> misure;
        try{
        while(true) {
            std::string misura;
            std::getline(std::cin,misura);
            misure.push_back(std::stod(misura));
        }
        }catch(const std::invalid_argument &e) {
            if(std::size(misure) < 1) {
                std::cout << "Nessuna misura inserita";
            }else if(std::size(misure) >10) {
                std::cout << "Le misure inserite sono maggiori di 10,\nnon so come procedere";
            }else if(std::size(misure) <2) {
                std::cout << "Il risultato della misurazione è:\n ("<< misure[0] <<" ± "<< sensibilita << ")\n";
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
                std::cout << "Usiamo la più grande fra la semidispersione " << semidispersione << "\ne la sensibilità " << sensibilita << "\n il valore atteso è "<<media<<"\n";
                double erroreAssoluto = std::max(semidispersione,sensibilita);
                std::cout << "Il risultato della misura è ("<< media << " ± " << erroreAssoluto << "\n";
                erroreRelativo(media, erroreAssoluto);
            }
        }
}

int main() {
    std::cout << "Vuoi una misura diretta o indiretta? \n Rispondi con 'diretta' o 'indiretta'\n";
    std::string risposta;
    std::cin >> risposta;
    int r = risposta == "diretta" ? 0: risposta == "indiretta"?1:2;
    if(r == 2) {
        std::cout << "Risposta sconosciuta\n";
    }
    if(r == 0) {
        misuraDiretta();
    } 
    std::cout << "Vuoi fare un altra misura? (Si/No)\n";
    std::string continuare;
    std::cin >> continuare;
    if(continuare == "Si" || continuare == "Sì" || continuare == "si" || continuare == "sì") {
        main();
    }
    return 0;
}
