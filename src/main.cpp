#include "seattle_home/app.hpp"
#include <exception>
#include <iostream>

int main(int argc,char** argv) {
    try {
        const auto options=seattle_home::parse_options(argc,argv);
        if (options.help) {
            std::cout << "Seattle Home - OpenGL Architectural Scene\n"
                "Usage: seattle-home [--assets DIR] [--view overview|front|side|rear]\n"
                "  [--width 64..4096] [--height 64..4096] [--orthographic]\n"
                "  [--frames N] [--hidden] [--fixed-time SECONDS] [--screenshot FILE.png]\n"
                "  [--smoke]  Run three deterministic hidden frames and verify pixel content.\n"
                "Controls: WASD move, Q/E rise/descend, mouse look, wheel field of view;\n"
                "  L/K resume/pause light orbit; O/P orthographic/perspective;\n"
                "  R reset camera; M capture/release mouse; Esc close.\n";
            return 0;
        }
        return seattle_home::run_app(options,argv[0]);
    } catch (const std::exception& error) {
        std::cerr << "Seattle Home: " << error.what() << '\n';
        return 1;
    }
}
