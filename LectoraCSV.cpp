#include "LectoraCSV.h"
#include "Estudiante.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>

using namespace std;

void cargarEstudiantesDesdeCSV(Estudiante* vectorAlumnos[300],std::string rutaArchivo){
    srand(time(0)); //se inicia la semilla para los numeros aleatorios

    //aca se crea las listas para guardar por separado los nombres y apellidos
    string listaNombres[30];
    string listaApellidos[30];
    int totalRegistros = 0;

    //se abre el archivo CSV para lectura y ahora archivo es donde se leera todo
    ifstream archivo(rutaArchivo);
    if(!archivo.is_open()){
        cout << "No se pudo abrir el archivo " << rutaArchivo << endl;
        return;
    }

    string linea;

    //se lee la cabecera para ignorarla
    getline(archivo,linea);

    //se lee fila por fila a cada persona del archivo
    while(getline(archivo,linea) && totalRegistros < 30){
        stringstream ss(linea);
        string nombre, apellido;

        if(getline(ss,nombre, ',')&& getline(ss,apellido)){
            listaNombres[totalRegistros] = nombre;
            listaApellidos[totalRegistros] = apellido;
            totalRegistros++;
        }
    }

    archivo.close();

    //control para asegurarnos que el archivo no haya estado vacio o no lo haya leido correctamente
    if(totalRegistros == 0){
        cout << "El archivo no contiene datos validos para lectura." << endl;
        return;
    }

    //A continuacion se fabrican los 300 alumnos con una combinacion de los nombres y apellidos del archivo y otras caracteristicas

    int codigoContador = 1000; //el codigo de los alumnos empieza en 1000
    for(int i = 0; i < 300; i++){
        //se selecciona un indice de nombre y apellido al azar de los 30 registros guardados
        int indiceNombreAleatorio = rand() % totalRegistros;
        int indiceApellidoAleatorio = rand() % totalRegistros;
        //se asigna una carrera al azar
        int opcionCarrera = rand() % 4;
        string carreraAsignada;
        if(opcionCarrera == 0){
            carreraAsignada = "CS";
        }
        else if(opcionCarrera == 1){
            carreraAsignada = "SI";
        }
        else if(opcionCarrera == 2){
            carreraAsignada = "CE";
        }else{
            carreraAsignada = "TI";
        }
        //se genera el PPA que debe ser entre 1.00 y 2.00. Primero se genera un numero aleatorio que estara entre 0 y 1900, despues se le suma 100 para que el parametro pase de
        //100 a 2000 y por ultimo se le divide 100.0f (para mantener decimales y el tipo float) para que nos quede entre 1.00 y 20.00
        float ppaAleatorio = ((rand() % 1901) + 100) / 100.0f;

        //Ahora se instancian los estudiantes con punteros
        Estudiante* nuevoEstudiante = new Estudiante();

        //asignamos valores con la flecha porque trabajamos con punteros
        nuevoEstudiante->codigo = generarCodigoConsecutivo(carreraAsignada,codigoContador);
        nuevoEstudiante->apellidos = listaApellidos[indiceApellidoAleatorio];
        nuevoEstudiante->nombre = listaNombres[indiceNombreAleatorio];
        nuevoEstudiante->ppa = ppaAleatorio;

        //guardamos el puntero en el vector
        vectorAlumnos[i] = nuevoEstudiante;

        codigoContador++;//se aumenta el contador para el siguiente codigo
    }
    cout << "Se guardaron los 300 estudiantes en memoria dinamica." << endl;
}

