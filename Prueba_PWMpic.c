void main() {

    ADCON1 = 0x0F;
    CMCON = 0x07;
    
    TRISB0_bit = 0;
    
    while(1) {

        LATB0_bit = 1;
        Delay_ms(5);
        
        LATB0_bit = 0;
        Delay_ms(15);
    }
}