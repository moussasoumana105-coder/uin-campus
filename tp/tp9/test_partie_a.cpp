#include "tableau_notes.hpp"
#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    TableauNotes a{3};
    a[0] = 12.0;
    a[1] = 15.0;
    a[2] = 9.0;

    // Copie profonde
    TableauNotes b = a;
    b[0] = 20.0;
    assert(a[0] == 12.0);
    assert(b[0] == 20.0);

    // Affectation par copie + auto-affectation
    TableauNotes c{1};
    c = a;
    assert(c.taille() == 3 && c[2] == 9.0);
    c = c;
    assert(c.taille() == 3 && c[2] == 9.0);

    // Déplacement + auto-affectation par déplacement
    TableauNotes d = std::move(c);
    assert(d.taille() == 3 && c.taille() == 0);
    d = std::move(d);
    assert(d.taille() == 3);

    // Réallocations dans std::vector
    std::vector<TableauNotes> v;
    for (int i{0}; i < 100; ++i) {
        v.push_back(TableauNotes{50});
    }
    assert(v.size() == 100);

    std::cout << "TP 9 Partie A : OK\n";
    return 0;
}
