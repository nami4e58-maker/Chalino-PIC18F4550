# Esquemático y mapa de conexiones

![Captura del esquemático del minisumo con PIC18F4550](esquematico-referencia.jpg)

Los números de la tabla corresponden al PIC18F4550 de 40 pines (PDIP) y, cuando se indican, al L298 de 15 pines mostrado en la captura.

```mermaid
flowchart TD
    T[Terminal virtual de Proteus] <-->|UART en esta etapa| P[PIC18F4550]
    B[HC-05 propuesto] <-.->|UART en la siguiente etapa| P
    P -->|RD1| LED[LED azul D1]
    P -->|Dirección y habilitación| H[L298]
    H --> M[Dos motores DC]
    P -->|RC1 y RC2| S[Servos laterales]
```

## Señales de la captura

| Señal del PIC | Pin físico | Conexión externa | Función |
| --- | ---: | --- | --- |
| `RB0` | 33 | `IN1`, pin 5 del L298 | Dirección del motor 1 |
| `RB1` | 34 | `IN2`, pin 7 del L298 | Dirección del motor 1 |
| `RB2` | 35 | `IN3`, pin 10 del L298 | Dirección del motor 2 |
| `RB3` | 36 | `IN4`, pin 12 del L298 | Dirección del motor 2 |
| `RC0` | 15 | `ENA`, pin 6 del L298 | Habilita el motor 1 |
| `RD0` | 19 | `ENB`, pin 11 del L298 | Habilita el motor 2 |
| `RC1` | 16 | Señal del servo derecho | Propuesta de adaptación lateral |
| `RC2` | 17 | Señal del servo izquierdo | Propuesta de adaptación lateral |
| `RC6/TX` | 25 | `RXD` de la terminal virtual | Datos que salen del PIC |
| `RC7/RX` | 26 | `TXD` de la terminal virtual | Datos que entran al PIC |
| `RD1` | 20 | `R2` y LED azul `D1` | Indicador para la prueba UART |
| `MCLR` | 1 | `R1` de 10 kΩ hacia +5 V | Reinicio del PIC |
| `OSC1`, `OSC2` | 13, 14 | Cristal `X1` y capacitores `C1` y `C2` | Reloj externo del esquemático |
| `VDD`, `VSS` | 11 y 32, 12 y 31 | +5 V regulados y GND, respectivamente | Alimentación física del PIC |

En el primer borrador del issue, `ENB` aparece conectado al pin 18 del PIC. El pin 18 es `VUSB`. La captura de referencia ya lleva `ENB` a `RD0` (pin 19), que es la asignación usada en el firmware. [Borrador del issue #1](https://github.com/nami4e58-maker/Chalino-PIC18F4550/issues/1#issuecomment-7032673767) · [Hoja de datos del PIC18F4550](https://www.microchip.com/en-us/product/PIC18F4550)

## Alimentación y salidas

- El motor 1 va entre `OUT1` y `OUT2` del L298. El motor 2 va entre `OUT3` y `OUT4`. El sentido real de giro depende de cómo se conecten sus cables.
- La captura indica 12 V en `VS` del L298 y una línea regulada de 5 V para la lógica. El pin 9 del L298 (`VSS` en su hoja de datos) es la entrada de alimentación lógica. Comparte GND entre las etapas. [Hoja de datos del L298](https://www.st.com/resource/en/datasheet/l298.pdf)
- Antes de alimentar motores, confirma su voltaje y corriente de arranque. Si usan el L298 como integrado, revisen los diodos de protección de las salidas y los capacitores de desacoplo que muestra el circuito de aplicación. [Circuito de aplicación del L298, figura 8](https://www.st.com/resource/en/datasheet/l298.pdf#page=8)
- El LED rojo `D2` está conectado a la alimentación mediante `R3`. La prueba controla el LED azul `D1`.
- La frecuencia de `X1` no se lee en la captura. El primer firmware selecciona el oscilador interno de 8 MHz para poder probar la UART con una frecuencia conocida.

## Conexión propuesta para Bluetooth

El issue propone un HC-05. Para integrarlo, cruza `RC6/TX` del PIC hacia `RXD` del módulo y `TXD` del módulo hacia `RC7/RX` del PIC. Une los GND y desconecta la terminal virtual cuando uses el módulo como interlocutor. [Propuesta de HC-05 en el issue #1](https://github.com/nami4e58-maker/Chalino-PIC18F4550/issues/1#issuecomment-7032589640)

Antes de montarlo, revisa la alimentación y los niveles de ambas señales en la placa HC-05 que tengan. La tensión admitida por el pin de alimentación de la placa y el nivel admitido por su pin `RXD` pueden ser distintos. Usa adaptación de nivel cuando las especificaciones de cualquiera de los extremos lo requieran y confirma que el módulo esté en modo de datos a la misma velocidad que el PIC.
