#include "uincampus/enseignant.hpp"
#include <algorithm>
#include <utility>
#if defined(__has_include)
#  if __has_include(<format>)
#    define UIN_HAS_STD_FORMAT 1
#    include <format>
#  endif
#endif
#if !defined(UIN_HAS_STD_FORMAT)
#  include <sstream>
#endif

namespace uin {

std::string_view libelle(Grade grade) {
    using enum Grade;
    switch (grade) {
        case Assistant:
            return "Assistant";
        case MaitreAssistant:
            return "Maitre-assistant";
        case MaitreDeConferences:
            return "Maitre de conferences";
        case Professeur:
            return "Professeur titulaire";
    }
    return "Inconnu";
}

std::string_view titre(Grade grade) {
    using enum Grade;
    switch (grade) {
        case Assistant:
            return "";
        case MaitreAssistant:
        case MaitreDeConferences:
            return "Dr";
        case Professeur:
            return "Pr";
    }
    return "";
}

Enseignant::Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite)
    : Personne{std::move(etatCivil)},
      grade_{grade},
      specialite_{std::move(specialite)} {
    verifierNonVide(specialite_, "La specialite");
}

std::string Enseignant::nomComplet() const {
    const std::string_view t = titre(grade_);
    if (t.empty()) {
        return Personne::nomComplet();
    }
#if defined(UIN_HAS_STD_FORMAT)
    return std::format("{} {}", t, Personne::nomComplet());
#else
    std::ostringstream oss;
    oss << t << ' ' << Personne::nomComplet();
    return oss.str();
#endif
}

void Enseignant::attribuerUE(std::string codeUE) {
    verifierNonVide(codeUE, "Le code de l'UE");
    if (!assure(codeUE)) {
        uesAssurees_.push_back(std::move(codeUE));
    }
}

bool Enseignant::assure(std::string_view codeUE) const {
    return std::find(uesAssurees_.begin(), uesAssurees_.end(), codeUE) != uesAssurees_.end();
}

} // namespace uin
