#include "word_toolkit.hpp"
#include <vector>

//Retorna cert si i només si les lletres de l’string s estan en ordre lexicogràfic ascendent.
//Coste: O(n) lineal donde n es el tamaño de la palabra s
bool word_toolkit::es_canonic(const string& s) noexcept
{
    bool compleix = true;

    unsigned int i = 0;
    
    while(compleix and i + 1 < s.size())
    {
        /*
            La condicion del while cubre el caso en el que la palabra este vacia
            o contenga solo una letra, el cual consideraremos true. 

            Si la letra actual es mayor que la letra siguiente, entonces no cumple
            que sea lexicograficamente ascendente

            ej: ADC ->   D > C, entonces es false. s[1] > s[2]
        */
        if(s[i] > s[i + 1]) compleix = false;
        else i++;
    }
    return compleix;
}

/*
Retorna el caràcter que no apareix a l’string excl i és el més freqüent en la llista de paraules
L, sent L una llista no buida de paraules formades exclusivament amb lletres majúscules de
la ’A’ a la ’Z’—excloses la ’Ñ’, ’Ç’, majúscules accentuades, .... En cas d’empat, retorna
el caràcter alfabèticament menor. Si l’string excl inclou totes les lletres de la ’A’ a la ’Z’
es retorna el caràcter ’\0’, és a dir, el caràcter de codi ASCII 0.
*/
//Coste: e(numero de letras excluidas) que acceden a vfrequencia, accesos O(1), mientras que para recorrer todas las palabras de la lista L es de m(longitud de la palabra) * n(numero de palabras de la lista)
//El coste total es la suma del coste de e + m * n, donde e es size de excl, m es el size de una palabra de la lista y n es la cantidad de la palabras de la lista
char word_toolkit::mes_frequent(const string& excl, const list<string>& L) noexcept {
    int freq[26] = {0};
    for (const string& paraula : L) {
        for (char c : paraula) {
            if (c >= 'A' && c <= 'Z') {
                ++freq[c - 'A'];
            }
        }
    }

    bool exclos[26] = {false};
    for (char c : excl) {
        if (c >= 'A' && c <= 'Z') {
            exclos[c - 'A'] = true;
        }
    }

    int max_freq = 0;
    char millor = '\0';
    for (int i = 0; i < 26; ++i) {
        if (!exclos[i] && freq[i] > max_freq) {
            max_freq = freq[i];
            millor = static_cast<char>('A' + i);
        }
    }
    return millor;
}
