# Conexiones y documentación del proyecto

Robot seguidor de línea — **Blue Pill STM32F103C8T6** + **QTR-8A** (analógico) +
**TB6612FNG** + **2 motores TT**. Control **PID**.

---

## 1. Componentes

| Componente            | Detalle                                              |
|-----------------------|------------------------------------------------------|
| MCU                   | Blue Pill STM32F103C8T6 (ARM Cortex-M3, 72 MHz)      |
| Sensor de línea       | Pololu QTR-8A (8 sensores, **salida analógica**)     |
| Driver de motores     | TB6612FNG (puente H doble)                            |
| Motores               | 2 × motor TT (DC con caja reductora)                 |
| Framework             | Arduino (STM32duino) sobre PlatformIO                |
| Librería del sensor   | `pololu/QTRSensors @ ^4.0.0`                          |

---

## 2. Mapa de pines

### 2.1 Sensor QTR-8A → Blue Pill
Las 8 salidas van al **puerto A consecutivo y en orden** (canales del ADC1):

| Salida QTR | Pin Blue Pill | Canal ADC  |
|-----------:|:-------------:|:-----------|
| OUT 1      | PA0           | ADC1_IN0   |
| OUT 2      | PA1           | ADC1_IN1   |
| OUT 3      | PA2           | ADC1_IN2   |
| OUT 4      | PA3           | ADC1_IN3   |
| OUT 5      | PA4           | ADC1_IN4   |
| OUT 6      | PA5           | ADC1_IN5   |
| OUT 7      | PA6           | ADC1_IN6   |
| OUT 8      | PA7           | ADC1_IN7   |
| LEDON      | PB1           | GPIO (control de emisores IR, opcional) |
| VCC        | **3V3**       | ⚠ NO 5V    |
| GND        | GND           |            |

> ⚠ **Alimentá el QTR-8A con 3.3V.** Las entradas analógicas del STM32 no son
> tolerantes a 5V y el ADC mide respecto a 3.3V. Con 5V saturás las lecturas y
> podés dañar los pines.

### 2.2 Driver TB6612FNG → Blue Pill
Pines de **dirección juntos y en orden** (PB12–PB15) y los **dos PWM juntos** (PB8/PB9):

| Pin TB6612 | Pin Blue Pill | Función                       |
|-----------:|:-------------:|:------------------------------|
| STBY       | PA8           | HIGH = driver habilitado      |
| AIN1       | PB12          | dirección motor A (izquierdo) |
| AIN2       | PB13          | dirección motor A             |
| BIN1       | PB14          | dirección motor B (derecho)   |
| BIN2       | PB15          | dirección motor B             |
| PWMA       | PB8           | PWM motor A (TIM4_CH3)         |
| PWMB       | PB9           | PWM motor B (TIM4_CH4)         |

### 2.3 Alimentación del TB6612FNG

| Pin TB6612 | Conectar a                          |
|-----------:|:------------------------------------|
| VM         | Batería de motores (4.5–13.5V)      |
| VCC        | 3.3V o 5V (lógica)                  |
| GND        | **GND común** con Blue Pill y batería |
| AO1 / AO2  | Bornes del motor A (izquierdo)      |
| BO1 / BO2  | Bornes del motor B (derecho)        |

> 🔌 **Masa común obligatoria:** GND de la Blue Pill, del TB6612 y de la batería
> de motores deben estar todos unidos.

---

## 3. Diagrama de bloques

```
            +-----------------------+
            |      Blue Pill        |
            |   STM32F103C8T6       |
            |                       |
  QTR-8A ---| PA0..PA7  (ADC)       |
   (3V3) ---| PB1  (LEDON)          |
            |                       |
            | PA8  (STBY) ----------|----> TB6612 STBY
            | PB12 PB13 ------------|----> AIN1 AIN2
            | PB14 PB15 ------------|----> BIN1 BIN2
            | PB8  PB9  ------------|----> PWMA PWMB
            +-----------------------+
                                          |        |
                                   TB6612 AO1/AO2  BO1/BO2
                                          |        |
                                      Motor A    Motor B
                                       (izq)      (der)
        Batería ---> VM (TB6612)   ;   GND común a todo
```

---

## 4. Estructura del repositorio

```
line_follower_qtr8a/
├── platformio.ini      # entornos: 'bluepill_f103c8' (robot) y 'test' (prueba HW)
├── include/
│   ├── pins.h          # mapa de pines (editar acá si recableás)
│   └── tb6612.h        # driver del puente H (clase TB6612)
├── src/
│   ├── main.cpp        # firmware del robot: calibración + PID
│   └── test_hw.cpp     # firmware de prueba: sensor + motores por UART
├── README.md
└── CONEXIONES.md       # este documento
```

---

## 5. Software implementado

- **`tb6612.h`** — clase `TB6612` para un canal del puente H:
  - `drive(int speed)` con `speed` de `-255` (reversa) a `255` (adelante), `0` = coast.
  - `brake()` para freno activo.
  - Parámetro `invert` por si un motor gira al revés (no hace falta recablear).
- **`main.cpp`**:
  - Configura el QTR-8A en modo analógico (`setTypeAnalog`) con los 8 pines.
  - **Calibración** automática al arrancar: gira sobre el eje ~5 s barriendo la línea.
  - **Lazo PID** sobre la posición (`readLineBlack`, 0..7000; centro = 3500):
    `correccion = Kp*error + Ki*∫error + Kd*Δerror`.
  - Valores de partida: `Kp = 0.05`, `Ki = 0.0`, `Kd = 0.60`, `baseSpeed = 120`.

---

## 5.b Firmware de prueba de hardware (`test_hw.cpp`)

Programa independiente para verificar el sensor y los motores **antes** de
ajustar el PID. Habla por **UART (USART1 = `Serial1`)** con un adaptador USB-TTL.

### Conexión del adaptador USB-TTL (TX/RX cruzados)

| Adaptador USB-TTL | Pin Blue Pill | Nota                                   |
|-------------------|:-------------:|:---------------------------------------|
| TX                | PA10          | RX del micro                           |
| RX                | PA9           | TX del micro                           |
| GND               | GND           | **común** con la placa y la batería    |
| VCC               | — no conectar | si la placa ya está alimentada         |

> No conectes el VCC del adaptador si la placa ya recibe energía por otro lado
> (ST-Link, USB o batería), para no enfrentar fuentes. PA9/PA10 toleran 5V en RX.

### Uso

```bash
pio run -e test -t upload        # carga el firmware de prueba (vía ST-Link)
pio device monitor -e test       # abre el /dev/ttyUSB* del adaptador a 115200
```

Comandos por teclado en el monitor:

| Tecla   | Acción                                         |
|:-------:|:-----------------------------------------------|
| `s`     | activa/pausa el stream de los 8 sensores       |
| `e`     | enciende/apaga los LEDs IR (emisores) al leer  |
| `f`/`b` | ambos motores adelante / reversa               |
| `l`/`r` | giro izquierda / derecha                        |
| `1`/`2` | motor IZQ adelante / reversa                    |
| `3`/`4` | motor DER adelante / reversa                    |
| `x`     | STOP                                            |
| `+`/`-` | sube / baja la velocidad de prueba              |
| `h`     | reimprime el menú                               |

El stream imprime `S:  v1 v2 ... v8`. Interpretación: **~0 = mucho reflejo
(blanco)**, **~1023 = poco reflejo (negro / línea)**. Pasá la línea por cada
sensor para confirmar el orden PA0→PA7.

---

## 6. Compilar y cargar

El proyecto tiene dos entornos en `platformio.ini`:

```bash
cd line_follower_qtr8a

# Robot (seguidor de linea con PID)
pio run -e bluepill_f103c8 -t upload

# Prueba de hardware (sensor + motores por UART)
pio run -e test -t upload
pio device monitor -e test          # 115200, /dev/ttyUSB* del adaptador
```

Si cargás por **USB-serial** o **DFU** en lugar de ST-Link, cambiá
`upload_protocol` en `platformio.ini` a `serial` o `dfu`.

> Compilación verificada: robot OK (Flash 35.7%) · test OK (Flash 52.8%).

---

## 7. Puesta a punto

1. **Calibración:** al encender, colocá el robot con la línea bajo el centro de la barra; gira solo ~5 s.
2. **Sentido de giro:** si un motor va al revés, poné `invert = true` en su instancia en `main.cpp`.
3. **PID:** ajustá primero `Kp`; si oscila, subí `Kd`; dejá `Ki = 0` salvo error constante en rectas. Subí `baseSpeed` cuando siga bien.
4. **Línea blanca sobre fondo negro:** cambiá `readLineBlack()` por `readLineWhite()` en `loop()`.
