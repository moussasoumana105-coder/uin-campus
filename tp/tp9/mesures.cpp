#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iostream>
#include <utility>
#include <vector>

namespace {

template <typename Fn>
double mesurerMs(Fn&& fn) {
    const auto debut = std::chrono::steady_clock::now();
    fn();
    const auto fin = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(fin - debut).count();
}

// 1. Déplacement noexcept
class TableauNoexcept {
public:
    explicit TableauNoexcept(std::size_t n) : p_{new double[n]{}}, n_{n} {}
    ~TableauNoexcept() { delete[] p_; }
    TableauNoexcept(const TableauNoexcept& o) : p_{new double[o.n_]}, n_{o.n_} {
        std::copy(o.p_, o.p_ + n_, p_);
    }
    TableauNoexcept& operator=(const TableauNoexcept& o) {
        if (this != &o) {
            double* nv = new double[o.n_];
            std::copy(o.p_, o.p_ + o.n_, nv);
            delete[] p_;
            p_ = nv;
            n_ = o.n_;
        }
        return *this;
    }
    TableauNoexcept(TableauNoexcept&& o) noexcept
        : p_{std::exchange(o.p_, nullptr)}, n_{std::exchange(o.n_, 0)} {}
    TableauNoexcept& operator=(TableauNoexcept&& o) noexcept {
        if (this != &o) {
            delete[] p_;
            p_ = std::exchange(o.p_, nullptr);
            n_ = std::exchange(o.n_, 0);
        }
        return *this;
    }
private:
    double* p_;
    std::size_t n_;
};

// 2. Déplacement sans noexcept
class TableauSansNoexcept {
public:
    explicit TableauSansNoexcept(std::size_t n) : p_{new double[n]{}}, n_{n} {}
    ~TableauSansNoexcept() { delete[] p_; }
    TableauSansNoexcept(const TableauSansNoexcept& o) : p_{new double[o.n_]}, n_{o.n_} {
        std::copy(o.p_, o.p_ + n_, p_);
    }
    TableauSansNoexcept& operator=(const TableauSansNoexcept& o) {
        if (this != &o) {
            double* nv = new double[o.n_];
            std::copy(o.p_, o.p_ + o.n_, nv);
            delete[] p_;
            p_ = nv;
            n_ = o.n_;
        }
        return *this;
    }
    TableauSansNoexcept(TableauSansNoexcept&& o)
        : p_{std::exchange(o.p_, nullptr)}, n_{std::exchange(o.n_, 0)} {}
    TableauSansNoexcept& operator=(TableauSansNoexcept&& o) {
        if (this != &o) {
            delete[] p_;
            p_ = std::exchange(o.p_, nullptr);
            n_ = std::exchange(o.n_, 0);
        }
        return *this;
    }
private:
    double* p_;
    std::size_t n_;
};

// 3. Copie seule (pas de déplacement déclaré)
class TableauCopieSeule {
public:
    explicit TableauCopieSeule(std::size_t n) : p_{new double[n]{}}, n_{n} {}
    ~TableauCopieSeule() { delete[] p_; }
    TableauCopieSeule(const TableauCopieSeule& o) : p_{new double[o.n_]}, n_{o.n_} {
        std::copy(o.p_, o.p_ + n_, p_);
    }
    TableauCopieSeule& operator=(const TableauCopieSeule& o) {
        if (this != &o) {
            double* nv = new double[o.n_];
            std::copy(o.p_, o.p_ + o.n_, nv);
            delete[] p_;
            p_ = nv;
            n_ = o.n_;
        }
        return *this;
    }
private:
    double* p_;
    std::size_t n_;
};

} // namespace

int main() {
    constexpr std::size_t nbElem = 1'000;
    constexpr std::size_t nbNotes = 10'000;

    const double t1 = mesurerMs([&] {
        std::vector<TableauNoexcept> v;
        for (std::size_t i{0}; i < nbElem; ++i) {
            v.push_back(TableauNoexcept{nbNotes});
        }
    });

    const double t2 = mesurerMs([&] {
        std::vector<TableauSansNoexcept> v;
        for (std::size_t i{0}; i < nbElem; ++i) {
            v.push_back(TableauSansNoexcept{nbNotes});
        }
    });

    const double t3 = mesurerMs([&] {
        std::vector<TableauCopieSeule> v;
        for (std::size_t i{0}; i < nbElem; ++i) {
            v.push_back(TableauCopieSeule{nbNotes});
        }
    });

    const double t4 = mesurerMs([&] {
        std::vector<std::vector<double>> v;
        for (std::size_t i{0}; i < nbElem; ++i) {
            v.push_back(std::vector<double>(nbNotes, 0.0));
        }
    });

    std::cout << "1. TableauNotes (noexcept)      : " << t1 << " ms\n"
              << "2. TableauNotes (sans noexcept) : " << t2 << " ms\n"
              << "3. TableauNotes (copie seule)   : " << t3 << " ms\n"
              << "4. std::vector<double> (zéro)   : " << t4 << " ms\n";
    return 0;
}
