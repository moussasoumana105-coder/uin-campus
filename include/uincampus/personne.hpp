#pragma once
#include <string>
#include <string_view>

namespace uin {

/// Etat civil commun a toutes les personnes (agregat).
struct EtatCivil {
    std::string nom;
    std::string prenom;
};

/// Classe de base de toutes les personnes de l'universite.
/// Invariants : nom et prenom non vides.
/// Ne s'instancie pas seule (Core Guidelines C.35).
class Personne {
  public:
    virtual ~Personne() = default;
    [[nodiscard]] const std::string& nom() const { return etatCivil_.nom; }
    [[nodiscard]] const std::string& prenom() const { return etatCivil_.prenom; }
    /// "Prenom Nom".
    [[nodiscard]] virtual std::string nomComplet() const;
    [[nodiscard]] virtual std::string_view statut() const = 0;

  protected:
    explicit Personne(EtatCivil etatCivil);
    /// @throws std::invalid_argument si le nom ou le prenom est vide
    Personne(const Personne&) = default;
    Personne& operator=(const Personne&) = default;
    Personne(Personne&&) noexcept = default;
    Personne& operator=(Personne&&) noexcept = default;

    /// @throws std::invalid_argument si la valeur est vide ou ne contient que des espaces
    static void verifierNonVide(std::string_view valeur, std::string_view description);

  private:
    EtatCivil etatCivil_;
};

} // namespace uin
