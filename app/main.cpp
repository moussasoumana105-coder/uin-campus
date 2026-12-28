#include "uincampus/persistence.hpp"
#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/etudiant.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/saisie.hpp"
#include "uincampus/uincampus.hpp"
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {
uin::EtatCivil saisirEtatCivil()
{
    return {.nom = uin::lireTexte("Nom : "), .prenom = uin::lireTexte("Prenom : ")};
}
uin::Grade saisirGrade()
{
    std::cout << "1. Assistant 2. Maitre-assistant 3. Maitre de conf. 4. Professeur\n";
    return static_cast<uin::Grade>(uin::lireEntier("Grade (1 a 4) : ", 1, 4) - 1);
}
void afficherSignataire(std::string_view role, const uin::Personne& p)
{
    std::cout << std::left << std::setw(26) << role << p.nomComplet() << '\n';
}
uin::UE saisirUE(int numero)
{
    std::cout << "\nUE " << numero << '\n';
    const std::string code = uin::lireTexte("Code : ");
    const std::string intitule = uin::lireTexte("Intitule : ");
    const int cred = uin::lireEntier("Credits (1 a 30) : ", 1, 30);
    return uin::UE{code, intitule, cred,
                   static_cast<double>(uin::lireEntier("Coefficient (0 a 10) : ", 0, 10))};
}
void afficherReleve(const uin::Etudiant& e, const uin::Enseignant& resp,
                    const uin::Administratif& agent)
{
    std::cout << "\nReleve de " << e.nomComplet() << " (" << e.matricule().texte() << ")\n";
    for (const auto& r : e.resultats())
        std::cout << "  - " << r.ue->code() << " : " << r.note.valeur() << "/20\n";
    std::cout << "  Moyenne : " << std::fixed << std::setprecision(2) << e.moyenne() << '\n';
    std::cout << std::string(72, '-') << '\n';
    afficherSignataire("Visa du responsable :", resp);
    afficherSignataire("Etabli par :", agent);
}
void afficherClassement(const uin::Promotion& promo, const uin::Enseignant& resp)
{
    std::cout << '\n' << std::string(64, '=') << "\nClassement " << promo.nom() << '\n';
    std::cout << "Responsable : " << resp.nomComplet() << " (" << uin::libelle(resp.grade())
              << ")\n";
}
} // namespace
uin::DonneesUIN saisirDonnees()
{
    uin::Promotion promo{uin::lireTexte("Nom de la promotion : ")};
    std::cout << "\nResponsable pedagogique\n";
    auto ec = saisirEtatCivil();
    uin::Enseignant resp{std::move(ec), saisirGrade(), uin::lireTexte("Specialite : ")};
    std::cout << "\nAgent de scolarite\n";
    uin::Administratif agent{saisirEtatCivil(), "Scolarite", uin::lireTexte("Fonction : ")};
    uin::Semestre semestre{uin::lireTexte("Semestre : ")};
    const int nbUE = uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);
    for (int i = 1; i <= nbUE; ++i) semestre.ajouterUE(saisirUE(i));
    int dernier = 0;
    const int nb = uin::lireEntier("\nNombre d'etudiants (1 a 100) : ", 1, 100);
    for (int i = 1; i <= nb; ++i) {
        std::string m;
        do { m = uin::lireTexte("Matricule (UIN-2026-001) : "); }
        while (!uin::Matricule::estValide(m));
        const uin::Matricule mat{m};
        if (mat.annee() == 2026 && mat.numero() > dernier) dernier = mat.numero();
        uin::Identite id{.matricule = mat, .nom = uin::lireTexte("Nom : "),
                         .prenom = uin::lireTexte("Prenom : ")};
        uin::Etudiant etu{std::move(id)};
        for (const auto& ue : semestre.ues()) {
            const int v = uin::lireEntier("Note " + ue->code() + " : ", 0, 20);
            etu.enregistrerResultat(ue, uin::Note{static_cast<double>(v)});
        }
        promo.inscrire(std::move(etu));
    }
    return {std::move(semestre), std::move(promo), std::move(resp), std::move(agent),
            uin::Matricule::Generateur{2026, dernier}};
}
int main(int argc, char* argv[])
{
    std::string json, csv;
    for (int i = 1; i < argc; ++i) {
        const std::string opt = argv[i];
        if (opt == "--donnees" && i + 1 < argc) json = argv[++i];
        else if (opt == "--export-csv" && i + 1 < argc) csv = argv[++i];
        else {
            std::cout << "Options : --donnees F.json  --export-csv F.csv\n";
            return opt == "--aide" ? 0 : 1;
        }
    }
    try {
        auto d = (!json.empty() && std::filesystem::exists(json))
                     ? uin::charger(json) : saisirDonnees();
        for (const uin::Etudiant& e : d.promotion.etudiants())
            afficherReleve(e, d.responsable, d.agent);
        afficherClassement(d.promotion, d.responsable);
        if (!json.empty()) uin::sauvegarder(d, json);
        if (!csv.empty()) uin::exporterNotesCsv(d.promotion, csv);
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
        return 1;
    }
}
