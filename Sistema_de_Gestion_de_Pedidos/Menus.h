#pragma once

#include "Productos.h"
#include "ArbolProductos.h"
#include "Historial.h"

void agregarProducto(ArregloProductos& productos, NodoArbol*& raiz, NodoHistorial*& historial);
void menuProductos(ArregloProductos& productos, NodoArbol*& raiz, NodoHistorial*& historial);
void menuArbol(NodoArbol* raiz);
