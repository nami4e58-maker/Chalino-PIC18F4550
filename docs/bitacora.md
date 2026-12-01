# Bitácora de pruebas del minisumo

Hicimos ocho pruebas controladas con copias del [programa UART](../firmware/prueba_uart.c). En cada ciclo introdujimos una condición incorrecta, revisamos qué mostró CCS y compilamos de nuevo después de corregirla. Los ajustes de pines y comandos se comprobaron con el listado que genera el compilador y con el [mapa de conexiones](../hardware/conexiones.md).

La [simulación en Proteus](prueba-uart.md) y la conexión física siguen pendientes.

## 1. CCS no encuentra la cabecera del PIC

Compilamos desde una carpeta donde CCS no encontraba `18F4550.h`. El compilador mostró `Error 18` y `File can not be opened`. No se generó el archivo `.hex`.

Hicimos accesible la cabecera desde la carpeta `Devices` de CCS. Con la cabecera disponible, la misma fuente compiló con **0 errores y 0 advertencias** y generó el `.hex`.

## 2. El PIC no tiene UART2

Elegimos `UART2` por equivocación en `#use rs232`. CCS mostró `Error 100` con el mensaje `No Second UART`. Los demás errores venían de que el puerto `TERMINAL` no pudo declararse.

Volvimos a `UART1`, que usa `RC6/TX` y `RC7/RX`. La compilación generó el `.hex` con **0 errores y 0 advertencias**.

## 3. La velocidad del PIC no coincide con la terminal

Pusimos `19200` baudios en una copia del programa. CCS compiló, pero su listado confirmó ese valor y la terminal de nuestra guía está a `9600`. Con esas dos configuraciones los extremos no podrían interpretar los datos correctamente.

Dejamos el programa a `9600` baudios. El nuevo listado de CCS muestra `baud=9600` y el `.hex` se generó sin errores.

## 4. El LED quedó asignado a RD0

Al asignar `PIN_D0` al LED azul, CCS compiló. En el listado vimos que la orden de encendido ponía en alto el bit 0 del puerto D. En el esquemático, esa salida va a `ENB` del L298.

Restauramos `PIN_D1` para el LED. El listado de la nueva compilación muestra que la orden sube el bit 1 del puerto D, que corresponde al LED azul.

## 5. Un canal del puente quedó habilitado al iniciar

Inicializamos `ENA` con `output_high`. CCS compiló y el listado mostró que el programa ponía en alto `RC0` desde el arranque. Eso habilitaría un canal del L298 durante la prueba del LED.

Cambiamos la inicialización a `output_low(ENA_L298)`. El nuevo listado muestra que `RC0` se inicializa en bajo. Esta revisión se hizo sin conectar motores.

## 6. El programa decía LED ON, pero mandaba apagarlo

Dejamos `output_low` en la rama del carácter `1`. En el listado, esa rama bajaba `RD1` aunque conservaba la respuesta `LED ON`.

Usamos `output_high` para `1`. En el listado corregido, esa rama sube `RD1` y luego envía `LED ON`.

## 7. Confundimos la letra O con el número 0

Escribimos la letra `O` como comando de apagado. La comparación que generó CCS aceptaba `0x4F`, el código de esa letra. La guía pide enviar el número `0`.

Volvimos a `case '0'`. En la nueva compilación verificamos que la comparación acepta `0x30`, el código del número `0`.

## 8. Enter se interpretaba como un comando

Quitamos los casos de `CR` y `LF` en una copia. El listado confirmó que esos caracteres ya no tenían un caso propio. Si la terminal los agrega al presionar Enter, el programa los mandaría al caso `COMANDO INVALIDO`.

Recuperamos ambos casos con un `break` sin respuesta. Verificamos que aparecen las comparaciones de `0x0D` y `0x0A` en el listado corregido.
