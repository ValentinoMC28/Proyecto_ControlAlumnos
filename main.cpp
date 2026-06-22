#include <iostream>
#include "Estudiante.h"
#include "LectoraCSV.h"
#include "AVL.h"
#include "Hash.h"
#include "Heap.h"
#include "BusquedaCadenas.h"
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

    int opcion;
    do {
        cout << "\n================ MENU DE OPCIONES ================" << endl;
        cout << "1. Top 10 Mejores Estudiantes" << endl;
        cout << "2. Top 10 Peores Estudiantes" << endl;
        cout << "3. Buscar Estudiante por Apellido" << endl;
        cout << "4. Buscar Estudiante por ID" << endl;
        cout << "5. Salir" << endl;
        cout << "Seleccione una opcion: ";
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            opcion = 0;
        }

        switch(opcion) {
            case 1: {
                MaxHeap maxHeap;
                for(int i = 0; i < 300; i++){
                    if(vectorAlumnos[i] != nullptr){
                        maxHeap.insert(vectorAlumnos[i]);
                    }
                }
                cout << "\n--- 10 MEJORES ESTUDIANTES ---" << endl;
                for(int i = 0; i < 10; i++){
                    Estudiante* top = maxHeap.extractMax();
                    if(top) {
                        cout << i+1 << ". " << top->apellidos << ", " << top->nombre 
                             << " | PPA: " << top->ppa << endl;
                    }
                }
                break;
            }
            case 2: {
                MinHeap minHeap;
                for(int i = 0; i < 300; i++){
                    if(vectorAlumnos[i] != nullptr){
                        minHeap.insert(vectorAlumnos[i]);
                    }
                }
                cout << "\n--- 10 PEORES ESTUDIANTES  ---" << endl;
                for(int i = 0; i < 10; i++){
                    Estudiante* bottom = minHeap.extractMin();
                    if(bottom) {
                        cout << i+1 << ". " << bottom->apellidos << ", " << bottom->nombre 
                             << " | PPA: " << bottom->ppa << endl;
                    }
                }
                break;
            }
            case 3: {
                string patronBusqueda;
                cout << "Ingrese el fragmento de apellido a buscar: ";
                cin >> patronBusqueda;
                cout << "\nResultados de la busqueda para '" << patronBusqueda << "':" << endl;
                bool encontradoKMP = false;
                for(int i = 0; i < 300; i++){
                    if(vectorAlumnos[i] != nullptr){
                        if(buscarKMP(vectorAlumnos[i]->apellidos, patronBusqueda)){
                            cout << "- " << vectorAlumnos[i]->apellidos << ", " << vectorAlumnos[i]->nombre 
                                 << " (ID: " << vectorAlumnos[i]->codigo << ")" << endl;
                            encontradoKMP = true;
                        }
                    }
                }
                if(!encontradoKMP){
                    cout << "No se encontraron coincidencias." << endl;
                }
                break;
            }
            case 4: {
                string idBusqueda;
                cout << "Ingrese el ID del estudiante a buscar: ";
                cin >> idBusqueda;
                Estudiante* encontrado = tablaAlumnos.lookup(idBusqueda);
                if(encontrado != nullptr){
                    cout << "\n >> ENCONTRADO: " << encontrado->apellidos << ", " << encontrado->nombre
                         << " | PPA: " << encontrado->ppa << endl;
                }else{
                    cout << "\n >> No se encontro ningun estudiante con el ID '" << idBusqueda << "'." << endl;
                }
                break;
            }
            case 5:
                cout << "Saliendo del programa..." << endl;
                break;
            default:
                cout << "Opcion invalida, intente de nuevo." << endl;
        }
    } while(opcion != 5);

    return 0;
}

