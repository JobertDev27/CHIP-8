#include <array>
#include <cstdint>
#include <iostream>

std::array<uint8_t, 4096> memory{}; // RAM memory 4KB (4096) of unsigned 0-255 bits
std::array<uint8_t, 16> V{}; // 16 8-Bit Registers V0 - VF

std::uint16_t ic = 0; 
std::uint16_t pc = 0x200; // Program counter, display current memory address
std::uint8_t sc = 0; // Stack counter, tracks top of stack

// Instructions
std::uint8_t CLS = 0x00E0; // Clear display
std::uint8_t RET = 0x00EE; // Return from subroutine, popping the stack
std::uint8_t JMP = NNN;

int main() {
    std::cout << "Hello World";
    return 0;
}
