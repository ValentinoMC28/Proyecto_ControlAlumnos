#include <iostream>
#include "Estudiante.h"
#include "LectoraCSV.h"
#include "AVL.h"
#include "Hash.h"
using namespace std;

int main(){


    Estudiante* vectorAlumnos[300] = {nullptr};

    cout << "  SISTEMA INTEGRADO DE GESTION ESTUDIANTIL - EDA II " << endl;
    cout << "Iniciando la carga de datos..." << endl;

    cargarEstudiantesDesdeCSV(vectorAlumnos,"nombre_apellido.csv");

    /*

    cout << "\n          MUESTRA DE ALUMNOS GENERADOS              " << endl;

    for(int i = 0; i < 3; i++){
        if(vectorAlumnos[i] != nullptr){
            cout << "Alumno [" << i << "]: "
                << "ID: " << vectorAlumnos[i]->codigo << " | "
                << "Apellido y nombre: " << vectorAlumnos[i]->apellidos << ", " << vectorAlumnos[i]->nombre << " | "
                << "PPA: " << vectorAlumnos[i]->ppa << endl;
        }
    }

    cout << "..." << endl;

    if(vectorAlumnos[299] != nullptr){
        cout << "Alumno [299]"
                << "ID: " << vectorAlumnos[299]->codigo << " | "
                << "Apellido y nombre: " << vectorAlumnos[299]->apellidos << ", " << vectorAlumnos[299]->nombre << " | "
                << "PPA: " << vectorAlumnos[299]->ppa << endl;
    }

    */

    /*
    cout << "====================================================" << endl;
    cout << "\nGenerando Arbol AVL de estudiantes..." << endl;
    for(int i = 0; i < 300; i++){
        if(vectorAlumnos[i] != nullptr){
            root = insert(root,vectorAlumnos[i]);
        }
    }

    cout << "Arbol AVL generado y balanceado correctamente." << endl;

    cout << "Listado de alumnos alfabeticamente gracias al arbol AVL: " << endl;
    inorder(root);
    cout << "Altura final del Arbol AVL: " << getHeight(root) << endl;
    return 0;
    */
    cout << "\nGenerando Tabla Hash para busquedas directas..." << endl;
    HashTable tablaAlumnos;

    for(int i = 0; i < 300; i++){
        if(vectorAlumnos[i] != nullptr){
            //codigo como key y el puntero de Alumno como valor
            tablaAlumnos.insert(vectorAlumnos[i]->codigo, vectorAlumnos[i]);
        }
    }
    cout << "Tabla Hash generada con exito: (Size: 307)." << endl;
    tablaAlumnos.display();
    cout << "\nPrueba de busqueda por ID:" << endl;
    string idReal = vectorAlumnos[0]->codigo;
    string idFalso = "ZZ9999";

    cout << "Buscando ID [" << idReal << "] ..."  << endl;
    Estudiante* encontrado = tablaAlumnos.lookup(idReal);

    if(encontrado != nullptr){
        cout << " >> EXITOSO: El alumno es " << encontrado->apellidos << ", " << encontrado->nombre
             << " | PPA: " << encontrado->ppa << endl;
    }else{
        cout << " >> ERROR: No se encontro el ID." << endl;
    }

    cout << "Buscando ID [" << idFalso << "] ..."  << endl;
    Estudiante* noEncontrado = tablaAlumnos.lookup(idFalso);

    if(noEncontrado != nullptr){
        cout << " >> EXITOSO: El alumno es " << noEncontrado->apellidos << endl;
    }else{
        cout << " >> CORRECTO: El sistema confirmo que el ID " << idFalso << " no existe." << endl;
    }

    cout << "\nPresione Enter para salir...";
    cin.get();
}

