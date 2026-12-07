#include <iostream>
#include <iomanip>
#include "ArbolProductos.h"

using namespace std;

// Inserta productos en el arbol usando el codigo
//                    ↓
void insertarArbol(NodoArbol*& raiz, Producto producto)
{
    if (raiz == NULL)
    {
        raiz = new NodoArbol;
        raiz->producto = producto;
        raiz->izquierda = NULL;
        raiz->derecha = NULL;
        return;
    }

    if (producto.codigo < raiz->producto.codigo)
    {
        insertarArbol(raiz->izquierda, producto);
    }
    else if (producto.codigo > raiz->producto.codigo)
    {
        insertarArbol(raiz->derecha, producto);
    }
}

// Busca un producto por codigo dentro del arbol
//                    ↓
NodoArbol* buscarArbol(NodoArbol* raiz, int codigo)
{
    if (raiz == NULL || raiz->producto.codigo == codigo)
    {
        return raiz;
    }

    if (codigo < raiz->producto.codigo)
    {
        return buscarArbol(raiz->izquierda, codigo);
    }

    return buscarArbol(raiz->derecha, codigo);
}

// Recorre el arbol en inorden
//             ↓
void mostrarArbolInorden(NodoArbol* raiz)
{
    if (raiz != NULL)
    {
        mostrarArbolInorden(raiz->izquierda);

        cout << raiz->producto.codigo
             << " - " << raiz->producto.nombre
             << " - " << fixed << setprecision(2)
             << raiz->producto.precio << endl;

        mostrarArbolInorden(raiz->derecha);
    }
}

void liberarArbol(NodoArbol*& raiz)
{
    if (raiz != NULL)
    {
        liberarArbol(raiz->izquierda);
        liberarArbol(raiz->derecha);
        delete raiz;
        raiz = NULL;
    }
}
