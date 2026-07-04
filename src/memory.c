//
// Created by kyguy on 5/10/2026.
//
//
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "../include/memory.h"
#include "../include/databus.h"
#define MAX_STR_SIZE     256
#define MEM_CONTROL_MASK 0xFC // 1111 1100 (drops lowest 2 bits)

// str_ptr: indexes where next char should be in str buffer, also a counter for how many chars written

uint8_t bias = 0, mem_ptr = 0, str_ptr = 0, *memory; // Program size is determined at runtime

char    str_buffer[MAX_STR_SIZE];
char*   str = str_buffer;


void load_program_into_mem(uint8_t *program) {
  memory = program;
}

/**
 * Resets bias, mem_ptr, and str_ptr to 0.
 * Clears str buffer.
 */
void reset_mem() {
  bias = 0, mem_ptr = 0, str_ptr = 0;
  for (int i = 0; i < 256; i++) {
    str_buffer[i] = 0;
  }
}

/**
This memory control function is ran before register or memory write operation.
This is done so the databus is set up for any writes done in the sim.
It only checks for a memory read operation.
Bitmap for control signals:
            msb -> [OUT, INT, BACK, NEXT, MEM_WRITE, MEM_READ, ALU_NOT, ALU_EQ] <- lsb
Note: ALU_EQ and ALU_NOT are not used in this function.

@param control_signals The lower 8 control bits from the control unit.
*/
void mem_read_control(uint8_t control_signals) {

  if (memory == NULL) {
    printf("Program not yet declared!");
    return;
  }

  control_signals &= MEM_CONTROL_MASK; // mask bits we dont need

  if (control_signals == 0x4) {
    databus = memory[mem_ptr];
  }
}

/**
This mem control function is ran after register and memory read operations.
This is done so the environment is set up for any writes done in the sim.

Bitmap for control signals:
            msb -> [OUT, INT, BACK, NEXT, MEM_WRITE, MEM_READ, ALU_NOT, ALU_EQ] <- lsb
Note: ALU_EQ and ALU_NOT are not used in this function. They just along for the ride fr
 */
void mem_write_control(uint8_t control_signals) {

  if (memory == NULL) {
    printf("Program not yet declared!");
    return;
  }

  control_signals &= MEM_CONTROL_MASK; // mask bits we dont need
  switch (control_signals) {
    case 0x0:
      break;
    case 0x4: // read (skipped here, since it is supposed to be checked for by mem_read_control() prev
      break;
    case 0x8: // write
      memory[mem_ptr] = databus;
      break;
    case 0xC: // set mem ptr
      mem_ptr = databus + (16 * bias);
      break;
    case 0x10: // next
      bias += (bias < 16) ? 1 : -16;
      break;
    case 0x20: // back
      bias -= (bias != 0) ? 1 : 0;
      break;
    case 0x30: // next and back, reset mem / halt
      reset_mem();
      break;
    case 0x40: // in sys call
      str_buffer[str_ptr++] = (char)memory[mem_ptr];
      break;
    case 0x80: // out sys call
      printf("\nCPU STRING OUT: %s \nDecimal Integer at address: %d\n", str, memory[mem_ptr]);
      break;
    default:
      printf("\n%s 0x%02X", "Undefined memory control word: ", control_signals);
      break;
  }
}

