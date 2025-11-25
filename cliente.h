#ifndef CLIENTE_H_INCLUDED
#define CLIENTE_H_INCLUDED
#include "inversiones.h"
#include <stdbool.h>

typedef struct Cliente{
    char nombre[50];
    char email[50];
    char cuil[12];
    char password[20];
    float saldo_cuenta;
    Inversion inversiones[500];
    int num_inversiones;
}Cliente;

int cargarClientes(Cliente clientes[],int cantuser);
void cargarInversiones(Cliente clientes[],int cantuser);
int actualizarClientes(Cliente clientes[], int numClientes);
int actualizarInversiones(Cliente clientes[], int numClientes);
void cargarSaldo(Cliente clientes[],int numClientes, int nroCliente);
void extraerSaldo(Cliente clientes[], int numClientes, int nroCliente);
int altaClienteManual(int numClientes, Cliente clientes[]);
int bajaCliente(Cliente clientes[], int numClientes);
void modificacionCliente(int numClientes, Cliente clientes[]);
void mostrarOperacionesCliente(Cliente clientes[], int numClientes);
int buscarClientePorCuil(Cliente clientes[], int numClientes, char cuilScan[]);
int clienteSesionValida(Cliente clientes[], int numClientes);
bool esValido(char email[]);

#endif // CLIENTE_H_INCLUDED
