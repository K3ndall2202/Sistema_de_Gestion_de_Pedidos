#pragma once

#include "Productos.h"
#include "ColaPedidos.h"
#include "ListaProcesados.h"
#include "Historial.h"

void mostrarPedido(Pedido pedido);
bool existePedido(ColaPedidos& cola, NodoProcesado* procesados, int numero);
void registrarPedido(ArregloProductos& productos, ColaPedidos& cola, NodoProcesado* procesados, NodoHistorial*& historial);
void procesarPedido(ColaPedidos& cola, NodoProcesado*& procesados, NodoHistorial*& historial);
void consultarPedido(ColaPedidos& cola, NodoProcesado* procesados, int numero);
void menuConsultas(ColaPedidos& cola, NodoProcesado*& procesados, NodoHistorial*& historial);
