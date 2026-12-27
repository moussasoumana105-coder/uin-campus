#include <ostream>
#include "uincampus/matricule.hpp"
#include <iomanip>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace uin {
namespace {

constexpr bool estChiffre(char c) noexcept
{
    return c >= '0' && c <= '9';
}

int versEntier(std::string_view chiffres) noexcept
{
    int valeur{0};
    for (char c : chiffres) {
        valeur = valeur * 10 + (c - '0');
    }
    return valeur;
}

std::string formaterMatricule(std::string_view prefixe, int annee, int numero)
{
    std::ostringstream oss;
    oss << prefixe << '-' << std::setw(4) << std::setfill('0') << annee << '-' << std::setw(3)
        << std::setfill('0') << numero;
    return oss.str();
}

} // namespace

bool Matricule::estValide(std::string_view texte)
{
    if (texte.size() != prefixe.size() + 9 || !texte.starts_with(prefixe)) {
        return false;
    }
    const std::string_view suite = texte.substr(prefixe.size());
    if (suite[0] != '-' || suite[5] != '-') {
        return false;
    }
    for (std::size_t i{1}; i < suite.size(); ++i) {
        if (i != 5 && !estChiffre(suite[i])) {
            return false;
        }
    }
    return versEntier(suite.substr(6, 3)) >= 1;
}

Matricule::Matricule(std::string texte) : texte_{std::move(texte)}
{
    if (!estValide(texte_)) {
        throw std::invalid_argument("Matricule invalide (format attendu : " + std::string{prefixe} +
                                    "-AAAA-NNN)");
    }
}

int Matricule::annee() const
{
    return versEntier(std::string_view{texte_}.substr(prefixe.size() + 1, 4));
}

int Matricule::numero() const
{
    return versEntier(std::string_view{texte_}.substr(prefixe.size() + 6, 3));
}

Matricule::Generateur::Generateur(int annee, int dernierNumero)
    : annee_{annee}, dernierNumero_{dernierNumero}
{
    if (annee_ < 1000 || annee_ > 9999) {
        throw std::invalid_argument("Generateur : annee invalide");
    }
    if (dernierNumero_ < 0 || dernierNumero_ > numeroMax) {
        throw std::invalid_argument("Generateur : dernierNumero invalide");
    }
}

Matricule Matricule::Generateur::suivant()
{
    if (dernierNumero_ >= numeroMax) {
        throw std::length_error("Plus aucun numero de matricule disponible pour l'annee");
    }
    ++dernierNumero_;
    return Matricule{formaterMatricule(prefixe, annee_, dernierNumero_)};
}

} // namespace uin

namespace uin {

std::ostream& operator<<(std::ostream& flux, const Matricule& m) {
    return flux << m.texte_;
}

} // namespace uin
