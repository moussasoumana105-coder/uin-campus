#pragma once
#include "uincampus/personne.hpp"
#include <string>

namespace uin {

/// Agent administratif. Classe finale non concue pour etre derivee.
/// Invariants : ceux de Personne ; service et fonction non vides.
class Administratif final : public Personne {
  public:
    [[nodiscard]] std::string_view statut() const override { return "Personnel administratif"; }

  public:
    /// @throws std::invalid_argument si une donnee obligatoire est vide
    Administratif(EtatCivil etatCivil, std::string service, std::string fonction);

    [[nodiscard]] const std::string& service() const { return service_; }
    [[nodiscard]] const std::string& fonction() const { return fonction_; }

  private:
    std::string service_;
    std::string fonction_;
};

} // namespace uin
