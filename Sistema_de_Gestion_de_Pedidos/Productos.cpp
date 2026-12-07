#include <iostream>
#include <iomanip>
#include "Productos.h"

using namespace std;

// Inicia el arreglo dinamico de productos
//                 ↓
void iniciarArreglo(ArregloProductos& productos)
{
    productos.capacidad = 5;
    productos.cantidad = 0;
    productos.datos = new Producto[productos.capacidad];
}

// Libera el espacio usado por el arreglo
//                 ↓
void liberarArreglo(ArregloProductos& productos)
{
    delete[] productos.datos;
    productos.datos = NULL;
    productos.cantidad = 0;
    productos.capacidad = 0;
}

// Aumenta el espacio cuando el arreglo se llena
//                     ↓
void ampliarArreglo(ArregloProductos& productos)
{
    int nuevaCapacidad = productos.capacidad * 2;
    Producto* nuevo = new Producto[nuevaCapacidad];

    for (int i = 0; i < productos.cantidad; i++)
    {
        nuevo[i] = productos.datos[i];
    }

    delete[] productos.datos;
    productos.datos = nuevo;
    productos.capacidad = nuevaCapacidad;
}

// Busca un producto por codigo de forma secuencial
//                     ↓
int buscarIndiceCodigo(ArregloProductos& productos, int codigo)
{
    for (int i = 0; i < productos.cantidad; i++)
    {
        if (productos.datos[i].codigo == codigo)
        {
            return i;
        }
    }

    return -1;
}

void mostrarProducto(Producto producto)
{
    cout << "Codigo: " << producto.codigo << endl;
    cout << "Nombre: " << producto.nombre << endl;
    cout << "Categoria: " << producto.categoria << endl;
    cout << "Precio: " << fixed << setprecision(2) << producto.precio << endl;

    if (producto.disponible)
    {
        cout << "Disponibilidad: Disponible" << endl;
    }
    else
    {
        cout << "Disponibilidad: No disponible" << endl;
    }
}

void mostrarProductos(ArregloProductos& productos)
{
    if (productos.cantidad == 0)
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    for (int i = 0; i < productos.cantidad; i++)
    {
        cout << "\nProducto " << i + 1 << endl;
        mostrarProducto(productos.datos[i]);
    }
}

// Ordena los productos con Bubble Sort
//                 ↓
void ordenarPorCodigo(ArregloProductos& productos)
{
    for (int i = 0; i < productos.cantidad - 1; i++)
    {
        for (int j = 0; j < productos.cantidad - 1 - i; j++)
        {
            if (productos.datos[j].codigo > productos.datos[j + 1].codigo)
            {
                Producto auxiliar = productos.datos[j];
                productos.datos[j] = productos.datos[j + 1];
                productos.datos[j + 1] = auxiliar;
            }
        }
    }
}

void ordenarPorNombre(ArregloProductos& productos)
{
    for (int i = 0; i < productos.cantidad - 1; i++)
    {
        for (int j = 0; j < productos.cantidad - 1 - i; j++)
        {
            if (productos.datos[j].nombre > productos.datos[j + 1].nombre)
            {
                Producto auxiliar = productos.datos[j];
                productos.datos[j] = productos.datos[j + 1];
                productos.datos[j + 1] = auxiliar;
            }
        }
    }
}

void ordenarPorPrecio(ArregloProductos& productos)
{
    for (int i = 0; i < productos.cantidad - 1; i++)
    {
        for (int j = 0; j < productos.cantidad - 1 - i; j++)
        {
            if (productos.datos[j].precio > productos.datos[j + 1].precio)
            {
                Producto auxiliar = productos.datos[j];
                productos.datos[j] = productos.datos[j + 1];
                productos.datos[j + 1] = auxiliar;
            }
        }
    }
}

// Primera busqueda: secuencial por nombre
//                    ↓
void busquedaSecuencialNombre(ArregloProductos& productos)
{
    if (productos.cantidad == 0)
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    string nombre;
    cin.ignore();

    cout << "Ingrese el nombre del producto: ";
    getline(cin, nombre);

    bool encontrado = false;

    for (int i = 0; i < productos.cantidad; i++)
    {
        if (productos.datos[i].nombre == nombre)
        {
            mostrarProducto(productos.datos[i]);
            encontrado = true;
        }
    }

    if (!encontrado)
    {
        cout << "Producto no encontrado." << endl;
    }
}

// Segunda busqueda: binaria por codigo
//                   ↓
void busquedaBinariaCodigo(ArregloProductos& productos)
{
    if (productos.cantidad == 0)
    {
        cout << "No hay productos registrados." << endl;
        return;
    }

    ordenarPorCodigo(productos);

    int codigo;
    cout << "Ingrese el codigo del producto: ";
    cin >> codigo;

    int inicio = 0;
    int fin = productos.cantidad - 1;
    int encontrado = -1;

    while (inicio <= fin)
    {
        int medio = (inicio + fin) / 2;

        if (productos.datos[medio].codigo == codigo)
        {
            encontrado = medio;
            break;
        }
        else if (codigo < productos.datos[medio].codigo)
        {
            fin = medio - 1;
        }
        else
        {
            inicio = medio + 1;
        }
    }

    if (encontrado != -1)
    {
        mostrarProducto(productos.datos[encontrado]);
    }
    else
    {
        cout << "Producto no encontrado." << endl;
    }
}
