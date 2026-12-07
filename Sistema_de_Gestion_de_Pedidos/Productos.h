#pragma once

#include "Modelos.h"

struct ArregloProductos
{
    Producto* datos;
    int cantidad;
    int capacidad;
};

void iniciarArreglo(ArregloProductos& productos);
void liberarArreglo(ArregloProductos& productos);
void ampliarArreglo(ArregloProductos& productos);
int buscarIndiceCodigo(ArregloProductos& productos, int codigo);
void mostrarProducto(Producto producto);
void mostrarProductos(ArregloProductos& productos);
void ordenarPorCodigo(ArregloProductos& productos);
void ordenarPorNombre(ArregloProductos& productos);
void ordenarPorPrecio(ArregloProductos& productos);
void busquedaSecuencialNombre(ArregloProductos& productos);
void busquedaBinariaCodigo(ArregloProductos& productos);
