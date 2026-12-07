#include <iostream>
#include <iomanip>
#include "ColaPedidos.h"

using namespace std;

static void mostrarPedidoCola(Pedido pedido)
{
    cout << "Pedido #: " << pedido.numero << endl;
    cout << "Cliente: " << pedido.cliente << endl;
    cout << "Producto: " << pedido.producto << endl;
    cout << "Cantidad: " << pedido.cantidad << endl;
    cout << "Precio unitario: " << fixed << setprecision(2) << pedido.precioUnitario << endl;
    cout << "Total: " << fixed << setprecision(2) << pedido.total << endl;
    cout << "Estado: " << pedido.estado << endl;
}

void iniciarCola(ColaPedidos& cola)
{
    cola.frente = NULL;
    cola.final = NULL;
}

bool colaVacia(ColaPedidos& cola)
{
    return cola.frente == NULL;
}

// Agrega el pedido al final de la cola
//                 ↓
void encolarPedido(ColaPedidos& cola, Pedido pedido)
{
    NodoCola* nuevo = new NodoCola;
    nuevo->pedido = pedido;
    nuevo->siguiente = NULL;

    if (cola.final == NULL)
    {
        cola.frente = nuevo;
        cola.final = nuevo;
    }
    else
    {
        cola.final->siguiente = nuevo;
        cola.final = nuevo;
    }
}

// Saca el primer pedido de la cola
//               ↓
bool desencolarPedido(ColaPedidos& cola, Pedido& pedido)
{
    if (colaVacia(cola))
    {
        return false;
    }

    NodoCola* borrar = cola.frente;
    pedido = borrar->pedido;
    cola.frente = cola.frente->siguiente;

    if (cola.frente == NULL)
    {
        cola.final = NULL;
    }

    delete borrar;
    return true;
}

void mostrarPendientes(ColaPedidos& cola)
{
    if (colaVacia(cola))
    {
        cout << "No hay pedidos pendientes." << endl;
        return;
    }

    NodoCola* actual = cola.frente;

    while (actual != NULL)
    {
        cout << "\n";
        mostrarPedidoCola(actual->pedido);
        actual = actual->siguiente;
    }
}

NodoCola* buscarPendiente(ColaPedidos& cola, int numero)
{
    NodoCola* actual = cola.frente;

    while (actual != NULL)
    {
        if (actual->pedido.numero == numero)
        {
            return actual;
        }

        actual = actual->siguiente;
    }

    return NULL;
}

void mostrarSiguientePedido(ColaPedidos& cola)
{
    if (colaVacia(cola))
    {
        cout << "No hay pedidos pendientes." << endl;
        return;
    }

    cout << "\nSiguiente pedido por atender:" << endl;
    mostrarPedidoCola(cola.frente->pedido);
}

void liberarCola(ColaPedidos& cola)
{
    while (cola.frente != NULL)
    {
        NodoCola* borrar = cola.frente;
        cola.frente = cola.frente->siguiente;
        delete borrar;
    }

    cola.final = NULL;
}
