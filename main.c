#include <stdio.h>
#include <stdint.h>
#include "include/ALU.h"
#include "include/memory.h"
#include "include/registers.h"
#include "../include/databus.h" // includes the shared "databus" byte var (uint8_t)
#include "include/get_program.h"
#include "include/control_unit.h"

#define MAX_INSTRUCTION_RUNS 32

int main(void) {

    uint8_t            cycle = 0;
    uint8_t         *program = get_program();
    int              counter = 0;     // Testing feature, count num instructions sim runs before it stops
    const float  clock_speed = 0.33f; // In seconds
    //int    menu_choice = 0;

    printf("Welcome to the KSU-SPSU 8-Bit CPU Simulator!\n");

    set_auto_delay(clock_speed);
    set_clock_mode(true); // auto for testing rn
    load_program_into_mem(program);

    while (counter < MAX_INSTRUCTION_RUNS) {
        printf("\nInstruction: %d\n", counter); // debug
        while (cycle < 7) {

            const uint32_t control_state  = get_control_signals(cycle); // Generate signals
            const uint8_t  alu_signals    = control_state >> 8;         // Shift them for alu
            const uint8_t  memory_signals = control_state >> 14;        // Shift them for mem

            regs_read(control_state); // do read steps first, so the databus is ready to be written from
            mem_read_control(memory_signals); // TODO: note, databus ptr could be passed at beginning of sim to each module so it is not passed evey function call!

            regs_write(control_state); // do write steps after read, so they have the correct value from the databus
            mem_write_control(memory_signals);

            alu_control(alu_signals);

            // Debug line
            printf("Cycle: %d Control state:  0x%02X Databus: 0x%02X \n", cycle, control_state, databus);

            databus = 0; // Clear databus for next state
            cycle++;     // Clock tick
        }
        cycle = 0; // Clear cycle for next instruction
        counter++;
    }
    //do {
    /*printf(
        "======== MAIN MENU ========\n"
        "1: Start Computation\n"
        "2: Change Clock Settings\n"
        "3: Load Program Into Memory\n"
        "4: Help / User Manual\n"
        "0: Exit Simulator\n"
    );
    */
        //if (scanf("%d", &menu_choice) != 1 || menu_choice > 4 || menu_choice < 0) {
         //   printf("Invalid input\n");
        //}

/*
        switch(menu_choice) {
            case 1:
            break;
            case 2:
            break;
            case 3:
            break;
            case 4:
            break;
            default: menu_choice = 0;
        }
*/
  //} while (menu_choice != 0);
    return 0;
}
