#pragma once
#include <Arduino.h>

// ============================================================================
//  Driver minimo para UN canal del TB6612FNG.
//  Crea dos instancias (motor A y motor B). El pin STBY se maneja aparte.
// ============================================================================
class TB6612 {
public:
    // invert = true si el motor gira al reves de lo esperado (evita recablear)
    TB6612(uint8_t pwm, uint8_t in1, uint8_t in2, bool invert = false)
        : _pwm(pwm), _in1(in1), _in2(in2), _invert(invert) {}

    void begin() {
        pinMode(_pwm, OUTPUT);
        pinMode(_in1, OUTPUT);
        pinMode(_in2, OUTPUT);
        drive(0);
    }

    // speed: -255 (full reversa) .. 0 (parado) .. 255 (full adelante)
    void drive(int speed) {
        if (_invert) speed = -speed;
        speed = constrain(speed, -255, 255);

        if (speed > 0) {                 // adelante
            digitalWrite(_in1, HIGH);
            digitalWrite(_in2, LOW);
            analogWrite(_pwm, speed);
        } else if (speed < 0) {          // reversa
            digitalWrite(_in1, LOW);
            digitalWrite(_in2, HIGH);
            analogWrite(_pwm, -speed);
        } else {                         // coast (rueda libre)
            digitalWrite(_in1, LOW);
            digitalWrite(_in2, LOW);
            analogWrite(_pwm, 0);
        }
    }

    // freno activo (corto entre bornes del motor)
    void brake() {
        digitalWrite(_in1, HIGH);
        digitalWrite(_in2, HIGH);
        analogWrite(_pwm, 0);
    }

private:
    uint8_t _pwm, _in1, _in2;
    bool    _invert;
};
