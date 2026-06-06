# Robot seguidor de línea — Blue Pill STM32F103C8T6

Sensor **QTR-8A** (analógico) + driver **TB6612FNG** + 2 motores TT, control **PID**.

## Estructura

```
line_follower_qtr8a/
├── platformio.ini      # entorno bluepill_f103c8 + lib QTRSensors
├── include/
│   ├── pins.h          # mapa de pines (editar acá si recableas)
│   └── tb6612.h        # driver del puente H
└── src/
    └── main.cpp        # calibración + PID
```

## Pines recomendados

### Sensor QTR-8A (8 canales analógicos, puerto A en orden)

| Sensor QTR | Pin Blue Pill | Función ADC |
|-----------:|:-------------:|:------------|
| OUT 1      | PA0           | ADC1_IN0    |
| OUT 2      | PA1           | ADC1_IN1    |
| OUT 3      | PA2           | ADC1_IN2    |
| OUT 4      | PA3           | ADC1_IN3    |
| OUT 5      | PA4           | ADC1_IN4    |
| OUT 6      | PA5           | ADC1_IN5    |
| OUT 7      | PA6           | ADC1_IN6    |
| OUT 8      | PA7           | ADC1_IN7    |
| LEDON      | PB1           | GPIO (opcional, controla emisores IR) |
| VCC        | **3V3**       | ⚠ NO uses 5V |
| GND        | GND           | |

> ⚠ **Alimentar el QTR-8A con 3.3V.** Las entradas analógicas del STM32 no son
> tolerantes a 5V y el ADC mide respecto a 3.3V; con 5V saturás las lecturas y
> podés dañar los pines.

### Driver TB6612FNG (direcciones juntas y en orden)

| TB6612 | Pin Blue Pill | Notas |
|-------:|:-------------:|:------|
| STBY   | PA8           | HIGH = habilitado |
| AIN1   | PB12          | dirección motor A |
| AIN2   | PB13          | dirección motor A |
| BIN1   | PB14          | dirección motor B |
| BIN2   | PB15          | dirección motor B |
| PWMA   | PB8           | PWM (TIM4_CH3) |
| PWMB   | PB9           | PWM (TIM4_CH4) |
| VM     | batería motor | 4.5–13.5V (2–3 celdas / pack TT) |
| VCC    | 3V3 o 5V      | lógica |
| GND    | GND           | **común con la Blue Pill y la batería** |
| AO1/AO2| motor A (izq) | |
| BO1/BO2| motor B (der) | |

## Cómo compilar y cargar

```bash
cd line_follower_qtr8a
pio run                 # compila
pio run -t upload       # carga (por defecto vía ST-Link)
pio device monitor      # monitor serie a 115200
```

Si cargás por **USB-serial** (FT232/CP2102 a A9/A10) o **DFU**, cambiá
`upload_protocol` en `platformio.ini` a `serial` o `dfu`.

## Puesta a punto

1. **Calibración:** al encender, el robot gira sobre su eje ~5 s barriendo la
   línea. Colocalo con la línea bajo el centro de la barra de sensores.
2. **Sentido de giro:** si un motor va al revés, poné `invert = true` en la
   instancia correspondiente en `src/main.cpp` (no hace falta recablear).
3. **PID:** empezá ajustando `Kp`. Si oscila mucho subí `Kd`. Dejá `Ki = 0`
   salvo que tenga error constante en rectas. Subí `baseSpeed` cuando siga bien.
4. **Línea blanca sobre fondo negro:** cambiá `readLineBlack()` por
   `readLineWhite()` en `loop()`.
```
