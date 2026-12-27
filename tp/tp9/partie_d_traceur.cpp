#include <cstddef>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

struct Compteurs {
    std::size_t copies{0};
    std::size_t deplacements{0};
};

class Traceur {
  public:
    explicit Traceur(std::string nom, Compteurs& cpt) : nom_{std::move(nom)}, cpt_{&cpt} {}

    ~Traceur() = default;

    Traceur(const Traceur& autre) : nom_{autre.nom_}, cpt_{autre.cpt_}
    {
        if (cpt_ != nullptr) {
            ++cpt_->copies;
        }
    }

    Traceur& operator=(const Traceur& autre)
    {
        if (this != &autre) {
            nom_ = autre.nom_;
            cpt_ = autre.cpt_;
            if (cpt_ != nullptr) {
                ++cpt_->copies;
            }
        }
        return *this;
    }

    Traceur(Traceur&& autre) noexcept
        : nom_{std::move(autre.nom_)}, cpt_{std::exchange(autre.cpt_, nullptr)}
    {
        autre.nom_ = "(deplace)";
        if (cpt_ != nullptr) {
            ++cpt_->deplacements;
        }
    }

    Traceur& operator=(Traceur&& autre) noexcept
    {
        if (this != &autre) {
            nom_ = std::move(autre.nom_);
            cpt_ = std::exchange(autre.cpt_, nullptr);
            autre.nom_ = "(deplace)";
            if (cpt_ != nullptr) {
                ++cpt_->deplacements;
            }
        }
        return *this;
    }

  private:
    std::string nom_;
    Compteurs* cpt_{nullptr};
};

void variante1(Compteurs& cpt)
{
    std::vector<Traceur> v;
    v.push_back(Traceur{"A", cpt});
    v.push_back(Traceur{"B", cpt});
    v.push_back(Traceur{"C", cpt});
}

void variante2(Compteurs& cpt)
{
    std::vector<Traceur> v;
    v.reserve(3);
    v.push_back(Traceur{"A", cpt});
    v.push_back(Traceur{"B", cpt});
    v.push_back(Traceur{"C", cpt});
}

void variante3(Compteurs& cpt)
{
    std::vector<Traceur> v;
    v.emplace_back("A", cpt);
    v.emplace_back("B", cpt);
    v.emplace_back("C", cpt);
}

void variante4(Compteurs& cpt)
{
    std::vector<Traceur> v;
    v.reserve(3);
    v.emplace_back("A", cpt);
    v.emplace_back("B", cpt);
    v.emplace_back("C", cpt);
}

} // namespace

int main()
{
    Compteurs c1, c2, c3, c4;
    variante1(c1);
    variante2(c2);
    variante3(c3);
    variante4(c4);

    std::cout << "Variante 1 (push_back sans reserve) : " << c1.copies << " copies, "
              << c1.deplacements << " deplacements\n"
              << "Variante 2 (push_back + reserve)    : " << c2.copies << " copies, "
              << c2.deplacements << " deplacements\n"
              << "Variante 3 (emplace_back sans res.) : " << c3.copies << " copies, "
              << c3.deplacements << " deplacements\n"
              << "Variante 4 (emplace_back + reserve) : " << c4.copies << " copies, "
              << c4.deplacements << " deplacements\n";
    return 0;
}
