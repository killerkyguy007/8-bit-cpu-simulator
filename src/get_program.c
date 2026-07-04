//
// Created by kyguy on 5/28/2026.
//
// In this version, programs are hardcoded below.
// They can be represented with hex or decimal <= to 255. Hex is recommended.
// Just enter each memory entry as a value in the hardcoded program array.
//

#include "../include/get_program.h"

// For testing phase, program is hardcoded here.
// Eventually we will parse a txt csv of hex bytes

uint8_t program[] = { // 1 page demo program
    0xB9, // In 9
    0xBA, // In 10
    0xBB,
    0xBC,
    0xBD,
    0xBE,
    0xBF, // In 15
    0xC0, // Out 0 (print str)
    0x70, // jmp to start
    0x48, // H
    0x69, // i
    0x57, // W
    0x6F, // o
    0x72, // r
    0x6C, // l
    0x64, // d  (ascii codes)
};

// This will in the future take a file path arg to parse a .txt
uint8_t* get_program() {
  return program;
}
