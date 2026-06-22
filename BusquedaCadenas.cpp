#include "BusquedaCadenas.h"
#include <iostream>
#include <cctype>

void computeLPSArray(const std::string& pat, int M, std::vector<int>& lps) {
    // Calcula el arreglo LPS (Longest Proper Prefix which is also Suffix).
    // Esto preprocesa el patrón para saber cuántos caracteres podemos saltar en caso de una falla en la coincidencia.
    int len = 0;
    lps[0] = 0;
    int i = 1;

    while (i < M) {
        if (pat[i] == pat[len]) {
            len++;
            lps[i] = len;
            i++;
        } else {
            if (len != 0) {
                len = lps[len - 1];
            } else {
                lps[i] = 0;
                i++;
            }
        }
    }
}

bool buscarKMP(const std::string& txt, const std::string& pat) {
    // 1. Convertir el texto y el patrón a mayúsculas para ignorar diferencias entre "A" y "a".
    // 2. Preprocesar el patrón para obtener su tabla LPS.
    // 3. Recorrer el texto de izquierda a derecha buscando coincidencias con el patrón.
    // 4. Si hay una coincidencia completa, retornar verdadero.
    // 5. Si hay una discrepancia y ya habíamos coincidido en algunos caracteres, usar la tabla LPS
    //    para evitar volver a revisar.
    // 6. Si se revisa todo el texto y no hay coincidencia, retornar falso.

    if (pat.empty()) return true;
    if (txt.empty()) return false;

    // Convertir ambas a mayúsculas para búsqueda insensible a mayúsculas/minúsculas
    std::string txtUpper = txt;
    std::string patUpper = pat;
    for(char &c : txtUpper) c = toupper(static_cast<unsigned char>(c));
    for(char &c : patUpper) c = toupper(static_cast<unsigned char>(c));

    int M = patUpper.length();
    int N = txtUpper.length();

    std::vector<int> lps(M);
    computeLPSArray(patUpper, M, lps);

    int i = 0; 
    int j = 0; 
    while ((N - i) >= (M - j)) {
        if (patUpper[j] == txtUpper[i]) {
            j++;
            i++;
        }

        if (j == M) {
            return true; // Se encontró coincidencia
        } else if (i < N && patUpper[j] != txtUpper[i]) {
            if (j != 0) {
                j = lps[j - 1];
            } else {
                i = i + 1;
            }
        }
    }
    return false;
}
