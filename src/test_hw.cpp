// ============================================================================
//  TEST DE HARDWARE - seguidor de linea
//  Prueba el sensor QTR-8A y los 2 motores, controlado por UART (USB-TTL).
//
//  Puerto serie: USART1 = Serial1  ->  PA9 (TX), PA10 (RX)
//  Conexion del adaptador USB-TTL:
//      adaptador TX  -> PA10 (RX del micro)
//      adaptador RX  -> PA9  (TX del micro)
//      adaptador GND -> GND  (comun con la placa y la bateria)
//      adaptador VCC -> NO conectar si la placa ya esta alimentada
//
//  Compilar/cargar:   pio run -e test -t upload
//  Monitor serie:     pio device monitor -e test   (115200, /dev/ttyUSB*)
//
//  Stream continuo de los 8 sensores + comandos de teclado para los motores.
// ============================================================================
#include <Arduino.h>
#include <QTRSensors.h>
#include "pins.h"
#include "tb6612.h"

// Puerto de consola: cambia aqui si quisieras otro UART
#define CONSOLE Serial1

QTRSensors qtr;
const uint8_t SensorCount = 8;
uint16_t sensorValues[SensorCount];
const uint8_t sensorPins[SensorCount] = {
    QTR1, QTR2, QTR3, QTR4, QTR5, QTR6, QTR7, QTR8
};

TB6612 motorLeft (PWMA, AIN1, AIN2, /*invert=*/false);
TB6612 motorRight(PWMB, BIN1, BIN2, /*invert=*/true);

bool streamSensors = true;   // imprime las lecturas en bucle
bool useEmitters   = true;   // LEDs IR encendidos al leer
int  testSpeed     = 150;    // 0..255

void printMenu() {
    CONSOLE.println(F("\n===== TEST seguidor de linea (UART PA9/PA10) ====="));
    CONSOLE.println(F("SENSOR:"));
    CONSOLE.println(F("  s  -> activar/pausar stream de sensores"));
    CONSOLE.println(F("  e  -> LEDs IR (emisores) ON/OFF al leer"));
    CONSOLE.println(F("MOTORES:"));
    CONSOLE.println(F("  f  -> ambos ADELANTE        b -> ambos REVERSA"));
    CONSOLE.println(F("  l  -> girar IZQUIERDA       r -> girar DERECHA"));
    CONSOLE.println(F("  1/2 -> motor IZQ adel/rev   3/4 -> motor DER adel/rev"));
    CONSOLE.println(F("  x  -> STOP"));
    CONSOLE.println(F("  +/- -> subir/bajar velocidad de test"));
    CONSOLE.println(F("  h  -> mostrar este menu"));
    CONSOLE.print  (F("Velocidad de test: ")); CONSOLE.println(testSpeed);
    CONSOLE.println(F("Lectura sensor: ~0 = mucho reflejo (blanco), ~1023 = poco (negro)"));
    CONSOLE.println(F("=================================================\n"));
}

void setup() {
    CONSOLE.begin(115200);           // USART1 en PA9/PA10

    pinMode(STBY, OUTPUT);
    digitalWrite(STBY, HIGH);        // habilita el TB6612
    motorLeft.begin();
    motorRight.begin();

    qtr.setTypeAnalog();
    qtr.setSensorPins(sensorPins, SensorCount);
    qtr.setEmitterPin(QTR_EMITTER);

    delay(300);
    printMenu();
}

void handleCommand(char c) {
    switch (c) {
        case 's': streamSensors = !streamSensors;
                  CONSOLE.println(streamSensors ? F(">> stream ON") : F(">> stream OFF")); break;
        case 'e': useEmitters = !useEmitters;
                  CONSOLE.println(useEmitters ? F(">> LEDs IR ON") : F(">> LEDs IR OFF")); break;

        case 'f': motorLeft.drive( testSpeed); motorRight.drive( testSpeed); CONSOLE.println(F(">> ADELANTE"));  break;
        case 'b': motorLeft.drive(-testSpeed); motorRight.drive(-testSpeed); CONSOLE.println(F(">> REVERSA"));   break;
        case 'l': motorLeft.drive(-testSpeed); motorRight.drive( testSpeed); CONSOLE.println(F(">> GIRO IZQ"));  break;
        case 'r': motorLeft.drive( testSpeed); motorRight.drive(-testSpeed); CONSOLE.println(F(">> GIRO DER"));  break;

        case '1': motorLeft.drive(  testSpeed); CONSOLE.println(F(">> IZQ adelante")); break;
        case '2': motorLeft.drive( -testSpeed); CONSOLE.println(F(">> IZQ reversa"));  break;
        case '3': motorRight.drive( testSpeed); CONSOLE.println(F(">> DER adelante")); break;
        case '4': motorRight.drive(-testSpeed); CONSOLE.println(F(">> DER reversa"));  break;

        case 'x': motorLeft.drive(0); motorRight.drive(0); CONSOLE.println(F(">> STOP")); break;

        case '+': testSpeed = min(testSpeed + 10, 255); CONSOLE.print(F(">> vel=")); CONSOLE.println(testSpeed); break;
        case '-': testSpeed = max(testSpeed - 10, 0);   CONSOLE.print(F(">> vel=")); CONSOLE.println(testSpeed); break;

        case 'h': printMenu(); break;
        default:  break;
    }
}

void loop() {
    // comandos por serial
    while (CONSOLE.available()) {
        char c = CONSOLE.read();
        if (c == '\n' || c == '\r' || c == ' ') continue;
        handleCommand(c);
    }

    // stream de sensores cada 200 ms
    static uint32_t last = 0;
    if (streamSensors && millis() - last >= 200) {
        last = millis();
        qtr.read(sensorValues, useEmitters ? QTRReadMode::On : QTRReadMode::Off);
        CONSOLE.print(F("S:"));
        for (uint8_t i = 0; i < SensorCount; i++) {
            CONSOLE.print('\t');
            CONSOLE.print(sensorValues[i]);
        }
        CONSOLE.println();
    }
}
