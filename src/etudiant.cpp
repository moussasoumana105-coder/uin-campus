#include "uincampus/etudiant.hpp"
#include <stdexcept>
#include <string>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)}
{
    if (identite_.matricule.empty()) {
        throw std::invalid_argument("Étudiant : le matricule est obligatoire");
    }
    if (identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument("Étudiant " + identite_.matricule +
                                    " : le nom et le prénom sont obligatoires");
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite))
{
    for (const auto& [ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

std::string Etudiant::nomComplet() const
{
    return identite_.prenom + " " + identite_.nom;
}

void Etudiant::enregistrerResultat(const UE& ue, Note note)
{
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue.code() == ue.code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{.ue = ue, .note = note});
}

} // namespace uin
