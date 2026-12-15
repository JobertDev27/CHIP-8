#include <array>
#include <cstdint>
#include <iostream>
#include <stack>

std::array<uint8_t, 4096> memory{}; // RAM memory 4KB (4096) of unsigned 0-255 bits
std::array<uint8_t, 16> V{}; // 16 8-Bit Registers V0 - VF

std::uint16_t ic = 0; 
std::uint16_t pc = 0x200; // Program counter, display current memory address
std::uint8_t sc = 0; // Stack counter, tracks top of stack

std::uint8_t frame_rate = 60;

std::stack<uint8_t> subroutine;

// Timers
std::uint8_t delay_timer = 0, sound_timer = 0;

// Frame Buffer
const std::uint8_t frame_width = 64, frame_height = 32;
std::array<std::array<bool, frame_height>, frame_width> frame_buffer{};

void load_fonts() {
    std::array<uint8_t, 80> font_hex{
        0xF0, 0x90, 0x90, 0x90, 0xF0, // 0
        0x20, 0x60, 0x20, 0x20, 0x70, // 1
        0xF0, 0x10, 0xF0, 0x80, 0xF0, // 2
        0xF0, 0x10, 0xF0, 0x10, 0xF0, // 3
        0x90, 0x90, 0xF0, 0x10, 0x10, // 4
        0xF0, 0x80, 0xF0, 0x10, 0xF0, // 5
        0xF0, 0x80, 0xF0, 0x90, 0xF0, // 6
        0xF0, 0x10, 0x20, 0x40, 0x40, // 7
        0xF0, 0x90, 0xF0, 0x90, 0xF0, // 8
        0xF0, 0x90, 0xF0, 0x10, 0xF0, // 9
        0xF0, 0x90, 0xF0, 0x90, 0x90, // A
        0xE0, 0x90, 0xE0, 0x90, 0xE0, // B
        0xF0, 0x80, 0x80, 0x80, 0xF0, // C
        0xE0, 0x90, 0x90, 0x90, 0xE0, // D
        0xF0, 0x80, 0xF0, 0x80, 0xF0, // E
        0xF0, 0x80, 0xF0, 0x80, 0x80  // F
	};
    
    for (std::uint8_t i = 0x050; i <= 0x09F; i++) {
	memory[i] = font_hex[i - 0x050];
    }

}

int decode(uint16_t instruction) {
    switch (instruction) {
	case 0x00E0:
	    for (size_t i = 0; i < frame_width; i++) {
		for (size_t x = 0; x < frame_height; x++) {
		    frame_buffer[i][x] = false;
		}
	    }
	    break;
    }
    return 0;
}

int main() {
    while (true) {
	std::uint16_t instruction = (static_cast<uint8_t>(memory[pc]) << 8) | memory[pc + 1]; // concat 2 bits using bit shifting and bit OR
	decode(instruction);
    }

    return 0;
}

