#pragma once
#include "uincampus/personne.hpp"
#include <string>
#include <string_view>
#include <vector>
#if defined(__has_include)
#  if __has_include(<format>)
#    define UIN_HAS_STD_FORMAT 1
#    include <format>
#  endif
#endif

namespace uin {

/// Grades des enseignants-chercheurs (nomenclature CAMES).
enum class Grade { Assistant, MaitreAssistant, MaitreDeConferences, Professeur };

[[nodiscard]] std::string_view libelle(Grade grade);
/// Titre d'usage dans UIN-Campus : "Pr", "Dr" ou aucun.
[[nodiscard]] std::string_view titre(Grade grade);

/// Enseignant de l'universite.
/// Invariants : ceux de Personne ; specialite non vide ; UE assurees sans doublon.
class Enseignant : public Personne {
public:
    /// @throws std::invalid_argument si l'etat civil ou la specialite est invalide
    Enseignant(EtatCivil etatCivil, Grade grade, std::string specialite);

    [[nodiscard]] Grade grade() const { return grade_; }
    [[nodiscard]] const std::string& specialite() const { return specialite_; }
    /// Nom precede du titre (ex. "Dr Ibrahim Garba").
    /// Masque Personne::nomComplet().
    [[nodiscard]] std::string nomComplet() const override;
    [[nodiscard]] std::string_view statut() const override { return "Enseignant"; }

    /// Ajoute une UE aux enseignements assures (sans effet si elle y est deja).
    /// @throws std::invalid_argument si le code est vide
    void attribuerUE(std::string codeUE);
    [[nodiscard]] bool assure(std::string_view codeUE) const;
    [[nodiscard]] const std::vector<std::string>& uesAssurees() const { return uesAssurees_; }

private:
    Grade grade_;
    std::string specialite_;
    std::vector<std::string> uesAssurees_;
};

} // namespace uin

#if defined(UIN_HAS_STD_FORMAT)
template <>
struct std::formatter<uin::Grade> : std::formatter<std::string_view> {
    auto format(uin::Grade grade, std::format_context& ctx) const {
        return std::formatter<std::string_view>::format(uin::libelle(grade), ctx);
    }
};
#endif
