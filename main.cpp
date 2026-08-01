#include "Game.h"
#include <iostream>
#include <exception>
#include <cstdio>

#if defined(__MINGW32__) || defined(__MINGW64__)
extern "C" FILE* __cdecl __imp___iob_func(void) {
    static FILE f[3];
    f[0] = *stdin;
    f[1] = *stdout;
    f[2] = *stderr;
    return f;
}
#endif

int main() {
    try {
        Game game;
        game.run();
    } catch (const std::exception& e) {
        std::cerr << "[Fatal Error] Exception caught in main: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "[Fatal Error] Unknown exception caught in main." << std::endl;
        return 1;
    }
    return 0;
}
