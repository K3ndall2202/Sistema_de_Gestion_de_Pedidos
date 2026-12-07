#include <iostream>
#include <iomanip>
#include "Pedidos.h"

using namespace std;

void mostrarPedido(Pedido pedido)
{
    cout << "Pedido #: " << pedido.numero << endl;
    cout << "Cliente: " << pedido.cliente << endl;
    cout << "Producto: " << pedido.producto << endl;
    cout << "Cantidad: " << pedido.cantidad << endl;
    cout << "Precio unitario: " << fixed << setprecision(2) << pedido.precioUnitario << endl;
    cout << "Total: " << fixed << setprecision(2) << pedido.total << endl;
    cout << "Estado: " << pedido.estado << endl;
}

bool existePedido(ColaPedidos& cola, NodoProcesado* procesados, int numero)
{
    return buscarPendiente(cola, numero) != NULL || buscarProcesado(procesados, numero) != NULL;
}

// Registra el pedido y lo agrega a la cola pendiente
//                      ↓
void registrarPedido(ArregloProductos& productos, ColaPedidos& cola, NodoProcesado* procesados, NodoHistorial*& historial)
{
    if (productos.cantidad == 0)
    {
        cout << "Primero debe registrar productos." << endl;
        return;
    }

    Pedido pedido;

    cout << "Ingrese el numero de pedido: ";
    cin >> pedido.numero;

    if (existePedido(cola, procesados, pedido.numero))
    {
        cout << "Ya existe un pedido con ese numero." << endl;
        return;
    }

    cin.ignore();
    cout << "Ingrese el nombre del cliente: ";
    getline(cin, pedido.cliente);

    cout << "Ingrese el codigo del producto: ";
    cin >> pedido.codigoProducto;

    int posicion = buscarIndiceCodigo(productos, pedido.codigoProducto);

    if (posicion == -1)
    {
        cout << "El producto no existe." << endl;
        return;
    }

    if (!productos.datos[posicion].disponible)
    {
        cout << "El producto no esta disponible." << endl;
        return;
    }

    cout << "Ingrese la cantidad: ";
    cin >> pedido.cantidad;

    if (pedido.cantidad <= 0)
    {
        cout << "La cantidad debe ser mayor que cero." << endl;
        return;
    }

    pedido.producto = productos.datos[posicion].nombre;
    pedido.precioUnitario = productos.datos[posicion].precio;
    pedido.total = pedido.precioUnitario * pedido.cantidad;
    pedido.estado = "Pendiente";

    encolarPedido(cola, pedido);

    pushHistorial(historial, "Pedido #" + to_string(pedido.numero) + " registrado");

    cout << "Pedido registrado correctamente." << endl;
    cout << "Total: " << fixed << setprecision(2) << pedido.total << endl;
}

// Procesa siempre el primer pedido de la cola
//                    ↓
void procesarPedido(ColaPedidos& cola, NodoProcesado*& procesados, NodoHistorial*& historial)
{
    Pedido pedido;

    if (!desencolarPedido(cola, pedido))
    {
        cout << "No hay pedidos pendientes." << endl;
        return;
    }

    cout << "\nPedido que se esta procesando:" << endl;
    mostrarPedido(pedido);

    pedido.estado = "Entregado";
    agregarProcesado(procesados, pedido);

    pushHistorial(historial, "Pedido #" + to_string(pedido.numero) + " entregado");

    cout << "Pedido entregado correctamente." << endl;
}

void consultarPedido(ColaPedidos& cola, NodoProcesado* procesados, int numero)
{
    NodoCola* pendiente = buscarPendiente(cola, numero);

    if (pendiente != NULL)
    {
        mostrarPedido(pendiente->pedido);
        return;
    }

    NodoProcesado* procesado = buscarProcesado(procesados, numero);

    if (procesado != NULL)
    {
        mostrarPedido(procesado->pedido);
        return;
    }

    cout << "Pedido no encontrado." << endl;
}

void menuConsultas(ColaPedidos& cola, NodoProcesado*& procesados, NodoHistorial*& historial)
{
    int opcion;

    do
    {
        cout << "\n----- CONSULTA DE PEDIDOS -----" << endl;
        cout << "1. Mostrar todos los pedidos" << endl;
        cout << "2. Buscar pedido por numero" << endl;
        cout << "3. Consultar estado de un pedido" << endl;
        cout << "4. Mostrar pedidos procesados" << endl;
        cout << "5. Eliminar pedido procesado" << endl;
        cout << "6. Volver" << endl;
        cout << "Seleccione una opcion: ";
        cin >> opcion;

        switch (opcion)
        {
        case 1:
            cout << "\nPEDIDOS PENDIENTES" << endl;
            mostrarPendientes(cola);
            cout << "\nPEDIDOS PROCESADOS" << endl;
            mostrarProcesados(procesados);
            break;

        case 2:
        case 3:
        {
            int numero;
            cout << "Ingrese el numero de pedido: ";
            cin >> numero;
            consultarPedido(cola, procesados, numero);
            break;
        }

        case 4:
            mostrarProcesados(procesados);
            break;

        case 5:
        {
            int numero;
            cout << "Ingrese el numero del pedido a eliminar: ";
            cin >> numero;

            if (eliminarProcesado(procesados, numero))
            {
                cout << "Pedido eliminado correctamente." << endl;
                pushHistorial(historial, "Pedido procesado #" + to_string(numero) + " eliminado");
            }
            else
            {
                cout << "Pedido no encontrado." << endl;
            }
            break;
        }

        case 6:
            break;

        default:
            cout << "Opcion no valida." << endl;
        }

    } while (opcion != 6);
}
