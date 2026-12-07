#include <SimpleStepperLib.h>

// Uno pins 8..11 connect to ULN2003 IN1..IN4, not directly to motor coils.
SimpleStepper stepper(8, 9, 10, 11); // HalfStep is the default.

void setup() {}

void loop()
{
    stepper.CW();
    delay(3); // Start slowly; adjust for the motor, load, and supply.
}
