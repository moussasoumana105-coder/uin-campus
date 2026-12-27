#include "examen.hpp"
#include <exception>
#include <iostream>
#include <utility>
#include <vector>

int main()
{
    std::vector<Examen> examens;
    auto tenter = [&](std::string code, std::string salle, Examen::Creneau c) {
        try {
            examens.push_back(Examen::planifier(std::move(code), std::move(salle), c));
        } catch (const std::exception& e) {
            std::cerr << "Refusé : " << e.what() << '\n';
        }
    };

    tenter("INF201", "Amphi A", {1, 8 * 60, 120});
    tenter("INF203", "Amphi A", {1, 9 * 60, 90});
    tenter("MAT201", "Salle 12", {1, 9 * 60, 90});
    tenter("PHY201", "Salle 12", {7, 9 * 60, 90});
    tenter("ANG201", "Salle 12", {2, 18 * 60, 120});

    std::cout << "Examens planifiés : " << Examen::nombrePlanifies() << '\n';
    for (std::size_t i{0}; i < examens.size(); ++i) {
        for (std::size_t j{i + 1}; j < examens.size(); ++j) {
            if (seChevauchent(examens[i], examens[j])) {
                std::cout << "Conflit en " << examens[i].salle() << " : " << examens[i].codeUE()
                          << " et " << examens[j].codeUE() << '\n';
            }
        }
    }
    return 0;
}
