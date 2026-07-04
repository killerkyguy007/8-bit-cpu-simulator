//
// Created by kyguy on 5/8/2026.
//

#ifndef MICROCODED_ROM_H
#define MICROCODED_ROM_H
#include <stdint.h>
#include <stdbool.h>

uint32_t  get_control_signals(uint8_t cycle);
void      set_clock_mode(bool set_to_auto);
void      set_auto_delay(float delay_in_secs);

#endif //MICROCODED_ROM_H
