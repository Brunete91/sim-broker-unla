#include "general.h"
#include "cliente.h"
#include <string.h>
#include <stdio.h>

int cargarClientes(Cliente clientes[],int cantuser){
    int registrados=0;
    char temp_nombre[50];
    char temp_email[50];
    char temp_cuil[12];
    char temp_password[20];
    float temp_saldo_cuenta;

    FILE *f=fopen("clientes.txt","r");
    if(f!=NULL){
        while(registrados<cantuser && fscanf(f,"%49[^;];%49[^;];%11[^;];%19[^;];%f\n",
              temp_nombre,
              temp_email,
              temp_cuil,
              temp_password,
              &temp_saldo_cuenta)==5){

            //validacion de saldo(cliente activo o no)
            if(temp_saldo_cuenta>0 && strlen(temp_nombre)>0){
                strcpy(clientes[registrados].nombre,temp_nombre);
                strcpy(clientes[registrados].email,temp_email);
                strcpy(clientes[registrados].cuil,temp_cuil);
                strcpy(clientes[registrados].password,temp_password);
                clientes[registrados].saldo_cuenta=temp_saldo_cuenta;
                clientes[registrados].num_inversiones=0;
                registrados++;
                }

              }
            fclose(f);
          }

    return registrados;
}

void cargarInversiones(Cliente clientes[],int cantuser){
    char temp_cuil[12];
    Inversion temp_inv;

    FILE *f=fopen("inversiones.txt","r");
    if(f!=NULL){
        while(fscanf(f,"%11[^;];%9[^;];%d;%f;%8[^\n]\n",
              temp_cuil,
              temp_inv.id_ticker,
              &temp_inv.cantidad_acciones,
              &temp_inv.precio_compra,
              temp_inv.fecha)==5){

                for(int j=0;j<cantuser;j++){
                    if(strcmp(clientes[j].cuil,temp_cuil)==0){
                        int pos=clientes[j].num_inversiones;
                        if(pos<500){
                           clientes[j].inversiones[pos]=temp_inv;
                           clientes[j].num_inversiones++;
                        }
                       break;
                    }
                 }
              }
            fclose(f);
         }
}

int actualizarClientes(Cliente clientes[], int numClientes) {
    FILE *f = fopen("clientes.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < numClientes; i++) {
        // Escribe todos los campos separados por punto y coma (o el formato que uses)
            fprintf(f,"%s;%s;%s;%s;%.2f\n",
            clientes[i].nombre,
            clientes[i].email,
            clientes[i].cuil,
            clientes[i].password,
            clientes[i].saldo_cuenta
            );
        }
        fclose(f);
    }
    return numClientes;
}

int actualizarInversiones(Cliente clientes[], int numClientes){
    FILE *f = fopen("inversiones.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < numClientes; i++) {
            for (int j = 0; j < clientes[i].num_inversiones; j++) {
                Inversion inv = clientes[i].inversiones[j];
                fprintf(f, "%s;%s;%d;%.2f;%s\n",
                clientes[i].cuil,
                inv.id_ticker,
                inv.cantidad_acciones,
                inv.precio_compra,
                inv.fecha
                );
            }
        }
        fclose(f);
    }
    return 1;
}

void cargarSaldo(Cliente clientes[],int numClientes, int nroCliente){
    float monto;

    printf("\nSu saldo previo a la carga es: %.2f\n", clientes[nroCliente].saldo_cuenta);

    printf("\n--- CARGA DE SALDO ---\n\n");

    monto = 0.0;

    printf("Ingrese el monto a depositar: ");
    scanf("%f",&monto);

    if(monto > 0){
        clientes[nroCliente].saldo_cuenta+=monto;
        actualizarClientes(clientes,numClientes);

        printf("\nOperacion exitosa. \n");
        printf("\nSaldo actualizado: %.2f\n\n",clientes[nroCliente].saldo_cuenta);
    }else{
        printf("\nError: Monto invalido\n");
        printf("\n-----------------------------------\n\n");
        printf("Su saldo continua siendo: %.2f\n\n", clientes[nroCliente].saldo_cuenta);
    }
}

void extraerSaldo(Cliente clientes[], int numClientes, int nroCliente){
    float monto;

    printf("\nSu saldo previo a la extraccion es: %.2f\n", clientes[nroCliente].saldo_cuenta);

    printf("\n--- EXTRACCION DE SALDO ---\n\n");

    monto = 0.0;

    printf("Ingrese el monto a extraer: ");
    scanf("%f",&monto);

    if(monto<=clientes[nroCliente].saldo_cuenta && monto>0){
        clientes[nroCliente].saldo_cuenta-=monto;
        actualizarClientes(clientes,numClientes);

        printf("\nOperacion exitosa.\n");
        printf("\nSaldo actualizado: %.2f\n\n",clientes[nroCliente].saldo_cuenta);
    }else{
        printf("\nError: Monto invalido. \n");
        printf("\n-----------------------------------\n\n");
        printf("Su saldo continua siendo: %.2f\n\n",clientes[nroCliente].saldo_cuenta);
    }
}

int altaClienteManual(int numClientes, Cliente clientes[]){
    char temp_nombre[50];
    char temp_email[50];
    char temp_cuil[15];
    char temp_password[20];
    float temp_saldo_cuenta;
    int registro = numClientes;
    int nroCliente;

    printf("\n--- ALTA DE CLIENTE ---\n");

    printf("\nNombre y apellido del cliente: ");
    scanf(" %49[^\n]", temp_nombre);

    printf("\nEmail del cliente: ");
    scanf(" %49s", temp_email);

    printf("\nCuil del cliente (solo numeros, sin espacios ni barras): ");
    scanf(" %14s", temp_cuil);

    printf("\nContrasena del cliente: ");
    scanf(" %19s", temp_password);

    printf("\nIngrese el saldo cargado en su cuenta: ");
    scanf("%f", &temp_saldo_cuenta);

    nroCliente = buscarClientePorCuil(clientes, registro, temp_cuil);

    if(nroCliente==-1){
        if(esValido(temp_email)){
            if(strlen(temp_cuil)>9 && strlen(temp_cuil)<12){
                if(temp_saldo_cuenta>0){
                    strcpy(clientes[registro].nombre, temp_nombre);
                    strcpy(clientes[registro].email, temp_email);
                    strcpy(clientes[registro].cuil, temp_cuil);
                    strcpy(clientes[registro].password, temp_password);
                    clientes[registro].saldo_cuenta = temp_saldo_cuenta;
                    clientes[registro].num_inversiones = 0;
                    registro++;
                    printf("\nCliente con CUIL %s dado de ALTA con exito.\n\n", temp_cuil);
                }else{
                    printf("\nError, el saldo ha cargar debe ser mayor a cero. \n");
                }
            }else{
                printf("\nError, la cantidad de digitos del CUIL no es la correcta. \n");
            }
        }else{
            printf("\nError: El formato del email es invalido. Debe contener '@' y '.' (ej: usuario@dominio.com).\n");
        }
    }else{
        printf("\nError: ya existe un cliente con el mismo CUIL. \n");
    }

    return registro;
}

int bajaCliente(Cliente clientes[], int numClientes){
    char temp_cuil[12];
    int registro = numClientes;
    int nroCliente;

    printf("\n--- BAJA DE CLIENTE ---\n");

    printf("\nIndique el CUIL del cliente a dar de baja: ");
    scanf(" %11s", temp_cuil);

    nroCliente = buscarClientePorCuil(clientes, registro, temp_cuil);

    if(nroCliente==-1){
        printf("\nError: No se encontro ningun cliente con ese numero de CUIL. \n");
        printf("----------------------------------------------------------------\n");
    }else{
        for(int i=nroCliente; i<numClientes-1; i++){
            clientes[i] = clientes[i+1];
        }
        registro--;
        printf("\nCliente con CUIL %s dado de BAJA con exito.\n\n", temp_cuil);
    }

    return registro;
}

void modificacionCliente(int numClientes, Cliente clientes[]){
    char temp_cuil[12];
    char temp_email[50];
    char temp_nombre[50];
    char temp_password[20];
    int nroCliente;

    printf("\n--- MODIFICACION DE CLIENTE ---\n");
    printf("\nIndique el CUIL del cliente que desea modificar: ");
    scanf(" %11s", temp_cuil);

    nroCliente = buscarClientePorCuil(clientes, numClientes, temp_cuil);

    if(nroCliente!=-1){
        printf("\nIngrese el nombre y apellido: ");
        scanf(" %49[^\n]", temp_nombre);

        printf("\nIngrese el email: ");
        scanf(" %49s", temp_email);

        printf("\nIngrese el password: ");
        scanf(" %19s", temp_password);

        if(esValido(temp_email)){
            strcpy(clientes[nroCliente].nombre, temp_nombre);
            strcpy(clientes[nroCliente].email, temp_email);
            strcpy(clientes[nroCliente].password, temp_password);
            printf("\nCliente modificado con exito.\n\n");
        }else{
            printf("\nError: El formato del email es invalido. Debe contener '@' y '.' (ej: usuario@dominio.com).\n");
        }

    }else{
        printf("\nError: el CUIL ingresado no corresponde al de un cliente. \n");
    }

}

void mostrarOperacionesCliente(Cliente clientes[], int numClientes){
    printf("\n--- REPORTE DE OPERACIONES ---\n");

    char temp_cuil[12];
    int nroCliente;

    printf("\nIngrese el CUIL del cliente: ");
    scanf(" %11s", temp_cuil);

    nroCliente = buscarClientePorCuil(clientes, numClientes, temp_cuil);

    if(nroCliente==-1){
        printf("\nError: el CUIL que ingreso no pertenece a ningun cliente registrado. \n");
    }else{
        if(clientes[nroCliente].num_inversiones>0){
            printf("\nInversiones de %s:\n", clientes[nroCliente].nombre);
            printf("----------------------------------------------------------\n");
            printf("| %-8s | %-10s | %-15s | %-12s |\n", "TICKER", "CANTIDAD", "PRECIO COMPRA", "FECHA");
            printf("----------------------------------------------------------\n");
            for(int i=0; i<clientes[nroCliente].num_inversiones; i++){
                Inversion inv = clientes[nroCliente].inversiones[i];
                char fecha[11];

                strncpy(fecha, inv.fecha + 6, 2);      // DD
                fecha[2] = '/';
                strncpy(fecha + 3, inv.fecha + 4, 2); // MM
                fecha[5] = '/';
                strncpy(fecha + 6, inv.fecha, 4); // YYYY
                fecha[10] = '\0';

                printf("| %-8s | %-10d | %-15.2f | %-12s |\n",
                    inv.id_ticker,
                    inv.cantidad_acciones,
                    inv.precio_compra,
                    fecha);
            }
            printf("----------------------------------------------------------\n");
        }else{
            printf("\nEL CLIENTE NO POSEE OPERACIONES ACTIVAS. \n");
        }
    }
}

int buscarClientePorCuil(Cliente clientes[], int numClientes, char cuilScan[]){
    int clientePos = -1;
    for(int i = 0; i<numClientes; i++){
        if(strcmp(clientes[i].cuil, cuilScan)==0){
            clientePos = i;
            break;
        }
    }

  return clientePos;
}

int clienteSesionValida(Cliente clientes[], int numClientes){
    char temp_cuil[12];
    char temp_pass[20];
    int nroCliente;

    printf("\nIngrese su CUIL(solo los numeros): ");
    scanf(" %11s", temp_cuil);

    printf("\nIngrese su password: ");
    scanf(" %19s", temp_pass);

    nroCliente = buscarClientePorCuil(clientes, numClientes, temp_cuil);

    if(nroCliente!=-1 && strcmp(clientes[nroCliente].password,temp_pass)==0){
        printf("\nYa puedes acceder al menu clientes. Muchas Gracias. \n");
    }else{
        nroCliente = -1;
    }

    return nroCliente;
}

bool esValido(char email[]){
    bool emailCorrecto = false;

    for(int i=0; i<strlen(email); i++){
        if(email[i]=='@'){
            int pos = i;
            for(int j=pos; j<strlen(email); j++){
                if(email[j]=='.'){
                    emailCorrecto = true;
                    break;
                }
            }
        }
    }
    return emailCorrecto;
}
