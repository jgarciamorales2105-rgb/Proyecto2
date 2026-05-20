# Proyecto 2

Firmware base para un `ATmega328P` con tres modos de operacion:

- `MANUAL`: 4 potenciometros en `ADC0..ADC3` controlan 4 servos.
- `EEPROM`: reproduce automaticamente las poses guardadas.
- `UART`: recibe posiciones y comandos desde la computadora.

## Pines usados

- `Servo 0`: `PD3`
- `Servo 1`: `PD5`
- `Servo 2`: `PD6`
- `Servo 3`: `PB1`
- `LED modo`: `PB5`
- `Boton modo`: `PD2` con pull-up interno
- `Boton accion`: `PD4` con pull-up interno
- `Potenciometros`: `PC0`, `PC1`, `PC2`, `PC3`

## Comportamiento

- En `MANUAL`, el boton de accion guarda la pose actual en EEPROM.
- En `EEPROM`, el boton de accion pausa o reanuda la reproduccion.
- El boton de modo alterna entre `MANUAL -> EEPROM -> UART -> MANUAL`.
- El LED indica el modo con pulsos repetidos:
  - 1 parpadeo: `MANUAL`
  - 2 parpadeos: `EEPROM`
  - 3 parpadeos: `UART`

## Protocolo UART

Baud rate: `9600`, formato `8N1`.

Comandos disponibles:

```text
MODE MANUAL
MODE EEPROM
MODE UART
SET 1500 1500 1500 1500
SAVE
PLAY
STOP
STATUS
```

## Integracion con Adafruit IO

La forma mas simple es usar un script en la computadora que:

1. Lea el dashboard o feed de Adafruit IO.
2. Traduzca la secuencia elegida a un comando `SET`, `PLAY` o `MODE UART`.
3. Lo envie al microcontrolador por el puerto serial.

Ejemplo de mensaje serial para una pose:

```text
SET 1200 1700 1500 1800
```

## Nota

Este firmware esta pensado como base de integracion. Si el montaje final usa motores DC en lugar de servos, o si necesitan otro mapeo de pines, solo hay que ajustar las macros al inicio de [main.c](/C:/Users/Jgarc/OneDrive/Desktop/UVG/5o%20SEMESTRE/Progra%20de%20Micros/GitHub/Proyecto2/Proyecto2/main.c).
