#include "activo.h"

int main(){

    Empresa empresas[100];
    Cliente clientes[50];
    int numEmpresas = cargarEmpresas(empresas, 100);
    int numClientes = cargarClientes(clientes, 50);
    cargarInversiones(clientes, numClientes);

    menuPrincipal(clientes, empresas, numEmpresas, numClientes);

    return 0;
}
