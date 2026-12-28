#include "uincampus/etudiant.hpp"

#include <algorithm>
#include <cassert>
#include <stdexcept>
#include <utility>

namespace uin {

Etudiant::Etudiant(Identite identite)
    : Personne{EtatCivil{.nom = std::move(identite.nom), .prenom = std::move(identite.prenom)}},
      matricule_{std::move(identite.matricule)} {
    if (matricule_.texte().empty()) {
        throw std::invalid_argument("Le matricule est obligatoire");
    }
}

Etudiant::Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats)
    : Etudiant(std::move(identite)) {
    for (const auto& [ue, note] : resultats) {
        enregistrerResultat(ue, note);
    }
}

void Etudiant::enregistrerResultat(std::shared_ptr<const UE> ue, Note note) {
    if (!ue) { throw std::invalid_argument("Etudiant::enregistrerResultat: UE absente"); }
    for (ResultatUE& resultat : resultats_) {
        if (resultat.ue->code() == ue->code()) {
            resultat.note = note;
            return;
        }
    }
    resultats_.push_back(ResultatUE{.ue = std::move(ue), .note = note});
}

const ResultatUE& Etudiant::meilleurResultat() const {
    assert(aDesResultats() && "Etudiant::meilleurResultat(): aucun resultat");
    return *std::max_element(
        resultats_.begin(),
        resultats_.end(),
        [](const ResultatUE& a, const ResultatUE& b) { return a.note < b.note; }
    );
}

double Etudiant::moyenne() const {
    if (resultats_.empty()) {
        return 0.0;
    }
    double sommeNotes{0.0};
    double sommeCoefs{0.0};
    for (const ResultatUE& res : resultats_) {
        const double coef = res.ue->coefficient();
        sommeNotes += res.note.valeur() * coef;
        sommeCoefs += coef;
    }
    return (sommeCoefs > 0.0) ? (sommeNotes / sommeCoefs) : 0.0;
}

int Etudiant::creditsObtenus() const {
    int total{0};
    for (const ResultatUE& res : resultats_) {
        if (res.note.estValidante()) {
            total += res.ue->credits();
        }
    }
    return total;
}

int Etudiant::creditsInscrits() const {
    int total{0};
    for (const ResultatUE& res : resultats_) {
        total += res.ue->credits();
    }
    return total;
}

Mention Etudiant::mention() const {
    return mentionPour(moyenne());
}

} // namespace uin
