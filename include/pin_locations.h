//
// Created by kyguy on 5/12/2026.
// Defines the bit positions for the control signals in the control word.
// Each control signal corresponds to a specific bit in the control word,
// and these macros make it easier to set and check those bits when simulating the control unit's behavior.
//
#ifndef PIN_LOCATIONS_H
#define PIN_LOCATIONS_H

// control word "pin" locations (bit positions)
#define MAR_READ  (1u << 0) // regs control lsb
#define MAR_WRITE (1u << 1)
#define PC_READ   (1u << 2)
#define PC_WRITE  (1u << 3)
#define PC_INC    (1u << 4)
#define IR_WRITE  (1u << 5)
#define AC_READ   (1u << 6)
#define AC_WRITE  (1u << 7)
#define MBR_WRITE (1u << 8) // alu control lsb
#define CU_SKIF   (1u << 9)
#define ALU_OR    (1u << 10)
#define ALU_ADD   (1u << 11)
#define ALU_SUBTR (1u << 12)
#define ALU_AND   (1u << 13)
#define ALU_EQ    (1u << 14) // mem control lsb
#define ALU_NOT   (1u << 15) // alu control msb and regs control msb
#define MEM_READ  (1u << 16)
#define MEM_WRITE (1u << 17)
#define MEM_NEXT  (1u << 18)
#define MEM_BACK  (1u << 19)
#define MEM_IN    (1u << 20)
#define MEM_OUT   (1u << 21) // mem control msb
#define NOP        0x0       // lol it looks like a lil face

#endif //PIN_LOCATIONS_H
