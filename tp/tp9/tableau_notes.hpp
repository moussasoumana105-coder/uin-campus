#pragma once
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <type_traits>
#include <utility>

class TableauNotes {
public:
    explicit TableauNotes(std::size_t n)
        : donnees_{n > 0 ? new double[n]{} : nullptr}, taille_{n} {}

    ~TableauNotes() {
        delete[] donnees_;
    }

    TableauNotes(const TableauNotes& autre)
        : donnees_{autre.taille_ > 0 ? new double[autre.taille_] : nullptr},
          taille_{autre.taille_} {
        if (taille_ > 0) {
            std::copy(autre.donnees_, autre.donnees_ + taille_, donnees_);
        }
    }

    TableauNotes& operator=(const TableauNotes& autre) {
        if (this != &autre) {
            double* nouveau = autre.taille_ > 0 ? new double[autre.taille_] : nullptr;
            if (autre.taille_ > 0) {
                std::copy(autre.donnees_, autre.donnees_ + autre.taille_, nouveau);
            }
            delete[] donnees_;
            donnees_ = nouveau;
            taille_ = autre.taille_;
        }
        return *this;
    }

    TableauNotes(TableauNotes&& autre) noexcept
        : donnees_{std::exchange(autre.donnees_, nullptr)},
          taille_{std::exchange(autre.taille_, 0)} {}

    TableauNotes& operator=(TableauNotes&& autre) noexcept {
        if (this != &autre) {
            delete[] donnees_;
            donnees_ = std::exchange(autre.donnees_, nullptr);
            taille_ = std::exchange(autre.taille_, 0);
        }
        return *this;
    }

    [[nodiscard]] std::size_t taille() const noexcept { return taille_; }

    [[nodiscard]] double& operator[](std::size_t i) {
        if (i >= taille_) {
            throw std::out_of_range("TableauNotes : index hors limites");
        }
        return donnees_[i];
    }

    [[nodiscard]] double operator[](std::size_t i) const {
        if (i >= taille_) {
            throw std::out_of_range("TableauNotes : index hors limites");
        }
        return donnees_[i];
    }

private:
    double* donnees_{nullptr};
    std::size_t taille_{0};
};

static_assert(std::is_copy_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_constructible_v<TableauNotes>);
static_assert(std::is_nothrow_move_assignable_v<TableauNotes>);
