#ifndef ESTUDIANTE_H_INCLUDED
#define ESTUDIANTE_H_INCLUDED
#include <string>

struct Estudiante{
    std::string codigo;
    std::string apellidos;
    std::string nombre;
    float ppa;
};


std::string generarCodigoConsecutivo(std::string carrera,int numero);
#endif //ESTUDIANTE_H_INCLUDED
