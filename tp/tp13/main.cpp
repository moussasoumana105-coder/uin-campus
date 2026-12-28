#include "notificateur.hpp"
#include <iostream>
#include <memory>
#include <vector>

int main() {
    std::vector<std::unique_ptr<Notificateur>> canaux;
    canaux.push_back(std::make_unique<NotificateurSMS>());
    canaux.push_back(std::make_unique<NotificateurCourriel>());
    const std::string_view msg = "UIN : resultats disponibles.";

    auto tenter = [&](Notificateur& n, std::string_view dest) {
        try { n.envoyer(dest, msg); }
        catch (const std::exception& e) { std::cerr << "Echec : " << e.what() << '\n'; }
    };

    tenter(*canaux[0], "+22790123456");
    tenter(*canaux[0], "90123456");
    tenter(*canaux[1], "a.moussa@etudiant.uin.ne");
    tenter(*canaux[1], "adresse-invalide");

    std::cout << "\nStatistiques :\n";
    for (const auto& n : canaux) {
        std::cout << "  " << n->canal() << " : " << n->nombreEnvois() << " envoi(s)\n";
    }
    std::cout << "\nAccuses de reception :\n";
    for (const auto& n : canaux) {
        if (const auto* suivi = dynamic_cast<const AvecAccuseReception*>(n.get())) {
            std::cout << "  " << n->canal() << " : recu = "
                      << suivi->accuseRecu("a.moussa@etudiant.uin.ne") << '\n';
        } else {
            std::cout << "  " << n->canal() << " : non pris en charge\n";
        }
    }
}
