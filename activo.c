#include "empresa.h"
#include "cliente.h"
#include "activo.h"
#include "general.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

void menuBroker(Cliente clientes[], int numClientes, Empresa empresas[], int numEmpresas){
     int opcionB;

     do{
        system("cls");
        printf("||          MENU BROKER          ||\n");
        printf("--------------------------------------\n");
        printf("   --- GESTION DE CLIENTES ---\n");
        printf("1. Alta de cliente \n");
        printf("2. Baja de cliente \n");
        printf("3. Modificacion de cliente \n");
        printf("   --- GESTION DE EMPRESAS ---\n");
        printf("4. Alta de empresa \n");
        printf("5. Baja de empresa \n");
        printf("6. Modificacion de empresa \n");
        printf("   -------- REPORTES ---------\n");
        printf("7. Filtrar operaciones por cliente \n");
        printf("8. Filtrar operaciones por ID ticker \n");
        printf("0. Volver al menu principal \n");
        printf("Seleccione una opcion: ");
        scanf("%d",&opcionB);

        switch(opcionB){
            case 0:
                break;
            case 1:
                numClientes=altaClienteManual(numClientes, clientes);
                actualizarClientes(clientes,numClientes);
                pausa();
                break;
            case 2:
                numClientes=bajaCliente(clientes, numClientes);
                actualizarClientes(clientes,numClientes);
                pausa();
                break;
            case 3:
                modificacionCliente(numClientes, clientes);
                actualizarClientes(clientes, numClientes);
                pausa();
                break;
            case 4:
                numEmpresas = altaEmpresaManual(empresas, numEmpresas);
                actualizarEmpresas(empresas, numEmpresas);
                pausa();
                break;
            case 5:
                numEmpresas = bajaEmpresa(empresas, numEmpresas);
                actualizarEmpresas(empresas, numEmpresas);
                pausa();
                break;
            case 6:
                modificacionEmpresa(empresas, numEmpresas);
                actualizarEmpresas(empresas, numEmpresas);
                pausa();
                break;
            case 7:
                mostrarOperacionesCliente(clientes, numClientes);
                pausa();
                break;
            case 8:
                mostrarOperacionesId(empresas, numEmpresas, clientes, numClientes);
                pausa();
                break;
            default:
                printf("\n Opcion invalida. \n");
                pausa();
                break;
        }

     }while(opcionB!=0);
}

void menuCliente(Cliente clientes[], int numClientes, Empresa empresas[], int numEmpresas, int nroCliente){
    int opcionC;

    do{
        system("cls");
        printf("||          MENU CLIENTE          ||\n");
        printf("----------------------------------------\n");
        printf("1. Compra de acciones \n");
        printf("2. Venta de acciones \n");
        printf("3. Ver rendimiento diario e historico \n");
        printf("4. Cargar saldo \n");
        printf("5. Extraer saldo \n");
        printf("6. Ver portafolio con rendimiento por activo \n");
        printf("0. Volver al menu principal \n");
        printf("Seleccione una opcion: ");
        scanf("%d",&opcionC);

        switch(opcionC){
            case 0:
                break;
            case 1:
                comprarAcciones(empresas, numEmpresas, clientes, numClientes, nroCliente);
                pausa();
                break;
            case 2:
                ventaDeAcciones(empresas, numEmpresas, clientes, numClientes, nroCliente);
                pausa();
                break;
            case 3:
                rendimientos(empresas, numEmpresas, clientes, numClientes, nroCliente);
                pausa();
                break;
            case 4:
                cargarSaldo(clientes, numClientes, nroCliente);
                pausa();
                break;
            case 5:
                extraerSaldo(clientes, numClientes, nroCliente);
                pausa();
                break;
            case 6:
                verPortafolio(empresas, numEmpresas, clientes, numClientes, nroCliente);
                pausa();
                break;
            default:
                printf("\n Opcion invalida. \n");
                pausa();
                break;
        }

    }while(opcionC!=0);
}

void menuPrincipal(Cliente clientes[], Empresa empresas[], int numEmpresas, int numClientes){
    int opcionA;
    do{
        system("cls");
        printf("        Menu Principal \n");
        printf("-------------------------------\n");
        printf("\n1. Operar como Broker \n");
        printf("2. Operar como Cliente. \n");
        printf("0. Salir. \n");

        printf("Seleccione una opcion: ");
        scanf("%d",&opcionA);

        switch(opcionA){
            case 0:
                break;
            case 1:
                menuBroker(clientes, numClientes, empresas, numEmpresas);
                numClientes = cargarClientes(clientes, 50);
                numEmpresas = cargarEmpresas(empresas, 100);
                break;
            case 2:
                int nroCliente;
                nroCliente = clienteSesionValida(clientes, numClientes);
                if(nroCliente!=-1){
                    pausa();
                    menuCliente(clientes, numClientes, empresas, numEmpresas, nroCliente);
                    numClientes = cargarClientes(clientes, 50);
                    cargarInversiones(clientes, numClientes);
                }else{
                    printf("\nUsuario y/o password incorrectos. \n");
                    pausa();
                }
                break;
            default:
                printf("\n Opcion invalida. \n");
                pausa();
                break;
        }

    }while(opcionA!=0);
}

void comprarAcciones(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente){
    char id_ticker[10];
    char fecha[9];
    int posicion_empresa;
    int cant_acciones;
    float total;
    int cant_inversiones;
    int total_acciones=0;

    printf("\nSALDO DISPONIBLE: %.2f \n", clientes[nroCliente].saldo_cuenta);

    printf("\n--- LISTADO DE EMPRESAS DISPONIBLES ---\n");
    printf("\n-----------------------------------------------------------\n");
    printf("| %-30s | %-9s | %-10s |\n",
            "NOMBRE", "ID TICKER", "PRECIO U.");
    printf("-----------------------------------------------------------\n");
    for(int i=0; i<numEmpresas; i++){
        printf("| %-30s | %-9s | %-10.2f |\n",
            empresas[i].nombre,
            empresas[i].id_ticker,
            empresas[i].precio_actual);
    }
    printf("-----------------------------------------------------------\n");

    printf("\n--- COMPRA DE ACCIONES ---\n\n");
    //búsqueda de empresa

    printf("Ingrese el identificador (ticker) de la empresa:");
    scanf("%9s",id_ticker);

    posicion_empresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, id_ticker);

    if(posicion_empresa==-1){
        printf("Empresa no encontrada\n");
        printf("-------------------------------------------------------\n");
    }else{
        printf("-------------------------------------------------------\n");
        printf("\nEmpresa seleccionada: %s\n",empresas[posicion_empresa].nombre);

        printf("\nIngrese la cantidad de acciones que desea comprar: ");
        scanf("%d",&cant_acciones);

        total=(float)cant_acciones*empresas[posicion_empresa].precio_actual;

        if(total <= 0 || cant_acciones <= 0 || clientes[nroCliente].saldo_cuenta < total){
            printf("\nError: Cantidad invalida. \n");
            printf("-------------------------------------------------------\n");
        }else{
            printf("\nCosto total de la compra: %.2f\n",total);
            cant_inversiones=clientes[nroCliente].num_inversiones;

            //validación de saldo y límite de inversiones
            if(cant_inversiones<500){
                bool sonNumeros = true;
                do{
                    printf("\nIngrese fecha de la operacion (YYYYMMDD): ");
                    scanf("%8s",fecha);

                    if(strlen(fecha)==8){
                        for(int i=0;i<8;i++){
                            if(!isdigit(fecha[i])){
                                sonNumeros = false;
                                printf("\nError, el formato de fecha debe ser (YYYYMMDD).\n");
                            }
                        }
                    }else{
                        printf("\nError, el formato de fecha debe ser (YYYYMMDD).\n");
                    }
                }while(strlen(fecha)!=8 && sonNumeros);


                //registro de la nueva inversion
                strcpy(clientes[nroCliente].inversiones[cant_inversiones].id_ticker,id_ticker);
                clientes[nroCliente].inversiones[cant_inversiones].cantidad_acciones=cant_acciones;
                clientes[nroCliente].inversiones[cant_inversiones].precio_compra=empresas[posicion_empresa].precio_actual;
                strcpy(clientes[nroCliente].inversiones[cant_inversiones].fecha,fecha);

                //Actualización de los datos del cliente
                clientes[nroCliente].num_inversiones++;
                clientes[nroCliente].saldo_cuenta-=total;
                actualizarInversiones(clientes,numClientes);
                actualizarClientes(clientes, numClientes);

                for (int j = 0; j < clientes[nroCliente].num_inversiones; j++){
                    total_acciones += clientes[nroCliente].inversiones[j].cantidad_acciones;
                }

                printf("\nOperacion exitosa\n");
                printf("\nNuevo saldo en cuenta: %.2f\n\n",clientes[nroCliente].saldo_cuenta);
            }else{
                printf("\nTransaccion cancelada: límite de inversiones alcanzado. \n\n");
            }
        }
    }
}


void  ventaDeAcciones(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente){
    char id_ticker[10];
    int posicion_empresa;
    int acciones_disponibles=0;
    int acciones_vendidas=0;
    float ingreso;
    int total_acciones;

    if(clientes[nroCliente].num_inversiones<=0){
        printf("\nUsted no posee acciones para vender. \n");
    }else{
        printf("\nSALDO ACTUAL: %.2f \n", clientes[nroCliente].saldo_cuenta);

        printf("\n--- LISTADO DE INVERSIONES DEL CLIENTE ---\n");
        printf("\n---------------------------------------------\n");
        printf("| Ticker | Cantidad | P. Compra | P. Actual |\n");
        printf("---------------------------------------------\n");
        for(int k=0; k<clientes[nroCliente].num_inversiones;k++){
            if(clientes[nroCliente].inversiones[k].cantidad_acciones>0){
                strcpy(id_ticker, clientes[nroCliente].inversiones[k].id_ticker);
                posicion_empresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, id_ticker);
                printf("| %-6s | %-8d | %-9.2f | %-9.2f |\n",
                       id_ticker,
                       clientes[nroCliente].inversiones[k].cantidad_acciones,
                       clientes[nroCliente].inversiones[k].precio_compra,
                       empresas[posicion_empresa].precio_actual);
            }
        }
        printf("---------------------------------------------\n");

        printf("\n--- VENTA DE ACCIONES ---\n\n");

        printf("Ingrese el identificador (ticker) de la empresa a vender: ");
        scanf("%9s",id_ticker);

        posicion_empresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, id_ticker);

        if(posicion_empresa==-1){
            printf("\nError: Empresa con Ticker %s no encontrada\n",id_ticker);
            printf("------------------------------------------------\n");
        }else{
            //recorrido de las inversiones del cliente
            for(int j=0;j<clientes[nroCliente].num_inversiones;j++){
                if(strcmp(clientes[nroCliente].inversiones[j].id_ticker,id_ticker)==0){
                    acciones_disponibles+=clientes[nroCliente].inversiones[j].cantidad_acciones;
                }
            }
            if(acciones_disponibles==0){
                printf("\nUsted no posee acciones de esta empresa. \n");
            }else{
                printf("\nPrecio actual de venta para %s: %.2f\n",empresas[posicion_empresa].nombre,empresas[posicion_empresa].precio_actual);

                //ingreso de la cantidad a vender y validación
                printf("\nIngrese la cantidad de acciones a vender: ");
                scanf("%d",&acciones_vendidas);

                if(acciones_vendidas<=0 || acciones_vendidas>acciones_disponibles){
                    printf("\nError: Usted ha ingresado una cantidad invalida\n");
                    printf("------------------------------------------------\n");
                }else{
                    ingreso=(float)acciones_vendidas*empresas[posicion_empresa].precio_actual;

                    //registro de venta y actualización de saldo
                    clientes[nroCliente].saldo_cuenta+=ingreso;

                    int i = 0;
                    while(i < clientes[nroCliente].num_inversiones && acciones_vendidas > 0){
                        if(strcmp(clientes[nroCliente].inversiones[i].id_ticker, id_ticker) == 0){
                            if(clientes[nroCliente].inversiones[i].cantidad_acciones > acciones_vendidas){
                                clientes[nroCliente].inversiones[i].cantidad_acciones -= acciones_vendidas;
                                acciones_vendidas = 0;
                                i++;
                            }else{
                                acciones_vendidas -= clientes[nroCliente].inversiones[i].cantidad_acciones;

                                // Desplazamos todos los elementos posteriores una posición hacia adelante
                                for(int k = i; k < clientes[nroCliente].num_inversiones - 1; k++){
                                    clientes[nroCliente].inversiones[k] = clientes[nroCliente].inversiones[k+1];
                                }
                                clientes[nroCliente].num_inversiones--;
                            }
                        }else{
                            // No es el ticker buscado, pasar a la siguiente inversión.
                            i++;
                        }
                    }

                    actualizarInversiones(clientes,numClientes);
                    actualizarClientes(clientes,numClientes);

                    for(int j=0;j<clientes[nroCliente].num_inversiones; j++) {
                        total_acciones += clientes[nroCliente].inversiones[j].cantidad_acciones;
                    }

                    printf("\nOperacion exitosa. \n");
                    printf("\nIngreso total por venta: %.2f\n", ingreso);
                    printf("\nNuevo saldo en cuenta: %.2f\n\n", clientes[nroCliente].saldo_cuenta);
                }
            }
        }
    }
}

void rendimientos(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente){
    Cliente cliente = clientes[nroCliente];
    resumenActivo resumen[50] = {0};
    int numActivos = 0;
    float costo_historico_total = 0.0;
    float valor_actual_total = 0.0;
    int posicion_activo;

    if(cliente.num_inversiones <= 0){
        printf("\nActualmente, usted no posee activos. \n");
    }else{
        for(int i = 0; i < cliente.num_inversiones; i++){
            Inversion inversion = cliente.inversiones[i];

            if(inversion.cantidad_acciones > 0){
                posicion_activo = -1;
                for(int k = 0; k < numActivos; k++){
                    if(strcmp(resumen[k].id_ticker, inversion.id_ticker) == 0){
                        posicion_activo = k;
                        break;
                    }
                }

                if(posicion_activo != -1){
                    float costo_total_anterior = resumen[posicion_activo].cantidad_total * resumen[posicion_activo].costo_promedio;
                    float costo_nueva_compra = inversion.cantidad_acciones * inversion.precio_compra;
                    int nueva_cantidad = resumen[posicion_activo].cantidad_total + inversion.cantidad_acciones;

                    resumen[posicion_activo].cantidad_total = nueva_cantidad;

                    if(nueva_cantidad > 0){
                        resumen[posicion_activo].costo_promedio = (costo_total_anterior + costo_nueva_compra) / nueva_cantidad;
                    }else{
                        resumen[posicion_activo].costo_promedio = 0.0;
                    }

                }else{
                    if(numActivos < 50){
                        strcpy(resumen[numActivos].id_ticker, inversion.id_ticker);
                        resumen[numActivos].cantidad_total = inversion.cantidad_acciones;
                        resumen[numActivos].costo_promedio = inversion.precio_compra;
                        numActivos++;
                    }
                }
            }
        }

        printf("\n--- RENDIMIENTO DIARIO DE %s ---\n", cliente.nombre);

        printf("\n| %-10s | %-12s | %-12s | %-12s | %-16s |\n",
                "TICKER", "CANTIDAD", "P. COMPRA", "P. ACTUAL", "GANANCIA/PERDIDA");
        printf("------------------------------------------------------------------------------\n");

        for(int i = 0; i < numActivos; i++){
            if (resumen[i].cantidad_total == 0) continue;
            int nroEmpresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, resumen[i].id_ticker);
            if(nroEmpresa == -1)continue;

            float precio_actual = empresas[nroEmpresa].precio_actual;
            float costo_total_posicion = resumen[i].cantidad_total * resumen[i].costo_promedio;
            float valor_actual_posicion = resumen[i].cantidad_total * precio_actual;
            float ganancia_por_activo = valor_actual_posicion - costo_total_posicion;

            costo_historico_total += costo_total_posicion;
            valor_actual_total += valor_actual_posicion;

            printf("| %-10s | %-12d | %-12.2f | %-12.2f | %-16.2f |\n",
                resumen[i].id_ticker,
                resumen[i].cantidad_total,
                resumen[i].costo_promedio,
                precio_actual,
                ganancia_por_activo);
        }
        printf("------------------------------------------------------------------------------\n");

        float rendimiento_historico = valor_actual_total - costo_historico_total;

        printf("\n--- RESUMEN TOTAL ---\n");
        printf("\nCosto Total de Adquisicion (Base): %.2f\n", costo_historico_total);
        printf("Valor Actual del Portafolio: %.2f\n", valor_actual_total);
        printf("Ganancia/Perdida (Rendimiento Total): %.2f\n", rendimiento_historico);

        if(costo_historico_total > 0){
            printf("Rendimiento Porcentual: %.2f%%\n", (rendimiento_historico / costo_historico_total) * 100.0);
        }
        printf("----------------------------------------------------------------\n");
    }
}

void verPortafolio(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes, int nroCliente){
    Cliente cliente = clientes[nroCliente];
    int numActivos = 0;
    resumenActivo resumen[50] = {0};
    int posicion_activo;
    float costo_portafolio_total = 0.0;
    float valor_actual_portafolio_total = 0.0;

    if(cliente.num_inversiones <= 0){
        printf("\nActualmente, usted no posee activos. \n");
    }else{
        printf("\n--- PORTAFOLIO CON RENDIMIENTO POR ACTIVO ---\n\n");

        for(int i = 0; i < cliente.num_inversiones; i++){
            Inversion inversion = cliente.inversiones[i];

            if(inversion.cantidad_acciones > 0){
                posicion_activo = -1;

                for(int k = 0; k < numActivos; k++){
                    if(strcmp(resumen[k].id_ticker, inversion.id_ticker) == 0){
                        posicion_activo = k;
                        break;
                    }
                }

                if(posicion_activo != -1){
                    float costo_total_anterior = resumen[posicion_activo].cantidad_total * resumen[posicion_activo].costo_promedio;
                    float costo_nueva_compra = inversion.cantidad_acciones * inversion.precio_compra;
                    int nueva_cantidad = resumen[posicion_activo].cantidad_total + inversion.cantidad_acciones;

                    resumen[posicion_activo].cantidad_total = nueva_cantidad;

                    if(nueva_cantidad > 0){
                        resumen[posicion_activo].costo_promedio = (costo_total_anterior + costo_nueva_compra) / nueva_cantidad;
                    }else{
                        resumen[posicion_activo].costo_promedio = 0.0;
                    }

                }else{
                    if(numActivos < 50){
                        strcpy(resumen[numActivos].id_ticker, inversion.id_ticker);
                        resumen[numActivos].cantidad_total = inversion.cantidad_acciones;
                        resumen[numActivos].costo_promedio = inversion.precio_compra;
                        numActivos++;
                    }
                }
            }
        }

        printf("| %-10s | %-12s | %-12s | %-12s | %-12s | %-12s |\n",
                "TICKER", "CANTIDAD", "P. PROMEDIO", "P. ACTUAL", "VALOR ACT.", "RENDIMIENTO %");
        printf("------------------------------------------------------------------------------------------\n");

        for(int i = 0; i < numActivos; i++){
            int nroEmpresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, resumen[i].id_ticker);
            if (nroEmpresa == -1) continue;

            float precio_actual = empresas[nroEmpresa].precio_actual;
            float costo_total_posicion = resumen[i].cantidad_total * resumen[i].costo_promedio;
            float valor_actual = resumen[i].cantidad_total * precio_actual;
            float rendimiento_total = valor_actual - costo_total_posicion;
            float rendimiento_pct = (costo_total_posicion > 0) ? (rendimiento_total / costo_total_posicion) * 100.0 : 0.0;

            costo_portafolio_total += costo_total_posicion;
            valor_actual_portafolio_total += valor_actual;

            printf("| %-10s | %-12d | %-12.2f | %-12.2f | %-12.2f | %-12.2f%% |\n",
                resumen[i].id_ticker,
                resumen[i].cantidad_total,
                resumen[i].costo_promedio,
                precio_actual,
                valor_actual,
                rendimiento_pct);
        }

        float rendimiento_global = valor_actual_portafolio_total - costo_portafolio_total;
        printf("------------------------------------------------------------------------------------------\n");
        printf("\nCosto Total Portafolio: $%.2f | Valor de Mercado Total: $%.2f | Rendimiento Global: $%.2f\n",
                costo_portafolio_total, valor_actual_portafolio_total, rendimiento_global);
    }
}


void mostrarOperacionesId(Empresa empresas[], int numEmpresas, Cliente clientes[], int numClientes){
    char temp_id_ticker[10];
    int nroEmpresa;
    int totalOperaciones = 0;

    printf("\n--- REPORTE DE OPERACIONES ---\n");

    printf("\nIngrese el ID TICKER de la empresa: ");
    scanf(" %s", temp_id_ticker);

    nroEmpresa = buscarEmpresaPorIdTicker(empresas, numEmpresas, temp_id_ticker);

    if(nroEmpresa==-1){
        printf("\nError: el ID TICKER que ingreso no pertenece a niguna empresa registrada. \n");
    }else{
        for(int i=0; i<numClientes; i++){
            Cliente cli = clientes[i];
            for(int j=0; j<cli.num_inversiones; j++){
                Inversion inv = cli.inversiones[j];
                if(strcmp(inv.id_ticker, temp_id_ticker)==0){
                   totalOperaciones++;
                }
            }
        }

        if(totalOperaciones!=0){
            printf("\n------------------------------------------------------------------------------------------------------\n");
            printf("| %-30s | %-12s | %-10s | %-9s | %-10s | %-12s |\n",
                    "CLIENTE", "CUIL", "CANTIDAD", "P. COMPRA", "FECHA", "VALOR ACTUAL");
            printf("------------------------------------------------------------------------------------------------------\n");
            for(int i=0; i<numClientes; i++){
                Cliente cli = clientes[i];
                for(int j=0; j<cli.num_inversiones; j++){
                    Inversion inv = cli.inversiones[j];
                    char fecha[11];
                    if(strcmp(inv.id_ticker, temp_id_ticker)==0){
                        strncpy(fecha, inv.fecha + 6, 2);      // DD
                        fecha[2] = '/';
                        strncpy(fecha + 3, inv.fecha + 4, 2); // MM
                        fecha[5] = '/';
                        strncpy(fecha + 6, inv.fecha, 4); // YYYY
                        fecha[10] = '\0';

                        printf("| %-30s | %-12s | %-10d | %-9.2f | %-10s | %-12.2f |\n",
                            cli.nombre,
                            cli.cuil,
                            inv.cantidad_acciones,
                            inv.precio_compra,
                            fecha,
                            empresas[nroEmpresa].precio_actual);
                    }
                }
            }

            printf("------------------------------------------------------------------------------------------------------\n");
            printf("\nTotal de Operaciones encontradas para el ID TICKER %s : %d. \n\n", temp_id_ticker, totalOperaciones);

        }else{
            printf("\nNO SE ENCONTRARON OPERACIONES PARA EL ID TICKER SELECCIONADO. \n");
        }
    }

}
