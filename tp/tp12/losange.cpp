#include <iostream>
#include <string>

struct Personne {
    std::string nom;
    explicit Personne(std::string n) : nom(std::move(n)) {
        std::cout << "  [Personne] " << nom << '\n';
    }
};

struct Etudiant : Personne {
    explicit Etudiant(std::string n) : Personne(std::move(n)) {}
};

struct Employe : Personne {
    explicit Employe(std::string n) : Personne(std::move(n)) {}
};

struct Moniteur : Etudiant, Employe {
    explicit Moniteur(std::string n) : Etudiant(n), Employe(n) {}
};
int main() {
    std::cout << "--- Sans virtual ---\n";
    Moniteur m{"Amina"};
    std::cout << "sizeof(Moniteur) = " << sizeof(Moniteur) << '\n';
    // m.nom; // Ambigu : Etudiant::nom ou Employe::nom
    std::cout << "Etudiant::nom = " << m.Etudiant::nom << '\n';
    std::cout << "Employe::nom  = " << m.Employe::nom << '\n';
    return 0;
}
