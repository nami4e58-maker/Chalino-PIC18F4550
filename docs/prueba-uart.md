# Prueba UART con el LED azul

La primera prueba comprueba si el PIC interpreta un carácter y devuelve una respuesta. Se puede hacer en Proteus con la terminal virtual del esquemático, antes de integrar Bluetooth.

## Preparación en Proteus

1. Abre [`prueba_uart.c`](../firmware/prueba_uart.c) en CCS C Compiler. Compila para `PIC18F4550` con el compilador PCH y localiza el archivo `prueba_uart.hex` generado. [Manual de CCS C](https://www.ccsinfo.com/downloads/ccs_c_manual.pdf)
2. En las propiedades del PIC en Proteus selecciona el `.hex` como **Program File** y ajusta **Clock Frequency** a `8 MHz`, la frecuencia interna configurada en el programa.
3. Confirma que `RC6/TX` vaya a `RXD` y `RC7/RX` a `TXD` de la terminal. Deja `RTS` y `CTS` libres. Configura la terminal a `9600` baudios, `8` bits de datos, sin paridad y `1` bit de parada.
4. Verifica que el LED azul esté en `RD1` con su resistencia en serie. Para esta etapa deja fuera la alimentación de los motores y servos.
5. Inicia la simulación y escribe los caracteres de la tabla uno a uno en la terminal.

## Resultados esperados

| Acción | LED azul | Respuesta del PIC |
| --- | --- | --- |
| Iniciar o reiniciar el PIC | Apagado | `CHALINO UART LISTA` |
| Enviar `1` | Encendido | `LED ON` |
| Enviar `0` | Apagado | `LED OFF` |
| Enviar `x` | Conserva su estado | `COMANDO INVALIDO` |
| Enviar Enter después de un comando | Conserva su estado | Sin respuesta adicional a `CR` o `LF` |

Después de inicializar el programa, `ENA` (`RC0`) y `ENB` (`RD0`) deben estar en nivel bajo. Si la terminal muestra caracteres incorrectos, compara primero la frecuencia del PIC y los baudios de la terminal. Si queda en blanco, revisa el cruce de `TX` y `RX` y que Proteus haya cargado el `.hex`.

## Evidencia de la etapa

- [x] Compilación del programa en CCS C con cero errores y cero advertencias.
- [ ] Ejecutar la prueba en Proteus y guardar una captura que muestre las respuestas a `1` y `0`.
- [ ] Repetir la prueba con el teléfono y el HC-05 una vez revisados el cableado y los niveles eléctricos.
