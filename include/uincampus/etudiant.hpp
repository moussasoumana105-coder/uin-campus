#pragma once
#include "uincampus/matricule.hpp"
#include "uincampus/note.hpp"
#include "uincampus/personne.hpp"
#include "uincampus/regles.hpp"
#include "uincampus/ue.hpp"
#include <initializer_list>
#include <memory>
#include <string>
#include <vector>

namespace uin {

struct ResultatUE {
    std::shared_ptr<const UE> ue;
    Note note;
};

struct Identite {
    Matricule matricule;
    std::string nom;
    std::string prenom;
};

/// Etudiant de l'universite, derive de Personne.
class Etudiant : public Personne {
  public:
    [[nodiscard]] std::string_view statut() const override { return "Etudiant"; }

  public:
    /// @throws std::invalid_argument si le nom ou le prenom est vide
    explicit Etudiant(Identite identite);
    Etudiant(Identite identite, std::initializer_list<ResultatUE> resultats);

    [[nodiscard]] const Matricule& matricule() const { return matricule_; }

    void enregistrerResultat(std::shared_ptr<const UE> ue, Note note);
    [[nodiscard]] const std::vector<ResultatUE>& resultats() const { return resultats_; }
    [[nodiscard]] bool aDesResultats() const { return !resultats_.empty(); }
    [[nodiscard]] const ResultatUE& meilleurResultat() const;

    [[nodiscard]] double moyenne() const;
    [[nodiscard]] int creditsObtenus() const;
    [[nodiscard]] int creditsInscrits() const;
    [[nodiscard]] Mention mention() const;

  private:
    Matricule matricule_;
    std::vector<ResultatUE> resultats_;
};

} // namespace uin
