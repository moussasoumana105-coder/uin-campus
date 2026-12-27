#include "uincampus/note.hpp"
#include <stdexcept>
#include <string>

namespace uin {

Note::Note(double valeur) : valeur_{valeur}
{
    if (!estNoteValide(valeur_)) {
        throw std::invalid_argument("Note invalide : " + std::to_string(valeur_) +
                                    " (attendu entre " + std::to_string(noteMin) + " et " +
                                    std::to_string(noteMax) + ")");
    }
}

Note Note::depuisBareme(double valeur, double bareme)
{
    if (!(bareme > 0.0)) {
        throw std::invalid_argument("Barème invalide : " + std::to_string(bareme));
    }
    return Note{valeur * noteMax / bareme};
}

} // namespace uin
