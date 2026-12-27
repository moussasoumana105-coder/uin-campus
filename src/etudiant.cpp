#include <cassert>
#include <algorithm>
#include "uincampus/etudiant.hpp"
#include <stdexcept>
#include <string>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite) : identite_{std::move(identite)}
{
    if (identite_.matricule.texte().empty()) {
        throw std::invalid_argument("Étudiant : le matricule est obligatoire");
    }
    if (identite_.nom.empty() || identite_.prenom.empty()) {
        throw std::invalid_argument("Étudiant " + identite_.matricule.texte() +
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

void Etudiant::enregistrerResultat(UE ue, Note note)
{
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue.code() == ue.code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}

double Etudiant::moyenne() const
{
    if (resultats_.empty()) {
        return 0.0;
    }
    double sommeNotes{0.0};
    double sommeCoefs{0.0};
    for (const ResultatUE& res : resultats_) {
        const double coef = res.ue.coefficient();
        sommeNotes += res.note.valeur() * coef;
        sommeCoefs += coef;
    }
    return (sommeCoefs > 0.0) ? (sommeNotes / sommeCoefs) : 0.0;
}

Mention Etudiant::mention() const
{
    return mentionPour(moyenne());
}

} // namespace uin

namespace uin {

const ResultatUE& Etudiant::meilleurResultat() const {
    assert(aDesResultats() && "Etudiant::meilleurResultat(): aucun resultat");
    return *std::ranges::max_element(resultats_, {}, &ResultatUE::note);
}

} // namespace uin
