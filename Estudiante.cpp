#include "Estudiante.h"

std::string generarCodigoConsecutivo(std::string carrera, int numero) {
    return carrera + std::to_string(numero);
}
