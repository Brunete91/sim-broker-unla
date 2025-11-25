#ifndef EMPRESA_H_INCLUDED
#define EMPRESA_H_INCLUDED

typedef struct Empresa{
    char id_ticker[10];
    char nombre[50];
    float precio_actual;
}Empresa;

int cargarEmpresas(Empresa empresas[],int maximo);
int altaEmpresaManual(Empresa empresas[], int numEmpresas);
int actualizarEmpresas(Empresa empresas[], int numEmpresas);
int bajaEmpresa(Empresa empresas[], int numEmpresas);
void modificacionEmpresa(Empresa empresas[], int numEmpresas);
int buscarEmpresaPorIdTicker(Empresa empresas[], int numEmpresas, char idTicker[]);

#endif // EMPRESA_H_INCLUDED
