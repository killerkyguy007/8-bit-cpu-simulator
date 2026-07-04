//
// Created by kyguy on 5/13/2026.
//

#ifndef ALU_IO_H
#define ALU_IO_H
#include <stdint.h>

/**
 * Accessor function for the Memory Buffer Register.
 *
 * Intended only for the ALU.
 */
uint8_t get_mbr();

/**
 * Accessor function for the Accumulator Register.
 *
 * Intended only for the ALU.
 */
uint8_t get_ac();

/**
 * Mutator function for the Accumulator Register.
 *
 * Intended only for the ALU.
 */
void set_ac(uint8_t val);


#endif //ALU_IO_H
