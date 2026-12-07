#include <SimpleStepperLib.h>

// Uno pins 8..11 -> ULN2003 IN1..IN4. Use a separate rated motor supply.
SimpleStepper stepper(SimpleStepper::HalfStep, 8, 9, 10, 11);
const unsigned long stepIntervalUs = 3000;
unsigned long lastStepUs = 0;
unsigned int stepsInDirection = 0;
bool clockwise = true;

void setup()
{
    lastStepUs = micros();
}

void loop()
{
    const unsigned long now = micros();
    // Unsigned subtraction also works across the micros() rollover.
    if (now - lastStepUs >= stepIntervalUs)
    {
        lastStepUs = now; // Do not emit a burst of catch-up steps after a stall.
        if (clockwise) stepper.CW();
        else stepper.CCW();
        if (++stepsInDirection == 512)
        {
            stepsInDirection = 0;
            clockwise = !clockwise;
        }
    }
    // Read sensors or perform other short tasks here.
}
