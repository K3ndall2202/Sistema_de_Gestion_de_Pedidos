#include <iostream>
#include "Menus.h"

using namespace std;

void agregarProducto(ArregloProductos& productos, NodoArbol*& raiz, NodoHistorial*& historial)
{
    Producto producto;

    cout << "Ingrese el codigo del producto: ";
    cin >> producto.codigo;

    if (buscarIndiceCodigo(productos, producto.codigo) != -1)
    {
        cout << "Ya existe un producto con ese codigo." << endl;
        return;
    }

    cin.ignore();

    cout << "Ingrese el nombre: ";
    getline(cin, producto.nombre);

    cout << "Ingrese la categoria: ";
    getline(cin, producto.categoria);

    cout << "Ingrese el precio: ";
    cin >> producto.precio;

    if (producto.precio < 0)
    {
        cout << "El precio no puede ser negativo." << endl;
        return;
    }

    int disponible;
    cout << "Disponible? (1 = Si, 0 = No): ";
    cin >> disponible;

    if (disponible != 0 && disponible != 1)
    {
        cout << "La disponibilidad debe ser 1 o 0." << endl;
        return;
    }

    producto.disponible = disponible == 1;

    if (productos.cantidad == productos.capacidad)
    {
        ampliarArreglo(productos);
    }

    productos.datos[productos.cantidad] = producto;
    productos.cantidad++;

    insertarArbol(raiz, producto);
    pushHistorial(historial, "Producto #" + to_string(producto.codigo) + " agregado");

    cout << "Producto agregado correctamente." << endl;
}

void menuProductos(ArregloProductos& productos, NodoArbol*& raiz, NodoHistorial*& historial)
{
    int opcion;

    do
    {
        cout << "\n----- GESTION DE PRODUCTOS -----" << endl;
        cout << "1. Agregar producto" << endl;
        cout << "2. Mostrar productos" << endl;
        cout << "3. Ordenar por codigo" << endl;
        cout << "4. Ordenar por nombre" << endl;
        cout << "5. Ordenar por precio" << endl;
        cout << "6. Buscar por nombre" << endl;
        cout << "7. Buscar por codigo" << endl;
        cout << "8. Volver" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            agregarProducto(productos, raiz, historial);
            break;

        case 2:
            mostrarProductos(productos);
            break;

        case 3:
            ordenarPorCodigo(productos);
            mostrarProductos(productos);
            break;

        case 4:
            ordenarPorNombre(productos);
            mostrarProductos(productos);
            break;

        case 5:
            ordenarPorPrecio(productos);
            mostrarProductos(productos);
            break;

        case 6:
            busquedaSecuencialNombre(productos);
            break;

        case 7:
            busquedaBinariaCodigo(productos);
            break;

        case 8:
            break;

        default:
            cout << "Opcion no valida." << endl;
        }

    } while (opcion != 8);
}

void menuArbol(NodoArbol* raiz)
{
    int opcion;

    do
    {
        cout << "\n----- ARBOL DE PRODUCTOS -----" << endl;
        cout << "1. Mostrar productos en inorden" << endl;
        cout << "2. Buscar producto por codigo" << endl;
        cout << "3. Volver" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            if (raiz == NULL)
            {
                cout << "El arbol esta vacio." << endl;
            }
            else
            {
                mostrarArbolInorden(raiz);
            }
            break;

        case 2:
        {
            int codigo;
            cout << "Ingrese el codigo del producto: ";
            cin >> codigo;

            NodoArbol* encontrado = buscarArbol(raiz, codigo);

            if (encontrado != NULL)
            {
                mostrarProducto(encontrado->producto);
            }
            else
            {
                cout << "Producto no encontrado." << endl;
            }
            break;
        }

        case 3:
            break;

        default:
            cout << "Opcion no valida." << endl;
        }

    } while (opcion != 3);
}
