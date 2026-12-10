/*
 MINISUMO BLUETOOTH - VERSION 1
 PIC18F4550 - 16 MHz
 mikroC PRO for PIC 7.6.0

 HC-05:
 TXD -> RC7
 RXD <- RC6 (adaptar nivel)

 L298N:
 IN1 RB0, IN2 RB1
 IN3 RB2, IN4 RB3
 ENA RC0, ENB RC3

 MG90S:
 IZQUIERDO RC2
 DERECHO   RC1

 COMANDOS:
 F = Adelante
 B = Atras
 L = Izquierda
 R = Derecha
 S = Detener
 C = Centrar servos
 D = Extension de prueba
 U = Retraer servos
*/

// ===== VARIABLES =====

unsigned short servoIzq = 90;
unsigned short servoDer = 90;

unsigned short tiempoSinOrden = 0;
char comando = 'S';

// ===== CONTROL DE MOTORES =====

void Motores_Detener() {
    LATC.B0 = 0;
    LATC.B3 = 0;

    LATB.B0 = 0;
    LATB.B1 = 0;
    LATB.B2 = 0;
    LATB.B3 = 0;
}

void Motores_Avanzar() {
    Motores_Detener();

    LATB.B0 = 1;
    LATB.B2 = 1;

    LATC.B0 = 1;
    LATC.B3 = 1;
}

void Motores_Retroceder() {
    Motores_Detener();

    LATB.B1 = 1;
    LATB.B3 = 1;

    LATC.B0 = 1;
    LATC.B3 = 1;
}

void Motores_Izquierda() {
    Motores_Detener();

    LATB.B1 = 1;
    LATB.B2 = 1;

    LATC.B0 = 1;
    LATC.B3 = 1;
}

void Motores_Derecha() {
    Motores_Detener();

    LATB.B0 = 1;
    LATB.B3 = 1;

    LATC.B0 = 1;
    LATC.B3 = 1;
}

// ===== CONTROL DE SERVOS =====

// Convierte grados a microsegundos.
// Rango aproximado: 1000 a 2000 us.

unsigned int Servo_Pulso(unsigned short grados) {
    return 1000 + ((unsigned long)grados * 1000) / 180;
}

// Pulsos secuenciales para los dos MG90S.

void Servos_Actualizar() {
    unsigned int pulso1;
    unsigned int pulso2;
    unsigned int i;

    pulso1 = Servo_Pulso(servoIzq);
    pulso2 = Servo_Pulso(servoDer);

    LATC.B2 = 1;
    for(i = 0; i < pulso1; i++) {
        Delay_us(1);
    }
    LATC.B2 = 0;

    LATC.B1 = 1;
    for(i = 0; i < pulso2; i++) {
        Delay_us(1);
    }
    LATC.B1 = 0;

    Delay_ms(16);
}

// ===== POSICIONES =====

void Servos_Centrar() {
    servoIzq = 90;
    servoDer = 90;
}

void Servos_Desplegar() {
    servoIzq = 60;
    servoDer = 120;
}

void Servos_Retraer() {
    Servos_Centrar();
}

// ===== BLUETOOTH =====

void Bluetooth_Procesar(char dato) {

    switch(dato) {

        case 'F':
            Motores_Avanzar();
            tiempoSinOrden = 0;
            break;

        case 'B':
            Motores_Retroceder();
            tiempoSinOrden = 0;
            break;

        case 'L':
            Motores_Izquierda();
            tiempoSinOrden = 0;
            break;

        case 'R':
            Motores_Derecha();
            tiempoSinOrden = 0;
            break;

        case 'S':
            Motores_Detener();
            tiempoSinOrden = 0;
            break;

        case 'C':
            Servos_Centrar();
            break;

        case 'D':
            Servos_Desplegar();
            break;

        case 'U':
            Servos_Retraer();
            break;
    }
}

// ===== PROGRAMA PRINCIPAL =====

void main() {

    ADCON1 = 0x0F;
    CMCON = 0x07;

    TRISB = 0x00;
    TRISC = 0x80;

    LATB = 0;
    LATC = 0;

    Motores_Detener();
    Servos_Centrar();

    UART1_Init(9600);
    Delay_ms(200);

    UART1_Write_Text("MINISUMO LISTO");
    UART1_Write(13);
    UART1_Write(10);

    while(1) {

        // Mantener posicion de servos
        Servos_Actualizar();

        // Revisar Bluetooth
        if(UART1_Data_Ready()) {
            comando = UART1_Read();
            Bluetooth_Procesar(comando);
        }

        // Paro por ausencia de comandos
        if(tiempoSinOrden < 15) {
            tiempoSinOrden++;
        }
        else {
            Motores_Detener();
        }
    }
}