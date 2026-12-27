#pragma once
#include <string>

class Examen {
  public:
    struct Creneau {
        int jour;
        int debutMinutes;
        int dureeMinutes;

        [[nodiscard]] constexpr int fin() const noexcept { return debutMinutes + dureeMinutes; }
    };

    /// @throws std::invalid_argument si les données sont invalides
    [[nodiscard]] static Examen planifier(std::string codeUE, std::string salle, Creneau creneau);

    [[nodiscard]] static int nombrePlanifies() noexcept { return nombrePlanifies_; }
    [[nodiscard]] const std::string& codeUE() const noexcept { return codeUE_; }
    [[nodiscard]] const std::string& salle() const noexcept { return salle_; }
    [[nodiscard]] const Creneau& creneau() const noexcept { return creneau_; }

    friend bool seChevauchent(const Examen& a, const Examen& b) noexcept
    {
        return a.salle_ == b.salle_ && a.creneau_.jour == b.creneau_.jour &&
               a.creneau_.debutMinutes < b.creneau_.fin() &&
               b.creneau_.debutMinutes < a.creneau_.fin();
    }

  private:
    Examen(std::string codeUE, std::string salle, Creneau creneau);

    inline static int nombrePlanifies_{0};
    std::string codeUE_;
    std::string salle_;
    Creneau creneau_;
};
