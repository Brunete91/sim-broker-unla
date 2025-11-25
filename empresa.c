#include "general.h"
#include "empresa.h"
#include <string.h>
#include <stdio.h>

int cargarEmpresas(Empresa empresas[],int maximo){
    int i=0;
    // abrimos el archivo
    FILE *f=fopen("empresas.txt","r");
    if(f!=NULL){
        //Leemos línea por línea hasta llegar al final del archivo
        while(i<maximo && fscanf(f,"%[^;];%[^;];%f\n",
            empresas[i].id_ticker,
            empresas[i].nombre,
            &empresas[i].precio_actual)==3){
                i++;
            }
        fclose(f);
    }

    //retornamos las empresas cargadas
    return i;
}

int actualizarEmpresas(Empresa empresas[], int numEmpresas){
    FILE *f = fopen("empresas.txt", "w"); // "w" sobrescribe todo el archivo
    if (f != NULL) {
        for (int i = 0; i < numEmpresas; i++) {
             fprintf(f, "%s;%s;%.2f\n",
             empresas[i].id_ticker,
             empresas[i].nombre,
             empresas[i].precio_actual);
          }
       fclose(f);
    }
    return 1;
}

int altaEmpresaManual(Empresa empresas[], int numEmpresas){
    char temp_nombre[50];
    char temp_id_ticker[10];
    float temp_precio_actual;
    int registro = numEmpresas;
    int nroEmpresa;

    printf("\n--- ALTA DE EMPRESA ---\n");

    printf("Nombre de la empresa: ");
    scanf(" %49[^\n]", temp_nombre);

    printf("Id ticker de la empresa: ");
    scanf(" %9s", temp_id_ticker);

    printf("Precio unitario actual de su accion: ");
    scanf("%f", &temp_precio_actual);

    nroEmpresa = buscarEmpresaPorIdTicker(empresas, registro, temp_id_ticker);

    if(nroEmpresa!=-1){
        printf("\nError: ya existe una empresa registrada con el ID TICKER ingresado. \n");
        printf("----------------------------------------------------------------------\n");
    }else{
        if(temp_precio_actual>0){
            strcpy(empresas[registro].nombre, temp_nombre);
            strcpy(empresas[registro].id_ticker, temp_id_ticker);
            empresas[registro].precio_actual = temp_precio_actual;
            registro++;
            printf("\nEmpresa con ID Ticker %s dada de ALTA con exito.\n\n", temp_id_ticker);
        }else{
            printf("\nError, precio no valido. \n");
        }
    }

    return registro;
}

int bajaEmpresa(Empresa empresas[], int numEmpresas){
    char temp_id_ticker[10];
    int registro = numEmpresas;
    int nroEmpresa;

    printf("\n--- BAJA DE EMPRESA ---\n");

    printf("\nIngrese el ID TICKER de la empresa que desea dar de baja: \n");
    scanf(" %s", temp_id_ticker);

    nroEmpresa = buscarEmpresaPorIdTicker(empresas,registro,temp_id_ticker);

    if(nroEmpresa==-1){
        printf("\nError no existe una empresa registrada con el ID TICKER ingresado. \n");
        printf("---------------------------------------------------------------------\n");
    }else{
        for(int i=nroEmpresa; i<numEmpresas-1; i++){
            empresas[i] = empresas[i+1];
        }
        registro--;
        printf("\nEmpresa con ID Ticker %s dada de BAJA con exito.\n\n", temp_id_ticker);
    }

    return registro;
}

void modificacionEmpresa(Empresa empresas[], int numEmpresas){
    char id_ticker[10];
    float temp_precio_actual;
    char temp_nombre[50];
    int nroEmpresa;

    printf("\n--- MODIFICACION DE EMPRESA ---\n");
    printf("\nIndique el ID TICKER de la empresa que desea modificar: \n");
    scanf(" %9s", id_ticker);

    nroEmpresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, id_ticker);

    if(nroEmpresa!=-1){
        printf("\nIngrese el nombre: \n");
        scanf(" %49[^\n]", temp_nombre);

        printf("\nIngrese el precio unitario actual de su accion: \n");
        scanf("%f", &temp_precio_actual);

        if(temp_precio_actual>0){
            strcpy(empresas[nroEmpresa].nombre, temp_nombre);
            empresas[nroEmpresa].precio_actual=temp_precio_actual;
            printf("\nEmpresa modificada con exito.\n\n");
        }
    }else{
        printf("\nError: no existe empresa registrada con el ID TICKER ingresado. \n\n");
    }
}

int buscarEmpresaPorIdTicker(Empresa empresas[], int numEmpresas, char idTicker[]){
    int empresaPos = -1;
    for(int i=0; i<numEmpresas; i++){
        if(strcmp(empresas[i].id_ticker, idTicker)==0){
            empresaPos = i;
            break;
        }
    }

    return empresaPos;
}
