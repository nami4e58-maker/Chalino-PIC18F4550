# Chalino · Minisumo con PIC18F4550

Estamos desarrollando un robot minisumo que podamos controlar desde un celular por Bluetooth. Nuestro diseño usa un PIC18F4550 para recibir los comandos y un puente H L298 para manejar los dos motores.

Conexiones y prueba serial

En esta primera etapa definimos los pines del PIC a partir del esquemático y preparamos una prueba con el LED azul. La idea es comprobar que el PIC recibe un comando antes de usarlo para mover el robot.

- [Esquemático y mapa de conexiones](hardware/conexiones.md) del PIC, el L298, los servos y la terminal virtual. Aquí está también la conexión propuesta para el módulo HC-05.
- [Programa de prueba UART](firmware/prueba_uart.c). Con `1` enciende el LED azul y con `0` lo apaga. El PIC responde por el puerto serial y mantiene deshabilitados los motores durante la prueba.
- [Pasos para la prueba en Proteus](docs/prueba-uart.md) y tabla de respuestas esperadas.
- [Bitácora de pruebas y correcciones](docs/bitacora.md) con los ocho ciclos de revisión del programa.

El programa ya compiló en CCS C (PCH) con cero errores y cero advertencias. El siguiente paso es cargarlo en Proteus y comprobar las respuestas de la terminal y del LED.

## Lo que falta

1. Validar la comunicación serial con la terminal de Proteus y guardar evidencia del LED y las respuestas.
2. Conectar el HC-05 al PIC y repetir los comandos desde un teléfono.
3. Probar los motores por separado e incorporar los comandos de movimiento.
4. Evaluar los servos laterales propuestos y definir cómo se integrarán al chasis. [Adaptación vehicular, issue #1](https://github.com/nami4e58-maker/Chalino-PIC18F4550/issues/1)

El proyecto requiere tres librerías. Las implementaremos cuando esté lista la PCB.
