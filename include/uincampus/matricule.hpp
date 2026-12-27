#pragma once
#include <compare>
#include <iosfwd>
#include <string>
#include <string_view>
#if defined(__has_include)
#  if __has_include(<format>)
#    define UIN_HAS_STD_FORMAT 1
#    include <format>
#  endif
#endif

namespace uin {

/// Matricule d'etudiant au format PREFIXE-AAAA-NNN (ex. UIN-2026-001).
/// Invariant : estValide(texte()).
class Matricule {
public:
    class Generateur;

    static constexpr std::string_view prefixe = "UIN";
    static constexpr int numeroMax = 999;

    /// @throws std::invalid_argument si le format est invalide
    explicit Matricule(std::string texte);

    [[nodiscard]] static bool estValide(std::string_view texte);
    [[nodiscard]] const std::string& texte() const noexcept { return texte_; }
    [[nodiscard]] int annee() const;
    [[nodiscard]] int numero() const;

    friend auto operator<=>(const Matricule&, const Matricule&) = default;
    friend bool operator==(const Matricule&, const Matricule&) = default;
    friend bool operator==(const Matricule& m, std::string_view texte) {
        return m.texte_ == texte;
    }
    friend std::ostream& operator<<(std::ostream& flux, const Matricule& m);

private:
    std::string texte_;
};

/// Attribue des matricules consecutifs pour une annee d'inscription.
/// Invariant : 0 <= dernierNumero() <= Matricule::numeroMax.
class Matricule::Generateur {
public:
    /// @throws std::invalid_argument si l'annee ou le numero sont invalides
    explicit Generateur(int annee, int dernierNumero = 0);

    /// @throws std::length_error si tous les numeros de l'annee sont epuises
    [[nodiscard]] Matricule suivant();
    [[nodiscard]] int annee() const noexcept { return annee_; }
    [[nodiscard]] int dernierNumero() const noexcept { return dernierNumero_; }

private:
    int annee_;
    int dernierNumero_;
};

} // namespace uin

#if defined(UIN_HAS_STD_FORMAT)
template <>
struct std::formatter<uin::Matricule> : std::formatter<std::string_view> {
    auto format(const uin::Matricule& m, std::format_context& ctx) const {
        return std::formatter<std::string_view>::format(m.texte(), ctx);
    }
};
#endif
