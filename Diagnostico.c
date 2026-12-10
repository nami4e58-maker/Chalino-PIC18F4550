// Libreria de diagnostico serial
// PIC18F4550 - 16 MHz
// mikroC PRO for PIC
// Version demostrativa para Proteus

#include "Diagnostico.h"

void Diagnostico_Iniciar() {
    UART1_Init(9600);
    Delay_ms(200);
}

void Diagnostico_SaltoLinea() {
    UART1_Write(13);
    UART1_Write(10);
}

void Diagnostico_Mensaje(char *mensaje) {
    UART1_Write_Text(mensaje);
    Diagnostico_SaltoLinea();
}

void Diagnostico_Bienvenida() {
    Diagnostico_Mensaje("SISTEMA INICIADO");
    Diagnostico_Mensaje("PIC18F4550 - 16 MHz");
    Diagnostico_Mensaje("Esperando datos...");
}

void Diagnostico_PruebaUART() {
    Diagnostico_Mensaje("PRUEBA UART");
}