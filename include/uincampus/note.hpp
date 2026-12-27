#pragma once
#include "uincampus/regles.hpp"
#include <compare>
#include <iosfwd>
#if defined(__has_include)
#  if __has_include(<format>)
#    define UIN_HAS_STD_FORMAT 1
#    include <format>
#  endif
#endif

namespace uin {

class Note {
public:
    explicit Note(double valeur);
    [[nodiscard]] static Note depuisBareme(double valeur, double bareme);

    [[nodiscard]] double valeur() const { return valeur_; }
    [[nodiscard]] bool estValidante() const { return valeur_ >= seuilValidation; }
    [[nodiscard]] Mention mention() const { return mentionPour(valeur_); }

    friend auto operator<=>(const Note&, const Note&) = default;
    friend std::ostream& operator<<(std::ostream& flux, const Note& note);

private:
    double valeur_;
};

namespace litteraux {

[[nodiscard]] Note operator""_note(long double valeur);
[[nodiscard]] Note operator""_note(unsigned long long valeur);

} // namespace litteraux

} // namespace uin

#if defined(UIN_HAS_STD_FORMAT)
template <>
struct std::formatter<uin::Note> : std::formatter<double> {
    auto format(const uin::Note& note, std::format_context& ctx) const {
        return std::formatter<double>::format(note.valeur(), ctx);
    }
};
#endif
