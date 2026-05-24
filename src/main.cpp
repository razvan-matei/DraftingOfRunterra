#include "AppEngine.hpp"
#include <iostream>
#include <exception>

int main() {
    try {
        AppEngine app;
        app.run();
    } 
    catch (const std::exception& e) {
        std::cerr << "CRITICAL: System runtime exception caught: " << e.what() << "\n";
        return 1;
    } 
    catch (...) {
        std::cerr << "CRITICAL: An unknown structural error occurred during execution.\n";
        return 1;
    }

    return 0;
}