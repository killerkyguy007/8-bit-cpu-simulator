//
// Created by kyguy on 5/8/2026.
// Simulates the microcoded rom lookup function of the control unit
//
#include <stdio.h>
#include <unistd.h>
#include "../include/ir_to_cu.h"
#include "../include/control_unit.h"
#include "../include/pin_locations.h"

#define MEM_SELECT (MEM_READ | MEM_WRITE | MAR_READ)  // These macros are macros for the macros O_o
#define GET_WORD   (MEM_READ | MBR_WRITE)
#define SET_PC     (MAR_READ | PC_WRITE)
#define MAR_TO_MBR (MAR_READ | MBR_WRITE)

#define FETCH_0 (MAR_WRITE | PC_READ)
#define FETCH_1 MEM_SELECT
#define FETCH_2 (MEM_READ | MAR_WRITE | IR_WRITE)
#define FETCH_3 PC_INC
#define LOAD_4  MEM_SELECT
#define LOAD_5  (MEM_READ | AC_WRITE)
#define STORE_4 MEM_SELECT
#define STORE_5 (AC_READ | MEM_WRITE)
#define ADD_4   MEM_SELECT
#define ADD_5   GET_WORD
#define ADD_6   (ALU_ADD | AC_WRITE)
#define AND_4   MEM_SELECT
#define AND_5   GET_WORD
#define AND_6   (ALU_AND | AC_WRITE)
#define OR_4    MEM_SELECT
#define OR_5    GET_WORD
#define OR_6    (ALU_OR | AC_WRITE)
#define EQ_4    (ALU_EQ | AC_WRITE)
#define NOT_4   (ALU_NOT | AC_WRITE)
#define JMP_4   SET_PC
#define SKIF_4  (CU_SKIF | PC_INC )
#define NEXT_4  (SET_PC | MEM_NEXT)
#define BACK_4  (SET_PC | MEM_BACK)
#define IN_4    MEM_SELECT
#define IN_5    MEM_IN
#define OUT_4   MEM_SELECT
#define OUT_5   MEM_OUT
#define ADDD_4  MAR_TO_MBR
#define ADDD_5  (ALU_ADD | AC_WRITE)
#define SUBD_4  MAR_TO_MBR
#define SUBD_5  (ALU_ADD | ALU_SUBTR | AC_WRITE)
#define HALT_4  (MEM_NEXT | MEM_BACK | PC_WRITE | AC_WRITE | MBR_WRITE | IR_WRITE)

char     holder; // holds input buffer for scanf while stepping thru the program in manual mode
int      micro_sec_delay = 1000000;
bool     use_auto_mode = false;

void set_auto_delay(float delay_in_secs) {
  micro_sec_delay = delay_in_secs * 1000000; // mult by 1 mill to convert to micro secs (for usleep)
}
void set_clock_mode(bool set_to_auto) {
	use_auto_mode = set_to_auto;
}
void divide_clock() {

  if (use_auto_mode) {
    usleep(micro_sec_delay);
  } else {
    printf("%s","Press ENTER key to continue to next cycle...");
	scanf("%c", &holder);
  }
}

uint32_t cycle_4_execute() {
  switch (get_ir()) {
    case 0x0: return LOAD_4;
    case 0x1: return STORE_4;
    case 0x2: return ADD_4;
    case 0x3: return AND_4;
    case 0x4: return OR_4;
    case 0x5: return EQ_4;
    case 0x6: return NOT_4;
    case 0x7: return JMP_4;
    case 0x8: return SKIF_4;
    case 0x9: return NEXT_4;
    case 0xA: return BACK_4;
    case 0xB: return IN_4;
    case 0xC: return OUT_4;
    case 0xD: return ADDD_4;
    case 0xE: return SUBD_4;
    case 0xF: return HALT_4;
    default:  return NOP; // Default to NOP control signals for unknown opcodes
  }
}
uint32_t cycle_5_execute() {
  switch (get_ir()) {
    case 0x0: return LOAD_5;
    case 0x1: return STORE_5;
    case 0x2: return ADD_5;
    case 0x3: return AND_5;
    case 0x4: return OR_5;
    case 0xB: return IN_5;
    case 0xC: return OUT_5;
    case 0xD: return ADDD_5;
    case 0xE: return SUBD_5;
    default:  return NOP; // Default to NOP control signals for unknown opcodes
  }
}
uint32_t cycle_6_execute() {
  switch (get_ir()) {
    case 0x2: return ADD_6;
    case 0x3: return AND_5;
    case 0x4: return OR_6;
    default:  return NOP; // Default to NOP control signals for unknown opcodes
  }
}

/*
 * Returns a 32 bit uint where the lower 22 bits represent a control word. (Active pins)
 */
uint32_t get_control_signals(uint8_t cycle) {
  divide_clock();
  switch (cycle) {
    case 0x0: return FETCH_0;
    case 0x1: return FETCH_1;
    case 0x2: return FETCH_2;
    case 0x3: return FETCH_3;
    case 0x4: return cycle_4_execute();
    case 0x5: return cycle_5_execute();
    case 0x6: return cycle_6_execute();
    default:  return NOP;
  }
}
