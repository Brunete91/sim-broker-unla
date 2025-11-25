#ifndef ACTIVO_H_INCLUDED
#define ACTIVO_H_INCLUDED
#include "empresa.h"
#include "cliente.h"

typedef struct resumenActivo{
    char id_ticker[10];
    int cantidad_total;
    float costo_promedio; // Costo ponderado de todas las compras
    float valor_actual_total;
    float rendimiento_diario;
} resumenActivo;

void menuPrincipal(Cliente clientes[], Empresa empresas[], int numEmpresas, int numClientes);
void menuBroker(Cliente clientes[], int numClientes, Empresa empresas[], int numEmpresas);
void menuCliente(Cliente clientes[], int numClientes, Empresa empresas[], int numEmpresas, int nroCliente);
void comprarAcciones(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente);
void ventaDeAcciones(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente);
void rendimientos(Empresa empresas[],int numEmpresas, Cliente clientes[], int numClientes, int nroCliente);
void verPortafolio(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente);
void mostrarOperacionesId(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes);

#endif // ACTIVO_H_INCLUDED
