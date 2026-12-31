import javax.swing.*;
import java.awt.event.ActionEvent;

public class Main {

    public static JFrame frame;
    public static JPanel startPanel;

    static void main() {
        inizializeFrame();
        inizializeStartPanel();
        startPanel.setVisible(true);
    }

    private static void inizializeStartPanel() {
        startPanel = new JPanel();
        JButton misuraDiretta = new JButton("Misura diretta");
        misuraDiretta.setBounds(10, 10, 60, 20);
        startPanel.add(misuraDiretta);
        misuraDiretta.addActionListener(Main::mostraMisuraDiretta);
        misuraDiretta.setVisible(true);
        frame.add(startPanel);
    }

    private static void mostraMisuraDiretta(ActionEvent ignoredE) {
        IO.println("Cliccato");
    }

    /// Inizializza l'oggetto {@code frame} ovvero la finestra di dialogo,
    /// e ne imposta la dimensione
    private static void inizializeFrame() {
        frame = new JFrame();
        frame.setSize(800, 800);
        frame.setVisible(true);
    }
}
