#include "uincampus/persistence.hpp"
#include "uincampus/erreurs.hpp"
#include "uincampus/evaluation.hpp"
#include <nlohmann/json.hpp>
#include <algorithm>
#include <chrono>
#include <chrono>
#include <cstdio>
#include <ctime>
#include <string>
static std::string isoUtc(std::chrono::system_clock::time_point t) {
    const std::time_t s = std::chrono::system_clock::to_time_t(t);
    char b[32]{};
    std::strftime(b, sizeof b, "%FT%TZ", std::gmtime(&s));
    return b;
}
static std::string deux(double v) {
    char b[32]{};
    std::snprintf(b, sizeof b, "%.2f", v);
    return b;
}
#include <fstream>
#include <string>
#include <string_view>
#include <utility>

namespace uin {
namespace {
using json = nlohmann::json;
namespace fs = std::filesystem;
constexpr std::string_view identifiantFormat = "uin-campus";

void ecrireFichier(const fs::path& chemin, std::string_view contenu)
{
    fs::path tmp = chemin;
    tmp += ".tmp";
    {
        std::ofstream out{tmp, std::ios::binary};
        if (!out) { throw ErreurFichier{"Creation impossible"}; }
        out << contenu;
        out.close();
        if (!out) { throw ErreurFichier{"Ecriture impossible"}; }
    }
    std::error_code ec;
    fs::rename(tmp, chemin, ec);
    if (ec) {
        fs::remove(tmp, ec);
        throw ErreurFichier{"Remplacement impossible"};
    }
}

std::string_view versTexte(TypeEvaluation t)
{
    switch (t) {
    case TypeEvaluation::ExamenSeul: return "examen-seul";
    case TypeEvaluation::ControleContinuEtExamen: return "controle-continu-examen";
    case TypeEvaluation::MoyenneDesDevoirs: return "moyenne-devoirs";
    }
    return "inconnu";
}

TypeEvaluation typeDepuisTexte(std::string_view s)
{
    if (s == "examen-seul") { return TypeEvaluation::ExamenSeul; }
    if (s == "controle-continu-examen") { return TypeEvaluation::ControleContinuEtExamen; }
    if (s == "moyenne-devoirs") { return TypeEvaluation::MoyenneDesDevoirs; }
    throw FormatInvalide{"Mode d'evaluation inconnu"};
}
} // namespace

namespace {
json versJson(const UE& ue)
{
    const auto p = ue.evaluation().parametres();
    json ev{{"type", std::string{versTexte(p.type)}}};
    if (p.type == TypeEvaluation::ControleContinuEtExamen) { ev["poidsControleContinu"] = p.poidsControleContinu; }
    if (p.type == TypeEvaluation::MoyenneDesDevoirs) { ev["nombreDevoirs"] = p.nombreDevoirs; }
    return {{"code", ue.code()}, {"intitule", ue.intitule()}, {"credits", ue.credits()},
            {"coefficient", ue.coefficient()}, {"evaluation", std::move(ev)}};
}

json versJson(const Etudiant& e)
{
    json res = json::array();
    for (const auto& [ue, note] : e.resultats()) {
        res.push_back({{"ue", ue->code()}, {"note", note.valeur()}});
    }
    return {{"matricule", e.matricule().texte()}, {"nom", e.nom()},
            {"prenom", e.prenom()}, {"resultats", std::move(res)}};
}

json versJson(const DonneesUIN& d)
{
    json ues = json::array();
    for (const auto& ue : d.semestre.ues()) { ues.push_back(versJson(*ue)); }
    json etus = json::array();
    for (const auto& e : d.promotion.etudiants()) { etus.push_back(versJson(e)); }
    const auto now = std::chrono::floor<std::chrono::seconds>(std::chrono::system_clock::now());
    return {{"format", std::string{identifiantFormat}}, {"version", versionFormat},
            {"exporteLe", isoUtc(now)},
            {"semestre", {{"libelle", d.semestre.libelle()}, {"ues", std::move(ues)}}},
            {"promotion", {{"nom", d.promotion.nom()}, {"etudiants", std::move(etus)}}},
            {"responsable", {{"nom", d.responsable.nom()}, {"prenom", d.responsable.prenom()},
                             {"grade", static_cast<int>(d.responsable.grade())},
                             {"specialite", d.responsable.specialite()}}},
            {"agent", {{"nom", d.agent.nom()}, {"prenom", d.agent.prenom()},
                       {"service", d.agent.service()}, {"fonction", d.agent.fonction()}}},
            {"generateurMatricules", {{"annee", d.generateur.annee()},
                                      {"dernierNumero", d.generateur.dernierNumero()}}}};
}
} // namespace

namespace {
UE ueDepuisJson(const json& j)
{
    const auto& ev = j.at("evaluation");
    ParametresEvaluation p{.type = typeDepuisTexte(ev.at("type").get<std::string>())};
    if (p.type == TypeEvaluation::ControleContinuEtExamen) { p.poidsControleContinu = ev.at("poidsControleContinu").get<double>(); }
    if (p.type == TypeEvaluation::MoyenneDesDevoirs) { p.nombreDevoirs = ev.at("nombreDevoirs").get<int>(); }
    return UE{j.at("code").get<std::string>(), j.at("intitule").get<std::string>(),
              j.at("credits").get<int>(), j.at("coefficient").get<double>(), creerModeEvaluation(p)};
}

Etudiant etudiantDepuisJson(const json& j, const Semestre& sem)
{
    Etudiant etu{{.matricule = Matricule{j.at("matricule").get<std::string>()},
                  .nom = j.at("nom").get<std::string>(), .prenom = j.at("prenom").get<std::string>()}};
    for (const auto& r : j.at("resultats")) {
        const auto code = r.at("ue").get<std::string>();
        auto ue = sem.chercher(code);
        if (!ue) { throw FormatInvalide{"UE inconnue"}; }
        etu.enregistrerResultat(std::move(ue), Note{r.at("note").get<double>()});
    }
    return etu;
}

DonneesUIN donneesDepuisJson(const json& j)
{
    if (j.at("format").get<std::string>() != identifiantFormat) { throw FormatInvalide{"Format invalide"}; }
    if (j.at("version").get<int>() != versionFormat) { throw FormatInvalide{"Version non prise en charge"}; }
    const auto& js = j.at("semestre");
    Semestre sem{js.at("libelle").get<std::string>()};
    for (const auto& u : js.at("ues")) { sem.ajouterUE(ueDepuisJson(u)); }
    const auto& jp = j.at("promotion");
    Promotion promo{jp.at("nom").get<std::string>()};
    for (const auto& e : jp.at("etudiants")) { promo.inscrire(etudiantDepuisJson(e, sem)); }
    const auto& jg = j.at("generateurMatricules");
    Matricule::Generateur gen{jg.at("annee").get<int>(), jg.at("dernierNumero").get<int>()};
    const auto& jr = j.at("responsable");
    Enseignant resp{{.nom = jr.at("nom").get<std::string>(), .prenom = jr.at("prenom").get<std::string>()},
                    static_cast<Grade>(jr.at("grade").get<int>()), jr.at("specialite").get<std::string>()};
    const auto& ja = j.at("agent");
    Administratif ag{{.nom = ja.at("nom").get<std::string>(), .prenom = ja.at("prenom").get<std::string>()},
                     ja.at("service").get<std::string>(), ja.at("fonction").get<std::string>()};
    return DonneesUIN{std::move(sem), std::move(promo), std::move(resp), std::move(ag), gen};
}

std::string champCsv(std::string_view s)
{
    if (s.find_first_of(";\"\r\n") == std::string_view::npos) { return std::string{s}; }
    std::string out{"\""};
    for (char c : s) { if (c == '"') { out += '"'; } out += c; }
    return out + '"';
}
} // namespace

void sauvegarder(const DonneesUIN& d, const std::filesystem::path& chemin)
{ ecrireFichier(chemin, versJson(d).dump(2) + "\n"); }

DonneesUIN charger(const std::filesystem::path& chemin)
{
    std::ifstream in{chemin, std::ios::binary};
    if (!in) { throw FormatInvalide{"Ouverture impossible"}; }
    try { return donneesDepuisJson(json::parse(in)); }
    catch (const nlohmann::json::exception& e) { throw FormatInvalide{e.what()}; }
    catch (const std::invalid_argument& e) { throw FormatInvalide{e.what()}; }
    catch (const ConflitDonnees& e) { throw FormatInvalide{e.what()}; }
}

void exporterNotesCsv(const Promotion& promo, const std::filesystem::path& chemin)
{
    std::string out{"\xEF\xBB\xBFmatricule;nom;prenom;ue;note\n"};
    for (const auto& e : promo.etudiants()) {
        for (const auto& [ue, note] : e.resultats()) {
            std::string n = deux(note.valeur());
            std::ranges::replace(n, '.', ',');
out += champCsv(e.matricule().texte()) + ";" + champCsv(e.nom()) + ";"
     + champCsv(e.prenom()) + ";" + champCsv(ue->code()) + ";" + n + "\n";
        }
    }
    ecrireFichier(chemin, out);
}
} // namespace uin
