#include <18F4550.h>

#fuses NOWDT, NOLVP, NOPBADEN, NOVREGEN, MCLR
#use delay(internal=8MHz)
#use rs232(UART1, baud=9600, bits=8, parity=N, stop=1, errors, stream=TERMINAL)

#define LED_AZUL PIN_D1
#define ENA_L298 PIN_C0
#define ENB_L298 PIN_D0

void main(void)
{
   char comando;

   output_low(ENA_L298);
   output_low(ENB_L298);
   output_low(LED_AZUL);

   fprintf(TERMINAL, "CHALINO UART LISTA\r\n");

   while (TRUE) {
      comando = fgetc(TERMINAL);

      switch (comando) {
         case '1':
            output_high(LED_AZUL);
            fprintf(TERMINAL, "LED ON\r\n");
            break;
         case '0':
            output_low(LED_AZUL);
            fprintf(TERMINAL, "LED OFF\r\n");
            break;
         case '\r':
         case '\n':
            break;
         default:
            fprintf(TERMINAL, "COMANDO INVALIDO\r\n");
            break;
      }
   }
}
