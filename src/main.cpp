#include "core/Engine.hpp"

#include <exception>
#include <iostream>

int main() {
    try {
        wawe::Engine engine;
        return engine.run();
    } catch (const std::exception& error) {
        std::cerr << "\n[FATAL] " << error.what() << '\n';
        return 1;
    }
}
