#include "uincampus/evaluation.hpp"
#include <cassert>
#include <stdexcept>

namespace uin {

Note ModeEvaluation::noteFinale(std::span<const Note> epreuves) const
{
    if (epreuves.size() != nombreEpreuves()) {
        throw std::invalid_argument(description() + ": nombre de notes incorrect");
    }
    return Note{calculer(epreuves)};
}

std::string ModeEvaluation::libelleEpreuve(std::size_t indice) const
{
    assert(indice < nombreEpreuves());
    return libelle(indice);
}

std::unique_ptr<ModeEvaluation> ExamenSeul::cloner() const
{
    return std::make_unique<ExamenSeul>(*this);
}
double ExamenSeul::calculer(std::span<const Note> epreuves) const
{
    return epreuves[0].valeur();
}
std::string ExamenSeul::libelle(std::size_t) const
{
    return "Examen";
}

ControleContinuEtExamen::ControleContinuEtExamen(double poidsControleContinu)
    : poidsControleContinu_{poidsControleContinu}
{
    if (!(poidsControleContinu > 0.0 && poidsControleContinu < 1.0)) {
        throw std::invalid_argument("Poids du controle continu invalide");
    }
}
std::string ControleContinuEtExamen::description() const
{
    return "Controle continu + examen";
}
std::unique_ptr<ModeEvaluation> ControleContinuEtExamen::cloner() const
{
    return std::make_unique<ControleContinuEtExamen>(*this);
}
double ControleContinuEtExamen::calculer(std::span<const Note> epreuves) const
{
    return poidsControleContinu_ * epreuves[0].valeur() +
           (1.0 - poidsControleContinu_) * epreuves[1].valeur();
}
std::string ControleContinuEtExamen::libelle(std::size_t indice) const
{
    return std::string{libelles_[indice]};
}

MoyenneDesDevoirs::MoyenneDesDevoirs(int nombreDevoirs)
    : nombreDevoirs_{nombreDevoirs < 2 ? 0 : static_cast<std::size_t>(nombreDevoirs)}
{
    if (nombreDevoirs_ < 2) {
        throw std::invalid_argument("Nombre de devoirs invalide");
    }
}
std::string MoyenneDesDevoirs::description() const
{
    return "Moyenne de " + std::to_string(nombreDevoirs_) + " devoirs";
}
std::unique_ptr<ModeEvaluation> MoyenneDesDevoirs::cloner() const
{
    return std::make_unique<MoyenneDesDevoirs>(*this);
}
double MoyenneDesDevoirs::calculer(std::span<const Note> epreuves) const
{
    double somme{0.0};
    for (const Note& n : epreuves) {
        somme += n.valeur();
    }
    return somme / static_cast<double>(epreuves.size());
}
std::string MoyenneDesDevoirs::libelle(std::size_t indice) const
{
    return "Devoir " + std::to_string(indice + 1);
}

} // namespace uin

namespace uin {
ParametresEvaluation ExamenSeul::parametres() const
{ return {.type = TypeEvaluation::ExamenSeul}; }

ParametresEvaluation ControleContinuEtExamen::parametres() const
{ return {.type = TypeEvaluation::ControleContinuEtExamen,
          .poidsControleContinu = poidsControleContinu_}; }

ParametresEvaluation MoyenneDesDevoirs::parametres() const
{ return {.type = TypeEvaluation::MoyenneDesDevoirs,
          .nombreDevoirs = static_cast<int>(nombreDevoirs_)}; }
} // namespace uin

namespace uin {
std::unique_ptr<ModeEvaluation> creerModeEvaluation(const ParametresEvaluation& p)
{
    switch (p.type) {
    case TypeEvaluation::ExamenSeul:
        return std::make_unique<ExamenSeul>();
    case TypeEvaluation::ControleContinuEtExamen:
        return std::make_unique<ControleContinuEtExamen>(p.poidsControleContinu);
    case TypeEvaluation::MoyenneDesDevoirs:
        return std::make_unique<MoyenneDesDevoirs>(p.nombreDevoirs);
    }
    throw std::invalid_argument("Type d'evaluation inconnu");
}
} // namespace uin

