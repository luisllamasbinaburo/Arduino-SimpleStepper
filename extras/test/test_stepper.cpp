#include "SimpleStepperLib.h"
#include <cstring>
#include <iostream>
#include <new>
#include <stdexcept>

static void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}

static void verify(SimpleStepper::SecuenceType mode, const unsigned* expected, unsigned count)
{
    // Poison automatic storage: the original missing initialization is exposed.
    alignas(SimpleStepper) unsigned char storage[sizeof(SimpleStepper)];
    std::memset(storage, 0xa5, sizeof(storage));
    SimpleStepper* motor = new (storage) SimpleStepper(mode, 8, 9, 10, 11);
    for (unsigned pin = 8; pin <= 11; ++pin)
        require(FakeArduino::pins().mode[pin] == OUTPUT, "Pin was not configured as an output");
    for (unsigned i = 1; i <= count * 3; ++i)
    {
        motor->CW();
        require(FakeArduino::mask(8) == expected[i % count], "CW sequence or wrap is incorrect");
    }
    for (unsigned i = 1; i <= count * 3; ++i)
    {
        motor->CCW();
        require(FakeArduino::mask(8) == expected[(count - i % count) % count], "CCW sequence or wrap is incorrect");
    }
    motor->~SimpleStepper();

    SimpleStepper reverseFirst(mode, 8, 9, 10, 11);
    reverseFirst.CCW();
    require(FakeArduino::mask(8) == expected[count - 1], "First CCW step is incorrect");
    reverseFirst.CW();
    require(FakeArduino::mask(8) == expected[0], "Direction reversal skipped a phase");
}

int main()
{
    try
    {
        const unsigned half[] = {8, 12, 4, 6, 2, 3, 1, 9};
        const unsigned one[] = {8, 4, 2, 1};
        const unsigned two[] = {9, 12, 6, 3};
        verify(SimpleStepper::HalfStep, half, 8);
        verify(SimpleStepper::OnePhase, one, 4);
        verify(SimpleStepper::TwoPhases, two, 4);
        SimpleStepper first(20, 21, 22, 23);
        SimpleStepper second(24, 25, 26, 27);
        first.CW(); first.CW(); second.CCW();
        require(FakeArduino::mask(20) == half[2] && FakeArduino::mask(24) == half[7], "Motor states are not independent");
        alignas(SimpleStepper) unsigned char storage[sizeof(SimpleStepper)];
        SimpleStepper* source = new (storage) SimpleStepper(8, 9, 10, 11);
        source->CW();
        SimpleStepper copied = *source;
        SimpleStepper assigned(SimpleStepper::OnePhase, 12, 13, 14, 15);
        assigned = *source;
        source->~SimpleStepper();
        std::memset(storage, 0, sizeof(storage));
        copied.CW();
        require(FakeArduino::mask(8) == half[2], "Copy depends on destroyed source storage");
        assigned.CCW();
        require(FakeArduino::mask(8) == half[0], "Assignment depends on source storage or copy state");
        std::cout << "Passed phase tables, wraps, initial directions, poisoned storage, independent motors, and copied object lifetimes.\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
