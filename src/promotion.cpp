#include "uincampus/promotion.hpp"
#include "uincampus/calculs.hpp"
#include <algorithm>
#include <stdexcept>
#include <utility>

namespace uin {

Promotion::Promotion(std::string nom) : nom_{std::move(nom)} {
    if (nom_.empty()) {
        throw std::invalid_argument("Promotion : le nom ne peut pas etre vide");
    }
}

void Promotion::inscrire(Etudiant etudiant) {
    if (etudiants_.size() >= effectifMax) {
        throw std::length_error("Promotion : effectif maximal atteint");
    }
    if (estInscrit(etudiant.matricule().texte())) {
        throw std::invalid_argument("Promotion : matricule deja inscrit");
    }
    etudiants_.push_back(std::move(etudiant));
}

bool Promotion::estInscrit(std::string_view matricule) const {
    return chercher(matricule) != nullptr;
}

const Etudiant* Promotion::chercher(std::string_view matricule) const {
    for (const auto& etudiant : etudiants_) {
        if (etudiant.matricule() == matricule) {
            return &etudiant;
        }
    }
    return nullptr;
}

Etudiant Promotion::retirer(std::string_view matricule) {
    auto it = std::find_if(etudiants_.begin(), etudiants_.end(),
        [matricule](const Etudiant& etudiant) {
            return etudiant.matricule() == matricule;
        });
    if (it == etudiants_.end()) {
        throw std::out_of_range("Promotion : matricule introuvable");
    }
    Etudiant retire = std::move(*it);
    etudiants_.erase(it);
    return retire;
}

std::vector<Promotion::LigneClassement> Promotion::classement() const {
    std::vector<const Etudiant*> classes;
    classes.reserve(etudiants_.size());
    for (const auto& etudiant : etudiants_) {
        classes.push_back(&etudiant);
    }

    std::stable_sort(classes.begin(), classes.end(),
        [](const Etudiant* a, const Etudiant* b) {
            return a->moyenne() > b->moyenne();
        });

    std::vector<LigneClassement> resultat;
    resultat.reserve(classes.size());

    int rang{0};
    bool aPrecedent{false};
    double moyennePrecedente{0.0};

    for (std::size_t i{0}; i < classes.size(); ++i) {
        const double moyenneCourante = arrondir(classes[i]->moyenne(), 2);
        if (!aPrecedent || moyenneCourante != moyennePrecedente) {
            rang = static_cast<int>(i) + 1;
            moyennePrecedente = moyenneCourante;
            aPrecedent = true;
        }
        resultat.push_back(LigneClassement{rang, classes[i]});
    }

    return resultat;
}

} // namespace uin
