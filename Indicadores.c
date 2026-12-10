#include "Indicadores.h"

void Indicadores_Iniciar() {

    // Entrada STATE del HC-05
    TRISB4_bit = 1;

    // Salida LED azul
    LATD1_bit = 0;
    TRISD1_bit = 0;
}

void Indicadores_Azul_ON() {

    LATD1_bit = 1;
}

void Indicadores_Azul_OFF() {

    LATD1_bit = 0;
}

void Indicadores_Actualizar() {

    if(RB4_bit == 1) {
        Indicadores_Azul_ON();
    }
    else {
        Indicadores_Azul_OFF();
    }
}