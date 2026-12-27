#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

enum class Mention { Ajourne, Passable, AssezBien, Bien, TresBien };

constexpr std::size_t nbMentions = 5;
constexpr double noteMin = 0.0;
constexpr double noteMax = 20.0;
constexpr double seuilValidation = 10.0;

Mention mentionPour(double note)
{
    if (note < seuilValidation) { return Mention::Ajourne; }
    if (note < 12.0) { return Mention::Passable; }
    if (note < 14.0) { return Mention::AssezBien; }
    if (note < 16.0) { return Mention::Bien; }
    return Mention::TresBien;
}

std::string_view libelle(Mention m)
{
    using enum Mention;
    switch (m) {
    case Ajourne: return "Ajourné";
    case Passable: return "Passable";
    case AssezBien: return "Assez bien";
    case Bien: return "Bien";
    case TresBien: return "Très bien";
    }
    return "Inconnue";
}

// Complète avec des espaces (compte les caractères UTF-8, pas les octets).
std::string aGauche(std::string_view texte, std::size_t largeur)
{
    std::size_t n{0};
    for (char c : texte) {
        if ((static_cast<unsigned char>(c) & 0xC0U) != 0x80U) { ++n; }
    }
    std::string s{texte};
    if (n < largeur) { s.append(largeur - n, ' '); }
    return s;
}

bool lireReel(const std::string& ligne, double& valeur)
{
    std::string texte = ligne;
    for (char& c : texte) {
        if (c == ',') { c = '.'; }
    }
    std::istringstream flux{texte};
    char reste{};
    return (flux >> valeur) && !(flux >> reste);
}

int lireEntier(std::string_view invite, int min, int max)
{
    while (std::cin) {
        std::cout << invite;
        std::string ligne;
        std::getline(std::cin, ligne);
        std::istringstream flux{ligne};
        int valeur{};
        char reste{};
        if (!(flux >> valeur) || (flux >> reste)) {
            std::cout << "    Saisie invalide : entrez un nombre entier.\n";
        } else if (valeur < min || valeur > max) {
            std::cout << "    La valeur doit être comprise entre " << min << " et " << max << ".\n";
        } else {
            return valeur;
        }
    }
    return min;
}

double lireNote(int numero)
{
    while (std::cin) {
        std::cout << "Note de l'étudiant " << numero << " : ";
        std::string ligne;
        std::getline(std::cin, ligne);
        double note{};
        if (!lireReel(ligne, note)) {
            std::cout << "    Saisie invalide.\n";
        } else if (note < noteMin || note > noteMax) {
            std::cout << "    La note doit être comprise entre 0 et 20.\n";
        } else {
            return note;
        }
    }
    return noteMin;
}

int main()
{
    std::cout << "Nom de l'UE : ";
    std::string ue;
    std::getline(std::cin, ue);

    const int nb = lireEntier("Nombre d'étudiants (1 à 200) : ", 1, 200);

    std::vector<double> notes;
    for (int i{1}; i <= nb; ++i) {
        notes.push_back(lireNote(i));
    }

    double minimum{noteMax};
    double maximum{noteMin};
    double somme{0.0};
    int admis{0};
    std::array<int, nbMentions> repartition{};

    for (double n : notes) {
        minimum = std::min(minimum, n);
        maximum = std::max(maximum, n);
        somme += n;
        if (n >= seuilValidation) { ++admis; }
        ++repartition[static_cast<std::size_t>(mentionPour(n))];
    }

    const double taille = static_cast<double>(notes.size());
    const double moyenne = somme / taille;

    double sommeEcarts{0.0};
    for (double n : notes) {
        sommeEcarts += (n - moyenne) * (n - moyenne);
    }
    const double ecartType = std::sqrt(sommeEcarts / taille);

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "\nStatistiques — " << ue << " (" << nb << " étudiants)\n";
    std::cout << std::string(58, '-') << '\n';
    std::cout << aGauche("Note minimale", 18) << ": " << std::setw(7) << minimum << '\n';
    std::cout << aGauche("Note maximale", 18) << ": " << std::setw(7) << maximum << '\n';
    std::cout << aGauche("Moyenne", 18) << ": " << std::setw(7) << moyenne << '\n';
    std::cout << aGauche("Écart-type", 18) << ": " << std::setw(7) << ecartType << '\n';
    std::cout << aGauche("Admis", 18) << ": " << std::setw(7) << admis << " ("
              << std::setprecision(1) << 100.0 * admis / taille << " %)\n";

    std::cout << "\nRépartition par mention\n";
    for (std::size_t i{0}; i < nbMentions; ++i) {
        const auto m = static_cast<Mention>(i);
        std::cout << aGauche(libelle(m), 12) << ' '
                  << std::string(static_cast<std::size_t>(repartition[i]), '*') << " ("
                  << repartition[i] << ")\n";
    }
}
