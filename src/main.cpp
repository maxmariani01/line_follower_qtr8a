// ============================================================================
//  Robot seguidor de linea
//  Blue Pill STM32F103C8T6 + QTR-8A (analogico) + TB6612FNG + 2 motores TT
//
//  Control PID sobre la posicion de la linea.
//  - Linea NEGRA sobre fondo claro -> usa readLineBlack()
//  - Si tu pista es linea BLANCA sobre fondo oscuro -> usa readLineWhite()
// ============================================================================
#include <Arduino.h>
#include <QTRSensors.h>
#include "pins.h"
#include "tb6612.h"

// ----------------------------------------------------------------------------
//  Sensor
// ----------------------------------------------------------------------------
QTRSensors qtr;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];

const uint8_t sensorPins[SensorCount] = {
    QTR1, QTR2, QTR3, QTR4, QTR5, QTR6, QTR7, QTR8
};

// ----------------------------------------------------------------------------
//  Motores  (ajusta 'invert' si alguno gira al reves)
// ----------------------------------------------------------------------------
TB6612 motorLeft (PWMA, AIN1, AIN2, /*invert=*/false);
TB6612 motorRight(PWMB, BIN1, BIN2, /*invert=*/false);

// ----------------------------------------------------------------------------
//  Parametros PID  (PUNTO DE PARTIDA - ajustar en pista)
// ----------------------------------------------------------------------------
float Kp = 0.05f;   // proporcional
float Ki = 0.0f;    // integral (empieza en 0)
float Kd = 0.60f;   // derivativo

int baseSpeed = 120;   // velocidad de crucero (0..255)
int maxSpeed  = 255;   // tope de PWM

const int CENTER = (SensorCount - 1) * 1000 / 2;  // 3500 para 8 sensores

float integral  = 0;
int   lastError = 0;

// ----------------------------------------------------------------------------
//  Calibracion: gira el robot sobre su eje para que los 8 sensores barran
//  la linea y el fondo. Coloca el robot con la linea bajo el centro.
// ----------------------------------------------------------------------------
void calibrate() {
    for (uint16_t i = 0; i < 200; i++) {
        qtr.calibrate();
        if      (i < 50)  { motorLeft.drive( 80); motorRight.drive(-80); }
        else if (i < 150) { motorLeft.drive(-80); motorRight.drive( 80); }
        else              { motorLeft.drive( 80); motorRight.drive(-80); }
        delay(20);
    }
    motorLeft.drive(0);
    motorRight.drive(0);
}

// ----------------------------------------------------------------------------
void setup() {
    Serial.begin(115200);

    pinMode(STBY, OUTPUT);
    digitalWrite(STBY, HIGH);          // habilita el TB6612

    motorLeft.begin();
    motorRight.begin();

    qtr.setTypeAnalog();               // QTR-8A = salida analogica
    qtr.setSensorPins(sensorPins, SensorCount);
    qtr.setEmitterPin(QTR_EMITTER);    // controla los LEDs IR (opcional)

    delay(800);                        // tiempo para soltar el robot
    calibrate();
    delay(300);
}

// ----------------------------------------------------------------------------
void loop() {
    // position: 0..7000 ; 3500 = linea centrada
    uint16_t position = qtr.readLineBlack(sensorValues);

    int   error      = (int)position - CENTER;
    integral        += error;
    int   derivative = error - lastError;
    lastError        = error;

    float correction = Kp * error + Ki * integral + Kd * derivative;

    int leftSpeed  = baseSpeed + (int)correction;
    int rightSpeed = baseSpeed - (int)correction;

    leftSpeed  = constrain(leftSpeed,  -maxSpeed, maxSpeed);
    rightSpeed = constrain(rightSpeed, -maxSpeed, maxSpeed);

    motorLeft.drive(leftSpeed);
    motorRight.drive(rightSpeed);
}
