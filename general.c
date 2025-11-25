#include <stdlib.h>
#include <stdio.h>
#include "general.h"

void limpiar_buffer(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void pausa() {
    printf("\nPresione ENTER para continuar. ");
    limpiar_buffer();
    getchar();
}
