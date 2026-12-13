#include <PIDController.hpp>

const bool USE_POT_SETPOINT = false;

// LDR calibration constants
const long A = 1000; // Dark resistance (kOhm)
const int B = 15;    // Resistance at 10 lux (kOhm)
const int Rc = 10;   // Series divider resistor (kOhm)

const int PIN_LDR = A0;
const int PIN_POT = A1;
const int PIN_LED = 9;

// Initial gains - tune Kp first, then Ki and Kd per Section 8 & 9
PID::PIDParameters<double> parameters(0.3, 2.0, 0.01);
PID::PIDController<double> pidController(parameters);

float readLDR()
{
    float mean = 0.0f;
    const int samples = 100;
    for (int i = 0; i < samples; i++) {
        float V = (float) analogRead(PIN_LDR);
        if (V >= 1023.0f) V = 1022.0f; // Guard against division by zero
        mean += (V * A * 10.0f) / (B * Rc * (1024.0f - V));
    }
    return mean / samples;
}

double getSetpointLux()
{
    if (!USE_POT_SETPOINT) {
        return 40.0; // after measuring, LED-off = 0 lux and LED-full-on = 55 lux
    }
    int rawPot = analogRead(PIN_POT);
    return map(rawPot, 0, 1023, 20, 600);
}

void setup()
{
    Serial.begin(115200);
    pinMode(PIN_LED, OUTPUT);

    pidController.Setpoint = getSetpointLux();
    pidController.Input = readLDR();
    pidController.TurnOn();
}

void loop()
{
    pidController.Setpoint = getSetpointLux();
    float ilum = readLDR();
    pidController.Input = ilum;
    pidController.Update();

    int pwmOut = (int) pidController.Output;
    if (pwmOut < 0) pwmOut = 0;
    if (pwmOut > 255) pwmOut = 255;

    analogWrite(PIN_LED, pwmOut);

    Serial.print("Setpoint:");
    Serial.print(pidController.Setpoint, 2);
    Serial.print(",Lux:");
    Serial.print(ilum, 2);
    Serial.print(",PWM:");
    Serial.println(pwmOut);
}