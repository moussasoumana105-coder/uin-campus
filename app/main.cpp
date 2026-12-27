#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/ue.hpp"
#include "uincampus/version.hpp"
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

[[nodiscard]] double arrondir2(double valeur)
{
    return std::round(valeur * 100.0) / 100.0;
}

[[nodiscard]] uin::UE saisirUE(int numero)
{
    std::cout << "\nUE " << numero << '\n';
    std::string code = uin::lireTexte("Code : ");
    std::string intitule = uin::lireTexte("Intitulé : ");
    const int credits = uin::lireEntier("Crédits (1 à 30) : ", 1, 30);
    const int coefficient = uin::lireEntier("Coefficient (1 à 10, 0 égal aux crédits) : ", 0, 10);
    if (coefficient == 0) {
        return uin::UE{std::move(code), std::move(intitule), credits};
    }
    return uin::UE{std::move(code), std::move(intitule), credits, static_cast<double>(coefficient)};
}

void afficherReleve(const uin::Etudiant& etudiant)
{
    std::cout << "\n--- Relevé : " << etudiant.nomComplet() << " (" << etudiant.matricule()
              << ") ---\n";
    for (const auto& res : etudiant.resultats()) {
        std::cout << res.ue.code() << " : " << res.note.valeur() << " (coef "
                  << res.ue.coefficient() << ")\n";
    }
}

void afficherClassement(const uin::Promotion& promotion)
{
    std::cout << "\n================================================================\n";
    std::cout << "Classement — " << promotion.nom() << " (" << promotion.effectif()
              << " étudiant(s))\n";
    std::cout << "================================================================\n";
    int rang{1};
    for (const uin::Etudiant* e : promotion.classement()) {
        std::cout << std::setw(3) << rang++ << ". " << std::left << std::setw(32) << e->nomComplet()
                  << std::right << std::setw(6) << std::fixed << std::setprecision(2)
                  << arrondir2(e->moyenne()) << ' ' << uin::libelle(e->mention()) << '\n';
    }
}

} // namespace

int main()
{
    try {
        std::cout << "UIN-Campus " << uin::version() << " — Saisie d'une promotion\n\n";
        uin::Promotion promotion{uin::lireTexte("Nom de la promotion : ")};

        const int nbUE = uin::lireEntier("Nombre d'UE du semestre (1 à 30) : ", 1, 30);
        std::vector<uin::UE> ues;
        ues.reserve(static_cast<std::size_t>(nbUE));
        for (int i{1}; i <= nbUE; ++i) {
            ues.push_back(saisirUE(i));
        }

        const int nbEtudiants = uin::lireEntier("\nNombre d'étudiants (1 à 100) : ", 1, 100);
        for (int i{1}; i <= nbEtudiants; ++i) {
            std::cout << "\nÉtudiant " << i << '\n';
            uin::Identite identite{
                .matricule = uin::lireTexte("Matricule : "),
                .nom = uin::lireTexte("Nom : "),
                .prenom = uin::lireTexte("Prénom : "),
            };
            uin::Etudiant etudiant{std::move(identite)};
            for (const uin::UE& ue : ues) {
                const double note = uin::lireNote("Note en " + ue.code() + " : ");
                etudiant.enregistrerResultat(ue, uin::Note{note});
            }
            try {
                promotion.inscrire(std::move(etudiant));
            } catch (const std::invalid_argument& e) {
                std::cerr << e.what() << " — étudiant ignoré\n";
            }
        }

        for (const uin::Etudiant& e : promotion.etudiants()) {
            afficherReleve(e);
        }
        afficherClassement(promotion);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
