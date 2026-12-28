#include "notificateur.hpp"
#include <algorithm>
#include <iostream>
#include <stdexcept>

void Notificateur::envoyer(std::string_view destinataire, std::string_view message) {
    if (message.empty()) { throw std::invalid_argument("Message vide"); }
    if (!destinataireValide(destinataire)) {
        throw std::invalid_argument("Destinataire invalide pour " + std::string{canal()});
    }
    transmettre(destinataire, message);
    ++nombreEnvois_;
}

bool NotificateurSMS::destinataireValide(std::string_view numero) const {
    constexpr std::string_view prefix = "+227";
    if (numero.size() != prefix.size() + 8 || numero.substr(0, prefix.size()) != prefix) {
        return false;
    }
    const auto digits = numero.substr(prefix.size());
    return std::all_of(digits.begin(), digits.end(),
                       [](unsigned char c) { return c >= '0' && c <= '9'; });
}

void NotificateurSMS::transmettre(std::string_view numero, std::string_view message) {
    std::cout << "[SMS " << numero << "] " << message.substr(0, longueurMax_) << '\n';
}

bool NotificateurCourriel::destinataireValide(std::string_view adresse) const {
    const auto arobase = adresse.find('@');
    return arobase != std::string_view::npos && arobase > 0 &&
           adresse.find('.', arobase) != std::string_view::npos;
}

void NotificateurCourriel::transmettre(std::string_view adresse, std::string_view message) {
    std::cout << "[Courriel " << adresse << "] " << message << '\n';
    dernierDestinataire_ = std::string{adresse};
}

bool NotificateurCourriel::accuseRecu(std::string_view adresse) const {
    return adresse == dernierDestinataire_;
}
