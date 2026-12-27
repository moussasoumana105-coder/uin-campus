#include "uincampus/etudiant.hpp"
#include "uincampus/note.hpp"
#include "uincampus/ue.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>
#include <limits>
#include <string>
#include <utility>

namespace {

std::string lireTexte(const char* invite)
{
    std::cout << invite;
    std::string ligne;
    std::getline(std::cin >> std::ws, ligne);
    return ligne;
}

int lireEntier(const char* invite, int minVal, int maxVal)
{
    int v = 0;
    while (true) {
        std::cout << invite;
        if (std::cin >> v && v >= minVal && v <= maxVal) {
            return v;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Valeur invalide.\n";
    }
}

double lireNote(const char* invite)
{
    double v = 0.0;
    while (true) {
        std::cout << invite;
        if (std::cin >> v) {
            return v;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Note invalide.\n";
    }
}

uin::UE saisirUE(int numero)
{
    std::cout << "\nUE " << numero << '\n';
    std::string code = lireTexte("Code : ");
    std::string intitule = lireTexte("Intitulé : ");
    const int credits = lireEntier("Crédits (1 à 30) : ", 1, 30);
    const int coefficient = lireEntier("Coefficient (1 à 10, 0 égal aux crédits) : ", 0, 10);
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

} // namespace

int main()
{
    try {
        std::cout << "UIN-Campus — Relevé d'un étudiant\n\n";
        uin::Identite identite{
            .matricule = lireTexte("Matricule : "),
            .nom = lireTexte("Nom : "),
            .prenom = lireTexte("Prénom : "),
        };
        uin::Etudiant etudiant{std::move(identite)};
        const int nbUE = lireEntier("Nombre d'UE (1 à 30) : ", 1, 30);
        for (int i{1}; i <= nbUE; ++i) {
            const uin::UE ue = saisirUE(i);
            const double val = lireNote("Note : ");
            etudiant.enregistrerResultat(ue, uin::Note{val});
        }
        afficherReleve(etudiant);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
