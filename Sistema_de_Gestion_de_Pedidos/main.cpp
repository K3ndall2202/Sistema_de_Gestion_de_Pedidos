#include <iostream>
#include "Productos.h"
#include "Historial.h"
#include "ArbolProductos.h"
#include "ColaPedidos.h"
#include "ListaProcesados.h"
#include "Pedidos.h"
#include "Menus.h"

using namespace std;

int main()
{
    ArregloProductos productos;
    ColaPedidos cola;
    NodoProcesado* procesados = NULL;
    NodoHistorial* historial = NULL;
    NodoArbol* raiz = NULL;

    iniciarArreglo(productos);
    iniciarCola(cola);

    int opcion;

    do
    {
        cout << "\n========================================" << endl;
        cout << "SISTEMA DE GESTION DE PEDIDOS DE UNA CAFETERIA" << endl;
        cout << "========================================" << endl;
        cout << "1. Gestion de productos" << endl;
        cout << "2. Registrar pedido" << endl;
        cout << "3. Ver pedidos pendientes" << endl;
        cout << "4. Procesar pedido" << endl;
        cout << "5. Consultar pedidos" << endl;
        cout << "6. Historial de operaciones" << endl;
        cout << "7. Arbol de productos" << endl;
        cout << "8. Salir" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            menuProductos(productos, raiz, historial);
            break;

        case 2:
            registrarPedido(productos, cola, procesados, historial);
            break;

        case 3:
            mostrarPendientes(cola);
            mostrarSiguientePedido(cola);
            break;

        case 4:
            procesarPedido(cola, procesados, historial);
            break;

        case 5:
            menuConsultas(cola, procesados, historial);
            break;

        case 6:
            mostrarHistorial(historial);
            break;

        case 7:
            menuArbol(raiz);
            break;

        case 8:
            cout << "Saliendo del sistema..." << endl;
            break;

        default:
            cout << "Opcion no valida." << endl;
        }

    } while (opcion != 8);

    liberarArreglo(productos);
    liberarCola(cola);
    liberarProcesados(procesados);
    liberarHistorial(historial);
    liberarArbol(raiz);

    return 0;
}
