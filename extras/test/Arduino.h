#ifndef SIMPLE_STEPPER_TEST_ARDUINO_H
#define SIMPLE_STEPPER_TEST_ARDUINO_H
#include <stdint.h>

#define OUTPUT 1
#define B1000 0x8
#define B0100 0x4
#define B0010 0x2
#define B0001 0x1
#define B1001 0x9
#define B1100 0xc
#define B0110 0x6
#define B0011 0x3
#define bitRead(value, bit) (((value) >> (bit)) & 0x01)

namespace FakeArduino
{
struct Pins
{
    uint8_t mode[256];
    uint8_t value[256];
    Pins() : mode(), value() {}
};
inline Pins& pins() { static Pins state; return state; }
inline unsigned mask(uint8_t first)
{
    unsigned result = 0;
    for (unsigned bit = 0; bit < 4; ++bit)
        result |= static_cast<unsigned>(pins().value[first + bit]) << bit;
    return result;
}
}

inline void pinMode(uint8_t pin, uint8_t mode) { FakeArduino::pins().mode[pin] = mode; }
inline void digitalWrite(uint8_t pin, uint8_t value) { FakeArduino::pins().value[pin] = value; }
#endif
