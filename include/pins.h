#pragma once
// ============================================================================
//  Mapa de pines - Blue Pill STM32F103C8T6
//  Robot seguidor de linea: QTR-8A + TB6612FNG + 2 motores TT
// ============================================================================

// ---------------------------------------------------------------------------
//  SENSOR QTR-8A (salida ANALOGICA, 8 canales)
//  Todos en el puerto A, consecutivos (PA0..PA7) y en orden.
//  PA0..PA7 son canales del ADC1 (IN0..IN7) -> ideales para lectura analogica.
//
//  IMPORTANTE: alimenta el QTR-8A con 3.3V (pin VCC del modulo), porque las
//  entradas analogicas del STM32 NO son tolerantes a 5V y el ADC mide
//  respecto a 3.3V. Con 5V puedes dañar los pines / saturar las lecturas.
// ---------------------------------------------------------------------------
#define QTR1        PA0   // canal sensor 1
#define QTR2        PA1   // canal sensor 2
#define QTR3        PA2   // canal sensor 3
#define QTR4        PA3   // canal sensor 4
#define QTR5        PA4   // canal sensor 5
#define QTR6        PA5   // canal sensor 6
#define QTR7        PA6   // canal sensor 7
#define QTR8        PA7   // canal sensor 8
#define QTR_EMITTER PB1   // LEDON (control de emisores IR, opcional)

// ---------------------------------------------------------------------------
//  DRIVER TB6612FNG  (puente H doble)
//  Pines de direccion juntos y en orden: PB12, PB13, PB14, PB15
//  Pines PWM juntos:                      PB8 (TIM4_CH3), PB9 (TIM4_CH4)
//  Standby:                               PA8
// ---------------------------------------------------------------------------
#define STBY        PA8   // STBY  (HIGH = driver habilitado)

// Motor A  (lo llamamos motor IZQUIERDO)
#define AIN1        PB12  // AIN1
#define AIN2        PB13  // AIN2
#define PWMA        PB8   // PWMA  (debe ser pin con PWM)

// Motor B  (lo llamamos motor DERECHO)
#define BIN1        PB14  // BIN1
#define BIN2        PB15  // BIN2
#define PWMB        PB9   // PWMB  (debe ser pin con PWM)
