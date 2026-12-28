#pragma once
#include <stdexcept>

namespace uin {

class ErreurUIN : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class SaisieInterrompue final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

class ConflitDonnees final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

/// Un fichier de données est illisible, incohérent ou d'une version inconnue.
class FormatInvalide final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

/// Une opération sur un fichier a échoué (création, écriture, remplacement).
class ErreurFichier final : public ErreurUIN {
public:
    using ErreurUIN::ErreurUIN;
};

} // namespace uin
