#pragma once

#include "Modelos.h"

struct NodoCola
{
    Pedido pedido;
    NodoCola* siguiente;
};

struct ColaPedidos
{
    NodoCola* frente;
    NodoCola* final;
};

void iniciarCola(ColaPedidos& cola);
bool colaVacia(ColaPedidos& cola);
void encolarPedido(ColaPedidos& cola, Pedido pedido);
bool desencolarPedido(ColaPedidos& cola, Pedido& pedido);
void mostrarPendientes(ColaPedidos& cola);
NodoCola* buscarPendiente(ColaPedidos& cola, int numero);
void mostrarSiguientePedido(ColaPedidos& cola);
void liberarCola(ColaPedidos& cola);
