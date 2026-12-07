# SimpleStepper

Advance a four-input stepper driver by one step, with half-step and two full-step sequences.

![SimpleStepper — an Arduino library by Luis Llamas](docs/images/cover.svg)

[![CI](https://github.com/luisllamasbinaburo/Arduino-SimpleStepper/actions/workflows/ci.yml/badge.svg)](https://github.com/luisllamasbinaburo/Arduino-SimpleStepper/actions/workflows/ci.yml)
[![License: Apache 2.0](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)

SimpleStepper handles the coil sequence while your sketch decides when to step, how far to move, and when to reverse. It fits small projects with a 28BYJ-48 motor and ULN2003 driver, or applications that already have a scheduler.

- **One call, one step:** `CW()` and `CCW()` update the four output pins immediately.
- **Three sequences:** `HalfStep` (default), `OnePhase`, and `TwoPhases`.
- **Your timing:** use a delay for a first experiment or `micros()` for cooperative timing.
- **Independent motors:** each instance stores its own phase index and pins; immutable phase tables are shared.

## Contents

[Quick start](#quick-start) · [Wiring](#wiring) · [Installation](#installation) · [Sequences](#sequences) · [Examples](#examples) · [API](#api) · [Limits](#limits) · [Development](#development)

## Quick start

Use an Arduino Uno, ULN2003 driver board, 5 V 28BYJ-48 motor, and a supply rated for that motor. Connect the hardware as shown below, then upload this sketch:

~~~cpp
#include <SimpleStepperLib.h>

SimpleStepper stepper(8, 9, 10, 11); // Default: HalfStep.

void setup() {}

void loop()
{
    stepper.CW();
    delay(3);
}
~~~

The motor should turn slowly. The physical direction depends on motor wiring; exchange `CW()` for `CCW()` to reverse it. Start slowly and tune the interval for the motor, load, and supply.

## Wiring

![Arduino Uno, ULN2003, and 28BYJ-48 wiring](docs/images/wiring.svg)

| Arduino Uno | ULN2003 board | Purpose |
| --- | --- | --- |
| D8 | IN1 | First constructor pin |
| D9 | IN2 | Second constructor pin |
| D10 | IN3 | Third constructor pin |
| D11 | IN4 | Fourth constructor pin |
| GND | GND / supply negative | Common reference |
| Separate motor supply positive | V+ | Motor power at the motor's rated voltage |

Plug the motor's five-wire connector into the ULN2003 board. Drive motor coils through the driver, never directly from GPIO. The shown supply is for a **5 V rated** 28BYJ-48; check the label on your motor. Use a common ground with the Arduino.

On an ESP8266 or ESP32, select four suitable output GPIO numbers for your board in the constructor and confirm the driver's input logic compatibility. The Uno pin numbers shown here are not a portable pin assignment.

## Installation

In Arduino IDE, open **Library Manager** and search for **SimpleStepper**. The ZIP option below also installs the current checkout.

Download the repository as a ZIP and use **Sketch → Include Library → Add .ZIP Library** in Arduino IDE, or place the checkout in your sketchbook's `libraries` folder.

For PlatformIO:

~~~ini
lib_deps = https://github.com/luisllamasbinaburo/Arduino-SimpleStepper.git
~~~

Include `SimpleStepperLib.h`. No additional library dependencies are required.

## Sequences

![Output phases captured from SimpleStepper](docs/images/sequences.svg)

| Mode | Phases in one electrical cycle | Active coils |
| --- | --- | --- |
| `SimpleStepper::HalfStep` | 8 | Alternates one and two |
| `SimpleStepper::OnePhase` | 4 | One |
| `SimpleStepper::TwoPhases` | 4 | Two |

Each call advances the stored phase index before writing the outputs. A new object starts at index zero with no phase explicitly energized by the constructor; the first `CW()` writes index one and the first `CCW()` writes the final index. This matches the historical behavior of global objects.

The top visual shows outputs captured from the real library. Reversing direction traverses the same phase table in reverse. This is an electrical sequence: it does not determine the motor's shaft angle or account for a gearbox.

## Examples

| Sketch | What it demonstrates | Hardware |
| --- | --- | --- |
| [BasicStep](examples/BasicStep/BasicStep.ino) | Minimal continuous rotation | Uno + driver + motor + supply |
| [SimpleStepper](examples/SimpleStepper/SimpleStepper.ino) | Twenty steps in each direction using a delay | Same |
| [NonBlockingStep](examples/NonBlockingStep/NonBlockingStep.ino) | `micros()` timing and reversal every 512 steps | Same |

The non-blocking example uses unsigned elapsed-time subtraction, so the timer check survives `micros()` rollover. Call `loop()` often enough to meet the chosen step interval.

## API

| Member | Description |
| --- | --- |
| `SimpleStepper(uint8_t pin1, uint8_t pin2, uint8_t pin3, uint8_t pin4)` | Construct with `HalfStep`; configure four pins as outputs |
| `SimpleStepper(SecuenceType sequence, uint8_t pin1, uint8_t pin2, uint8_t pin3, uint8_t pin4)` | Select the sequence explicitly |
| `void CW()` | Advance one phase in the forward sequence |
| `void CCW()` | Advance one phase in the reverse sequence |
| `uint8_t Pin1, Pin2, Pin3, Pin4` | Public output pin numbers; normally set only by the constructor |
| `SecuenceType` | Original public enum spelling: `HalfStep`, `OnePhase`, `TwoPhases` |

Changing a public pin member does not call `pinMode()` for the new pin. Prefer constructing a separate object with the correct pins.

## Limits

The library does not schedule steps, count position, accelerate, home, detect missed steps, or release energized coils. It keeps the last output pattern active after movement stops. It is not a STEP/DIR pulse generator for A4988, DRV8825, or similar drivers. A bipolar motor needs an appropriate dual H-bridge and matching coil/input mapping.

There is no speed or steps-per-revolution parameter. Motor and gearbox specifications determine how electrical steps translate to shaft motion. Calling faster than the motor can follow can cause missed steps; there is no feedback.

| Build target | Coverage | Hardware verification |
| --- | --- | --- |
| Arduino Uno / AVR | CI compiles all sketches | Not performed |
| NodeMCU / ESP8266 | CI compiles all sketches | Not performed |
| ESP32 Dev Module | CI compiles all sketches | Not performed |
| Native C++11 | GPIO sequence regression tests | Simulated GPIO only |

## Development

Native tests compile the real implementation with fake Arduino GPIO:

~~~sh
cmake -S extras/test -B build-test
cmake --build build-test --config Release
ctest --test-dir build-test -C Release --output-on-failure
~~~

They check all three phase tables in both directions, wrapping, direction reversal, poisoned automatic storage, output pin modes, independent motors, and copies whose source object has been destroyed. The visual generator uses the same GPIO layer; see [tools/simulator](tools/simulator/README.md).

To compile a sketch with Arduino CLI:

~~~sh
arduino-cli compile --fqbn arduino:avr:uno --library . --warnings all examples/BasicStep
~~~

See [CHANGELOG.md](CHANGELOG.md) for changes. Licensed under [Apache-2.0](LICENSE). Created by [Luis Llamas](https://www.luisllamas.es); see the [original article](https://www.luisllamas.es/libreria-arduino-simplestepper/).
