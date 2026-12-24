#include "penjat_maq.hpp"

penjat_maq::penjat_maq(const diccionari& D) : _dicc(&D), _reconstruccio(""), _errors(""),
                                              _provades(26, false), _nrondes(0)
{
}

penjat_maq::penjat_maq(const penjat_maq& a) : _dicc(a._dicc), _reconstruccio(a._reconstruccio), _errors(a._errors),
                                              _provades(a._provades), _nrondes(a._nrondes)
{
}

penjat_maq::penjat_maq& operator=(const penjat_maq& a) : _dicc(a._dicc), _reconstruccio(a._reconstruccio), _errors(a._errors),
                                              _provades(a._provades), _nrondes(a._nrondes)
{
    if(this != &a)
    {
        return *this;
    }
}

penjat_maq::~penjat_maq() noexcept
{
}

void penjat_maq::nova_paraula(nat k)
{
    _reconstruccio = string(k, '_');
    _errors = "";
    _provades = vector<bool> (26,false);
    _nrondes = 0;
}

void penjat_maq::registra_ronda(char c, const vector<nat>& on)
{
    if(c < 'A' or c > 'Z')
    {
        throw error(CARACTER_INVALID);
    }

    if(_provades[c - 'A'])
    {
        throw error(RONDA_REPETEIX_LLETRA);
    }

    bool es_valid = true;
    nat i = 0;
    while(es_valid and i < on.size())
    {
        if(on[i] >= _reconstruccio.size())
        {
            es_valid = false;
        }
        ++i;
    }
    if(not es_valid)
    {
        throw error(POSICIO_INVALIDA);
    }

    ++_nrondes;
    _provades[c - 'A'] = true;
    
    if(on.empty())
    {
        _errors += c;
    }

    for(nat j = 0; j < on.size(); ++j)
    {
        _reconstruccio[on[j]] = c;
    }
}

void penjat_maq::solucions_candidates(list<string>& candidates, char& seg_intent) const
{
    /*
    Aprovechamos los metodos que implementamos anteriormente para generar un patron y 
    listar las palabras que cumplan ese patron

    El patron consta de las posiciones que una ya sabe, y de las desconocidas, ponemos 
    todos los caracteres no probados como candidatos tal que 

    Palabra: ESTRES
    _reconstruccio: E S _ R E S

    vemos que nos falta solo una casilla por rellenar, supongamos que en la tabla _provades 
    solo nos quedan por probar las letras T,X y Z. Entonces en esa casilla tras llamar al metodo quedaria
    tal que 
    el patron q = ("E", "S", "TXZ", "R", "E", "S")
    
    para ser llamado al metodo de satisfan_patro
    */
    vector<string> q;
    construeix_patro(q);
    _dicc->satisfan_patro(q, candidates);

    seg_intent = '\0';
    if(candidates.size() >= 2)
    {
        string provades;
        for(char c = 'A'; c <= 'Z'; ++c)
        {
            if(_provades[c - 'A'])
            {
                provades += c;
            }
        }
        //Devuelve en seg_intent el caracter que no este en "Provades", dentro de la lista "candidates"
        seg_intent = word_toolkit::mes_frequent(provades, candidates);
    }
}

nat penjat_maq::nr_rondes() const noexcept
{
    return _nrondes;
}

nat penjat_maq::nr_errors() const noexcept
{
    return _errors.size();
}

string penjat_maq::errors() const noexcept
{
    return _errors;
}

string penjat_maq::reconstruccio_parcial() const noexcept
{
    return _reconstruccio;
}


// Coste: O(26·k), siendo k la longitud de la palabra.
void penjat_maq::construeix_patro(vector<string>& q) const
{
    //recorremos la tabla de caracteres no probados y los guardamos en un string
    string no_provades;
    for(char c = 'A'; c <= 'Z'; ++c)
    {   //Como la tabla es de letra de la A a la Z, podemos recorrer en un bucle de letras xd
        if(not _provades[c - 'A'])
        {
            no_provades += c;
        }
    }
    //extendemos el tamaño del vector q al mismo que reconstruccion, es decir la palabra que queremos adivinar
    q = vector<string>(_reconstruccio.size()); 
    for(nat i = 0; i < _reconstruccio.size(); ++i)
    {
        if(_reconstruccio[i] == '_')
        { //si la posicion de la palabra que montamos esta vacio, le guardamos todos los caracteres posibles
            q[i] = no_provades;
        }
        else
        {   //si la posicion ya esta ocupada por una letra, ponemos esa letra en la q,
            //es decir, esa posicion tiene un caracter seguro mientras que en las otras
            //todavia no se cual es la definitiva
            q[i] = string(1, _reconstruccio[i]);
        }
    }
}