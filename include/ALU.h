//
// Created by kyguy on 5/8/2026.
// header to simulate Samuel Hoerner's 8bit ALU as close as possible

#ifndef ALU_H
#define ALU_H
#include <stdint.h>
#include "../include/alu_io.h"


/*
Bitmap for control_signals:
  msb -> [ALU_NOT, ALU_EQ, ALU_AND, ALU_SUBTR, ALU_ADD, ALU_OR, CU_SKIF, MBR_WRITE] <- lsb
  CU_SKIF and MBR_WRITE are not used here.
*/
void alu_control(uint8_t control_signals);

#endif //ALU_H
