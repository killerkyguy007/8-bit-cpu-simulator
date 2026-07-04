//
// Created by kyguy on 5/8/2026.
//
#ifndef MEMORY_H
#define MEMORY_H
#include <stdint.h>

/**
This mem control function is ran before register or memory write operation.
This is done so the environment is set up for any writes done in the sim.

Bitmap for control signals:
            msb -> [OUT, INT, BACK, NEXT, MEM_WRITE, MEM_READ, ALU_NOT, ALU_EQ] <- lsb
Note: ALU_EQ and ALU_NOT are not used in this function. They just along for the ride fr

@param: control_signals: A uint8_t byte that holds bits 14 to 21 of original the control word
 */
void mem_read_control(uint8_t control_signals);

/**
This mem control function is ran after register and memory read operations.
This is done so the environment is set up for any writes done in the sim.

Bitmap for control signals:
            msb -> [OUT, INT, BACK, NEXT, MEM_WRITE, MEM_READ, ALU_NOT, ALU_EQ] <- lsb
Note: ALU_EQ and ALU_NOT are not used in this function. They just along for the ride fr

@param: control_signals: A uint8_t byte that holds bits 14 to 21 of original the control word
 */
void mem_write_control(uint8_t control_signals);

/**
 * Loads the program byte array into memory by assigning a pointer to it.
 * @param program A pointer to an array of uint8 bytes
 */
void load_program_into_mem(uint8_t *program);
#endif //MEMORY_H
