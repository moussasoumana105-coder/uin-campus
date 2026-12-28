#include <iostream>
#include <string>

struct Personne {
    std::string nom;
    explicit Personne(std::string n) : nom(std::move(n)) {
        std::cout << "  [Personne] " << nom << '\n';
    }
};
struct Etudiant : virtual Personne {
    explicit Etudiant(std::string n) : Personne(std::move(n)) {}
};
struct Employe : virtual Personne {
    explicit Employe(std::string n) : Personne(std::move(n)) {}
};
struct Moniteur : Etudiant, Employe {
    explicit Moniteur(std::string n) : Personne(n), Etudiant(n), Employe(n) {}
};
int main() {
    std::cout << "--- Avec virtual ---\n";
    Moniteur m{"Amina"};
    std::cout << "sizeof(Moniteur) = " << sizeof(Moniteur) << " | nom = " << m.nom << '\n';
}
