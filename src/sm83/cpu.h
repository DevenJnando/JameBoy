#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "instr.h"

extern bool cpu_halted;
extern bool halt_bug_active;
extern bool has_cb_prefix;
extern bool interrupt_triggered;
extern bool return_to_cb_instr;

const sm83_instruction* sm83_fetch_cycle();
bool sm83_execute_cycle(const sm83_instruction* instruction_ptr);
bool is_cpu_halted();
void set_cpu_halt_flag(bool halted);
bool opcode_has_cb_prefix();
void set_cb_prefix(bool has_prefix);
void sm83_reset();
void increment_pc();
void dump_register_values();

typedef void (*execute_sm83_instruction)();
typedef void (*execute_sm83_instruction_uint8_one_arg_uint16_one_arg)(uint8_t* arg1, uint16_t* arg2);
typedef void (*execute_sm83_instruction_uint8_one_arg)(uint8_t* arg1);
typedef void (*execute_sm83_instruction_uint8_two_args)(uint8_t* arg1, uint8_t* arg2);
typedef void (*execute_sm83_instruction_uint16_one_arg)(uint16_t* arg1);
typedef void (*execute_sm83_instruction_uint16_two_args)(uint16_t* arg1, uint16_t* arg2);