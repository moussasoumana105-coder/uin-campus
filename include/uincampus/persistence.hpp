#pragma once
#include "uincampus/administratif.hpp"
#include "uincampus/enseignant.hpp"
#include "uincampus/matricule.hpp"
#include "uincampus/promotion.hpp"
#include "uincampus/semestre.hpp"
#include <filesystem>

namespace uin {

struct DonneesUIN {
    Semestre semestre;
    Promotion promotion;
    Enseignant responsable;
    Administratif agent;
    Matricule::Generateur generateur;
};

inline constexpr int versionFormat = 1;

void sauvegarder(const DonneesUIN& donnees, const std::filesystem::path& chemin);
[[nodiscard]] DonneesUIN charger(const std::filesystem::path& chemin);
void exporterNotesCsv(const Promotion& promotion, const std::filesystem::path& chemin);

} // namespace uin
