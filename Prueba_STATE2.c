#include "Indicadores.h"

void main() {

    ADCON1 = 0x0F;
    CMCON = 0x07;

    Indicadores_Iniciar();

    while(1) {

        Indicadores_Actualizar();

        Delay_ms(20);
    }
}