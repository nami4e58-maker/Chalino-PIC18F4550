#include "Diagnostico.h"
#include "Motores.h"
#include "Servos.h"
#include "Indicadores.h"

char dato;
unsigned int contador = 0;

void main() {

    ADCON1 = 0x0F;
    CMCON = 0x07;

    Indicadores_Iniciar();

    Diagnostico_Iniciar();
    Diagnostico_Bienvenida();

    Motores_Diagnostico();
    Servos_Diagnostico();

    while(1) {

        if(UART1_Data_Ready()) {

            dato = UART1_Read();

            UART1_Write_Text("Recibido: ");
            UART1_Write(dato);
            Diagnostico_SaltoLinea();

            if(dato == '1') {

                Indicadores_Azul_ON();
                Diagnostico_Mensaje("LED AZUL ENCENDIDO");
            }

            if(dato == '0') {

                Indicadores_Azul_OFF();
                Diagnostico_Mensaje("LED AZUL APAGADO");
            }
        }

        Delay_ms(10);

        contador++;

        if(contador >= 100) {

            Diagnostico_PruebaUART();
            contador = 0;
        }
    }
}