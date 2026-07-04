//
// Created by kyguy on 5/14/2026.
//
#include <stdio.h>
#include <stdint.h>
#include "../include/ALU.h"
#include "../include/alu_io.h"

#define ALU_CONTROL_MASK 0xFC // 1111 1100

/*
Bitmap for control_signals:
  msb -> [ALU_NOT, ALU_EQ, ALU_AND, ALU_SUBTR, ALU_ADD, ALU_OR, CU_SKIF, MBR_WRITE] <- lsb
  CU_SKIF and MBR_WRITE are not used here.
*/
void alu_control(uint8_t control_signals) {

    control_signals &= ALU_CONTROL_MASK; // mask bits we dont need
	switch (control_signals) {
	    case 0x0:
	        break;
        case 0x80: // ALU_NOT
            set_ac(~get_ac());
            break;
        case 0x40: // ALU_EQ
            set_ac(get_ac() == get_mbr() );
            break;
        case 0x20: // ALU_AND
            set_ac(get_ac() & get_mbr());
            break;
        case 0x10: // ALU_SUBTR
            set_ac( get_ac() + (~get_mbr()+1) ); // In the actual CPU, subtraction is done by flipping the bits of
            break;                               // the second operand, adding 1, then adding the first operand!
        case 0x8: // ALU_ADD
		    set_ac(get_ac() + get_mbr());
            break;
        case 0x4: // ALU_OR
            set_ac(get_ac() | get_mbr());
	        break;
	    default:
            printf("\n%s 0x%02X", "Undefined alu control word: ", control_signals);
	        break;
	}
}
