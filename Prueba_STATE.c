void main() {
    // Configuración digital
    ADCON1 = 0x0F;
    CMCON = 0x07;
    
    //Entrada de estado Bluetooth
    TRISB4_bit = 1;
    
    //Salida del LED Azul
    LATD1_bit = 0;
    TRISD1_bit = 0;
    
    while(1) {

        if(RB4_bit == 1) {
            LATD1_bit = 1;
        }
        else {
            LATD1_bit = 0;
        }
        
        Delay_ms(20);
    }
}