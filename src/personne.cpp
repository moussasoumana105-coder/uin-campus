#include "uincampus/personne.hpp"
#include <stdexcept>
#include <string>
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

Personne::Personne(EtatCivil etatCivil) : etatCivil_{std::move(etatCivil)} {
    verifierNonVide(etatCivil_.nom, "Le nom");
    verifierNonVide(etatCivil_.prenom, "Le prenom");
}

std::string Personne::nomComplet() const {
#if defined(UIN_HAS_STD_FORMAT)
    return std::format("{} {}", prenom(), nom());
#else
    std::ostringstream oss;
    oss << prenom() << ' ' << nom();
    return oss.str();
#endif
}

void Personne::verifierNonVide(std::string_view valeur, std::string_view description) {
    if (valeur.find_first_not_of(" \t\r\n") == std::string_view::npos) {
#if defined(UIN_HAS_STD_FORMAT)
        throw std::invalid_argument(std::format("{} est obligatoire", description));
#else
        std::ostringstream oss;
        oss << description << " est obligatoire";
        throw std::invalid_argument(oss.str());
#endif
    }
}

} // namespace uin

#include <type_traits>
static_assert(std::is_abstract_v<uin::Personne>);
static_assert(std::has_virtual_destructor_v<uin::Personne>);
static_assert(!std::is_copy_constructible_v<uin::Personne>);
