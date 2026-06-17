// Example mod logic is compiled into BridgenauticaCore via bootstrap.cpp.
// This target documents the public API surface modders should use.

#include <bridgenautica/bridgenautica.hpp>

#include <iostream>

int main() {
    std::cout << "oxygen_logger is injected as part of BridgenauticaCore." << std::endl;
    std::cout << "Use Subnautica::Player::GetOxygen() from your mod code." << std::endl;
    return 0;
}
