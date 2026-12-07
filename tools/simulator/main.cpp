#include "SimpleStepperLib.h"
#include <fstream>
#include <iostream>

int main(int argc, char** argv)
{
    if (argc != 2) { std::cerr << "Usage: stepper_visuals output.svg\n"; return 1; }
    std::ofstream out(argv[1], std::ios::binary);
    if (!out) return 1;
    out << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"1040\" height=\"650\" viewBox=\"0 0 1040 650\" role=\"img\" aria-labelledby=\"title desc\">\n"
        << "<title id=\"title\">SimpleStepper output sequences</title><desc id=\"desc\">Four coil outputs captured from the real library during clockwise steps in all three modes. Filled circles are energized coils.</desc>\n"
        << "<rect width=\"1040\" height=\"650\" rx=\"24\" fill=\"#101b2c\"/><g font-family=\"Segoe UI,Arial,sans-serif\">"
        << "<text x=\"40\" y=\"56\" font-size=\"14\" letter-spacing=\"3\" fill=\"#56d8cc\">ARDUINO / MOTION</text>"
        << "<text x=\"40\" y=\"110\" font-size=\"42\" font-weight=\"700\" fill=\"#f0f5ff\">SimpleStepper</text>"
        << "<text x=\"40\" y=\"145\" font-size=\"19\" fill=\"#b5c5dc\">One call. One phase advance. Your timing.</text>";
    const SimpleStepper::SecuenceType modes[] = {SimpleStepper::HalfStep, SimpleStepper::OnePhase, SimpleStepper::TwoPhases};
    const char* labels[] = {"HALF STEP", "ONE PHASE", "TWO PHASES"};
    for (unsigned panel = 0; panel < 3; ++panel)
    {
        SimpleStepper motor(modes[panel], 8, 9, 10, 11);
        const int x = 40 + static_cast<int>(panel) * 332;
        const unsigned count = panel == 0 ? 8 : 4;
        out << "<rect x=\"" << x << "\" y=\"185\" width=\"296\" height=\"374\" rx=\"14\" fill=\"#1b2b42\"/>"
            << "<text x=\"" << x + 20 << "\" y=\"218\" font-size=\"14\" letter-spacing=\"2\" fill=\"#56d8cc\">" << labels[panel] << "</text>";
        for (int coil = 0; coil < 4; ++coil)
            out << "<text x=\"" << x + 104 + coil * 43 << "\" y=\"250\" text-anchor=\"middle\" font-size=\"13\" fill=\"#b5c5dc\">IN" << coil + 1 << "</text>";
        for (unsigned step = 1; step <= count; ++step)
        {
            motor.CW();
            const unsigned mask = FakeArduino::mask(8);
            const int y = 282 + static_cast<int>(step - 1) * 33;
            out << "<text x=\"" << x + 20 << "\" y=\"" << y + 5 << "\" font-size=\"13\" fill=\"#dbe6f5\">CW " << step << "</text>";
            for (int coil = 0; coil < 4; ++coil)
                out << "<circle cx=\"" << x + 104 + coil * 43 << "\" cy=\"" << y << "\" r=\"10\" fill=\"" << ((mask & (1u << coil)) ? "#56d8cc" : "#30445f") << "\"/>";
        }
    }
    out << "<circle cx=\"50\" cy=\"590\" r=\"7\" fill=\"#56d8cc\"/><text x=\"67\" y=\"595\" font-size=\"14\" fill=\"#b5c5dc\">Coil on</text>"
        << "<circle cx=\"200\" cy=\"590\" r=\"7\" fill=\"#30445f\"/><text x=\"217\" y=\"595\" font-size=\"14\" fill=\"#b5c5dc\">Coil off</text>"
        << "<text x=\"40\" y=\"626\" font-size=\"13\" fill=\"#b5c5dc\">Captured from src/SimpleStepperLib.cpp with a fake Arduino GPIO layer. CCW traverses phases in reverse.</text></g></svg>\n";
    return out.good() ? 0 : 1;
}
