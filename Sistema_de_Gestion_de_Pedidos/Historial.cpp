#include <iostream>
#include "Historial.h"

using namespace std;

// Agrega una operacion a la pila del historial
//                    ↓
void pushHistorial(NodoHistorial*& tope, string operacion)
{
    NodoHistorial* nuevo = new NodoHistorial;
    nuevo->operacion = operacion;
    nuevo->siguiente = tope;
    tope = nuevo;
}

// Muestra primero la ultima operacion realizada
//                       ↓
void mostrarHistorial(NodoHistorial* tope)
{
    if (tope == NULL)
    {
        cout << "No hay operaciones registradas." << endl;
        return;
    }

    cout << "\nHISTORIAL DE OPERACIONES" << endl;

    int numero = 1;

    while (tope != NULL)
    {
        cout << numero << ". " << tope->operacion << endl;
        tope = tope->siguiente;
        numero++;
    }
}

void liberarHistorial(NodoHistorial*& tope)
{
    while (tope != NULL)
    {
        NodoHistorial* borrar = tope;
        tope = tope->siguiente;
        delete borrar;
    }
}
