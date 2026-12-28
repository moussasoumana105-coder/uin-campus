#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Enseignant {
public:
    explicit Enseignant(std::string nom) : nom_(std::move(nom)) {}
    ~Enseignant() { std::cout << "  (depart de " << nom_ << ")\n"; }
    [[nodiscard]] const std::string& nom() const { return nom_; }
private:
    std::string nom_;
};

class Departement;

class Filiere {
public:
    Filiere(std::string nom, std::weak_ptr<const Departement> dep)
        : nom_(std::move(nom)), departement_(std::move(dep)) {}
    void designerResponsable(std::weak_ptr<const Enseignant> resp) {
        responsable_ = std::move(resp);
    }
    [[nodiscard]] std::string description() const;
private:
    std::string nom_;
    std::weak_ptr<const Departement> departement_;
    std::weak_ptr<const Enseignant> responsable_;
};

class Departement : public std::enable_shared_from_this<Departement> {
public:
    [[nodiscard]] static std::shared_ptr<Departement> creer(std::string nom) {
        return std::shared_ptr<Departement>(new Departement(std::move(nom)));
    }
    [[nodiscard]] const std::string& nom() const { return nom_; }
    std::shared_ptr<const Enseignant> recruter(std::string nom) {
        auto e = std::make_shared<const Enseignant>(std::move(nom));
        enseignants_.push_back(e);
        return e;
    }
    void seSeparerDe(const std::string& nom) {
        enseignants_.erase(
            std::remove_if(enseignants_.begin(), enseignants_.end(),
                           [&](const auto& e) { return e->nom() == nom; }),
            enseignants_.end());
    }
    Filiere& ouvrirFiliere(std::string nom) {
        filieres_.push_back(std::make_unique<Filiere>(std::move(nom), weak_from_this()));
        return *filieres_.back();
    }
    void afficher() const {
        std::cout << "Departement " << nom_ << " : " << enseignants_.size() << " enseignant(s)\n";
        for (const auto& f : filieres_) {
            std::cout << "  " << f->description() << '\n';
        }
    }
private:
    explicit Departement(std::string nom) : nom_(std::move(nom)) {}
    std::string nom_;
    std::vector<std::shared_ptr<const Enseignant>> enseignants_;
    std::vector<std::unique_ptr<Filiere>> filieres_;
};

std::string Filiere::description() const {
    const auto dep = departement_.lock();
    const auto resp = responsable_.lock();
    return "Filiere " + nom_ + " (" + (dep ? dep->nom() : "sans departement") +
           ") - responsable : " + (resp ? resp->nom() : "poste vacant");
}

int main() {
    auto dep = Departement::creer("Mathematiques-Informatique");
    Filiere& info = dep->ouvrirFiliere("Informatique");
    Filiere& maths = dep->ouvrirFiliere("Mathematiques");
    {
        const auto garba = dep->recruter("Dr Garba");
        const auto issa = dep->recruter("Pr Issa");
        info.designerResponsable(garba);
        maths.designerResponsable(issa);
        std::cout << "Dr Garba partage par " << garba.use_count() << " shared_ptr\n";
    }
    dep->afficher();
    std::cout << "\nDr Garba quitte le departement :\n";
    dep->seSeparerDe("Dr Garba");
    dep->afficher();
}
