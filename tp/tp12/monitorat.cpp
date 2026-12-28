#include <iostream>
#include <optional>
#include <string>

struct ContratMonitorat {
    std::string ue;
    int heuresSemaine;
};

struct Etudiant {
    std::string nom;
    std::optional<ContratMonitorat> contrat;

    void signerContrat(std::string ue, int heures) {
        contrat = ContratMonitorat{std::move(ue), heures};
    }
    void terminerContrat() { contrat.reset(); }
    bool estMoniteur() const { return contrat.has_value(); }
};
int main() {
    Etudiant e{"Amina", std::nullopt};
    std::cout << "Moniteur ? " << e.estMoniteur() << '\n';
    e.signerContrat("INFO-201", 6);
    std::cout << "Moniteur ? " << e.estMoniteur() << " (" << e.contrat->ue << ", " << e.contrat->heuresSemaine << "h)\n";
    e.terminerContrat();
    std::cout << "Moniteur ? " << e.estMoniteur() << '\n';
}
