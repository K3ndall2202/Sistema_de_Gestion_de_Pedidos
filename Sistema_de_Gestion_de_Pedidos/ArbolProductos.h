#pragma once

#include "Modelos.h"

struct NodoArbol
{
    Producto producto;
    NodoArbol* izquierda;
    NodoArbol* derecha;
};

void insertarArbol(NodoArbol*& raiz, Producto producto);
NodoArbol* buscarArbol(NodoArbol* raiz, int codigo);
void mostrarArbolInorden(NodoArbol* raiz);
void liberarArbol(NodoArbol*& raiz);
