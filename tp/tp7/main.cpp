#include "carte_campus.hpp"

#include <exception>
#include <iomanip>
#include <iostream>
#include <string_view>

namespace {

// Complète à droite avec des espaces (compte les caractères UTF-8, pas les octets).
void afficherGauche(std::string_view texte, std::size_t largeur)
{
    std::size_t n{0};
    for (char c : texte) {
        if ((static_cast<unsigned char>(c) & 0xC0U) != 0x80U) {
            ++n;
        }
    }
    std::cout << texte << std::string(n < largeur ? largeur - n : 0, ' ');
}

} // namespace

int main()
{
    try {
        CarteCampus carte{"C-000123", "UIN-2026-001"};
        carte.recharger(5'000);

        if (!carte.payer(1'500, "Cafétéria")) {
            std::cout << "Paiement refusé\n";
        }
        if (!carte.payer(4'000, "Reprographie")) {
            std::cout << "Paiement de 4 000 F refusé : solde insuffisant (" << carte.solde()
                      << " F)\n";
        }

        std::cout << "\nHistorique de la carte " << carte.numero() << " :\n";
        for (const auto& [type, montant, libelle, soldeApres] : carte.historique()) {
            const std::int64_t signe = (type == TypeOperation::Recharge) ? montant : -montant;
            afficherGauche(libelle, 10);
            std::cout << ' ' << std::showpos << std::setw(8) << signe << std::noshowpos << " F   solde "
                      << std::setw(7) << soldeApres << " F\n";
        }

        carte.bloquer();
        carte.recharger(1'000); // lève std::logic_error
    } catch (const std::exception& e) {
        std::cerr << "Erreur : " << e.what() << '\n';
    }
}
