#include "penjat_hum.hpp"
#include <random>

void penjat_hum::neteja_lletres(bool provades[26]) noexcept {
    for (int i = 0; i < 26; ++i) {
        provades[i] = false;
    }
}

error penjat_hum::fer_error(int codi) {
    // Verifica el constructor exacte d'error en <esin/error> del vostre entorn.
    switch (codi) {
        case DICC_BUIT:
            return error(DICC_BUIT, "penjat_hum", "Diccionari buit.");
        case ERRORS_INCORRECTE:
            return error(ERRORS_INCORRECTE, "penjat_hum", "Nombre d'errors no pot zero.");
        case CARACTER_INVALID:
            return error(CARACTER_INVALID, "penjat_hum", "Caracter invalid.");
        case RONDA_REPETEIX_LLETRA:
            return error(RONDA_REPETEIX_LLETRA, "penjat_hum", "Es repeteix una lletra ja registrada.");
        case PARTIDA_ACABADA:
            return error(PARTIDA_ACABADA, "penjat_hum", "La partida ja s'ha acabat.");
        default:
            return error(codi, "penjat_hum", "Error desconegut.");
    }
}

// Cost: O(1) (excloent el cost intern de diccionari::num_pal()).
penjat_hum::penjat_hum(const diccionari& D)
    : _dicc(&D),
      _paraula(),
      _reconstruccio(),
      _errors(),
      _max_errors(0),
      _nr_rondes(0),
      _encerts_restants(0),
      _partida_activa(false) {
    neteja_lletres(_provades);
    if (_dicc->num_pal() == 0) {
        throw fer_error(DICC_BUIT);
    }
}

// Cost: O(K + E), on K és la longitud de _paraula i E el nombre d'errors.
penjat_hum::penjat_hum(const penjat_hum& a)
    : _dicc(a._dicc),
      _paraula(a._paraula),
      _reconstruccio(a._reconstruccio),
      _errors(a._errors),
      _max_errors(a._max_errors),
      _nr_rondes(a._nr_rondes),
      _encerts_restants(a._encerts_restants),
      _partida_activa(a._partida_activa) {
    for (int i = 0; i < 26; ++i) {
        _provades[i] = a._provades[i];
    }
}

// Cost: O(K + E).
penjat_hum& penjat_hum::operator=(const penjat_hum& a) {
    if (this != &a) {
        _dicc = a._dicc;
        _paraula = a._paraula;
        _reconstruccio = a._reconstruccio;
        _errors = a._errors;
        _max_errors = a._max_errors;
        _nr_rondes = a._nr_rondes;
        _encerts_restants = a._encerts_restants;
        _partida_activa = a._partida_activa;
        for (int i = 0; i < 26; ++i) {
            _provades[i] = a._provades[i];
        }
    }
    return *this;
}

// Cost: O(1).
penjat_hum::~penjat_hum() noexcept {
}

// Cost: O(K + cost de num_pal() i operator[] del diccionari).
void penjat_hum::nova_paraula(nat num_err) {
    if (num_err == 0) {
        throw fer_error(ERRORS_INCORRECTE);
    }
    nat n = _dicc->num_pal();
    if (n == 0) {
        throw fer_error(DICC_BUIT);
    }

    static mt19937 rng(random_device{}());
    uniform_int_distribution<nat> dist(0, n - 1);
    nat idx = dist(rng);

    _paraula = (*_dicc)[idx];
    _reconstruccio.assign(_paraula.size(), '_');
    _errors.clear();
    _max_errors = num_err;
    _nr_rondes = 0;
    _encerts_restants = static_cast<nat>(_paraula.size());
    _partida_activa = true;
    neteja_lletres(_provades);
}

// Cost: O(K), on K és la longitud de la paraula secreta.
string penjat_hum::registra_ronda(char c) {
    if (!_partida_activa || final()) {
        throw fer_error(PARTIDA_ACABADA);
    }
    if (c < 'A' || c > 'Z') {
        throw fer_error(CARACTER_INVALID);
    }
    int idx_lletra = c - 'A';
    if (_provades[idx_lletra]) {
        throw fer_error(RONDA_REPETEIX_LLETRA);
    }

    _provades[idx_lletra] = true;
    ++_nr_rondes;

    bool encert = false;
    for (size_t i = 0; i < _paraula.size(); ++i) {
        if (_paraula[i] == c && _reconstruccio[i] == '_') {
            _reconstruccio[i] = c;
            --_encerts_restants;
            encert = true;
        }
    }

    if (!encert) {
        _errors.push_back(c);
    }

    if (_encerts_restants == 0 || _errors.size() >= _max_errors) {
        _partida_activa = false;
    }

    return _reconstruccio;
}

// Cost: O(1).
nat penjat_hum::nr_rondes() const noexcept {
    return _nr_rondes;
}

// Cost: O(1).
nat penjat_hum::nr_errors() const noexcept {
    return static_cast<nat>(_errors.size());
}

// Cost: O(E).
string penjat_hum::errors() const noexcept {
    return _errors;
}

// Cost: O(K).
string penjat_hum::reconstruccio_parcial() const noexcept {
    return _reconstruccio;
}

// Cost: O(1).
bool penjat_hum::final() const noexcept {
    return !_partida_activa || _encerts_restants == 0 || _errors.size() >= _max_errors;
}
