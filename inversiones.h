#ifndef INVERSIONES_H_INCLUDED
#define INVERSIONES_H_INCLUDED

typedef struct Inversion{
    char id_ticker[10];
    int cantidad_acciones;
    float precio_compra;
    char fecha[9];
}Inversion;

#endif // INVERSIONES_H_INCLUDED
