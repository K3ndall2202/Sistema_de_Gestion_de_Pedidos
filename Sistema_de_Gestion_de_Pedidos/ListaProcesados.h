#pragma once

#include "Modelos.h"

struct NodoProcesado
{
    Pedido pedido;
    NodoProcesado* siguiente;
};

void agregarProcesado(NodoProcesado*& inicio, Pedido pedido);
NodoProcesado* buscarProcesado(NodoProcesado* inicio, int numero);
void mostrarProcesados(NodoProcesado* inicio);
bool eliminarProcesado(NodoProcesado*& inicio, int numero);
void liberarProcesados(NodoProcesado*& inicio);
