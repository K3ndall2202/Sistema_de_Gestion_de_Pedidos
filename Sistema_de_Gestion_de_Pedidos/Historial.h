#pragma once

#include <string>

using namespace std;

struct NodoHistorial
{
    string operacion;
    NodoHistorial* siguiente;
};

void pushHistorial(NodoHistorial*& tope, string operacion);
void mostrarHistorial(NodoHistorial* tope);
void liberarHistorial(NodoHistorial*& tope);
