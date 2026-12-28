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
int main()
{
    const std::string nomPromo = uin::lireTexte("Nom de la promotion : ");
    std::cout << "\nResponsable pedagogique\n";
    auto ecResp = saisirEtatCivil();
    const uin::Enseignant resp{std::move(ecResp), saisirGrade(), uin::lireTexte("Specialite : ")};
    std::cout << "\nAgent de scolarite\n";
    const uin::Administratif agent{saisirEtatCivil(), "Scolarite", uin::lireTexte("Fonction : ")};
    const int nbUE = uin::lireEntier("Nombre d'UE (1 a 30) : ", 1, 30);
    std::vector<uin::UE> ues;
    for (int i = 1; i <= nbUE; ++i)
        ues.push_back(saisirUE(i));
    uin::Promotion promo{nomPromo};
    const int nbEtudiants = uin::lireEntier("\nNombre d'etudiants (1 a 100) : ", 1, 100);
    for (int i = 1; i <= nbEtudiants; ++i) {
        uin::Identite id{.matricule = uin::Matricule{uin::lireTexte("Matricule : ")},
                         .nom = uin::lireTexte("Nom : "),
                         .prenom = uin::lireTexte("Prenom : ")};
        uin::Etudiant etu{std::move(id)};
        for (const auto& ue : ues) {
            auto uePartagee = std::make_shared<const uin::UE>(ue);
            const double val =
                static_cast<double>(uin::lireEntier("Note " + ue.code() + " : ", 0, 20));
            etu.enregistrerResultat(uePartagee, uin::Note{val});
            afficherReleve(etu, resp, agent);
            promo.inscrire(std::move(etu));
        }
        afficherClassement(promo, resp);
        return 0;
    }
}
