#include <iostream>
#include <iomanip>
#include "ListaProcesados.h"

using namespace std;

static void mostrarPedidoProcesado(Pedido pedido)
{
    cout << "Pedido #: " << pedido.numero << endl;
    cout << "Cliente: " << pedido.cliente << endl;
    cout << "Producto: " << pedido.producto << endl;
    cout << "Cantidad: " << pedido.cantidad << endl;
    cout << "Precio unitario: " << fixed << setprecision(2) << pedido.precioUnitario << endl;
    cout << "Total: " << fixed << setprecision(2) << pedido.total << endl;
    cout << "Estado: " << pedido.estado << endl;
}

// Agrega un pedido al final de la lista enlazada
//                     ↓
void agregarProcesado(NodoProcesado*& inicio, Pedido pedido)
{
    NodoProcesado* nuevo = new NodoProcesado;
    nuevo->pedido = pedido;
    nuevo->siguiente = NULL;

    if (inicio == NULL)
    {
        inicio = nuevo;
    }
    else
    {
        NodoProcesado* actual = inicio;

        while (actual->siguiente != NULL)
        {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

NodoProcesado* buscarProcesado(NodoProcesado* inicio, int numero)
{
    while (inicio != NULL)
    {
        if (inicio->pedido.numero == numero)
        {
            return inicio;
        }

        inicio = inicio->siguiente;
    }

    return NULL;
}

void mostrarProcesados(NodoProcesado* inicio)
{
    if (inicio == NULL)
    {
        cout << "No hay pedidos procesados." << endl;
        return;
    }

    while (inicio != NULL)
    {
        cout << "\n";
        mostrarPedidoProcesado(inicio->pedido);
        inicio = inicio->siguiente;
    }
}

// Elimina un pedido y vuelve a unir los enlaces
//                    ↓
bool eliminarProcesado(NodoProcesado*& inicio, int numero)
{
    NodoProcesado* actual = inicio;
    NodoProcesado* anterior = NULL;

    while (actual != NULL && actual->pedido.numero != numero)
    {
        anterior = actual;
        actual = actual->siguiente;
    }

    if (actual == NULL)
    {
        return false;
    }

    if (anterior == NULL)
    {
        inicio = actual->siguiente;
    }
    else
    {
        anterior->siguiente = actual->siguiente;
    }

    delete actual;
    return true;
}

void liberarProcesados(NodoProcesado*& inicio)
{
    while (inicio != NULL)
    {
        NodoProcesado* borrar = inicio;
        inicio = inicio->siguiente;
        delete borrar;
    }
}
