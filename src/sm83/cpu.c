#include "cpu.h"
#include "registers.h"
#include "address_bus.h"
#include "../logger/logger.h"

bool cpu_halted = false;
bool halt_bug_active = false;
bool has_cb_prefix = false;
bool interrupt_triggered = false;
bool return_to_cb_instr = false;
registers_struct registers;

void sm83_reset() {
	// Initial register address values
	registers.AF = 0x01B0;
	registers.BC = 0x0013;
	registers.DE = 0x00D8;
	registers.HL = 0x014D;
	registers.SP = 0xFFFE;
	registers.PC = 0x0100;
}

bool is_cpu_halted() {
	return cpu_halted;
}

void set_cpu_halt_flag(bool halted) {
	cpu_halted = halted;
}

bool opcode_has_cb_prefix() {
	return has_cb_prefix;
}

void set_cb_prefix(bool has_prefix) {
	has_cb_prefix = has_prefix;
}

const sm83_instruction* sm83_fetch_cycle() {
	uint8_t opcode = address_bus_read(registers.PC);
	if(halt_bug_active) {
		increment_pc();
		halt_bug_active = false;
	}
	if(!interrupt_triggered) {
		if(opcode_has_cb_prefix()) {
			const sm83_instruction* cb_instruction_ptr = &cb_instruction_set[opcode];
			return cb_instruction_ptr;
		} else {
			const sm83_instruction* instruction_ptr = &instruction_set[opcode];
			return instruction_ptr;
		}
	} else {
		if(opcode_has_cb_prefix()) {
			set_cb_prefix(false);
			return_to_cb_instr = true;
		}
		const sm83_instruction* instruction_ptr = &instruction_set[opcode];
		interrupt_triggered = false;
		return instruction_ptr;
	}
}

bool sm83_execute_cycle(const sm83_instruction* instruction_ptr) {
	sm83_instruction instruction = *instruction_ptr;
	void* instruction_address = instruction.opcode_ptr;
	if(!instruction_address) {
		write_to_logger("Instruction %.2X at PC address %.4X (%s) points to a null pointer. \n", 
			3, instruction.opcode_address, registers.PC, instruction.opcode);
		return false;
	}
	else {
		if(instruction.no_of_uint8_args !=0 && instruction.no_of_uint16_args != 0) {
			if(instruction.no_of_uint8_args != 1 || instruction.no_of_uint16_args != 1) {
				write_to_logger("Incompatible number of arguments provided. Max is 1 8-bit arg and 1 16-bit arg, have %d and %d \n",
					3, instruction.no_of_uint8_args, instruction.no_of_uint16_args);
				return false;
			}
			((execute_sm83_instruction_uint8_one_arg_uint16_one_arg)instruction_address)(instruction.uint8_args[0], instruction.uint16_args[0]);
			return true;
		}

		else if(instruction.no_of_uint8_args != 0 && instruction.no_of_uint16_args == 0){
			uint8_t* func_args[sizeof(uint8_t*) * instruction.no_of_uint8_args];
			for(int i = 0; i < instruction.no_of_uint8_args; i++) {
				func_args[i] = instruction.uint8_args[i];
			}
			switch(instruction.no_of_uint8_args) {
				case 1:
					((execute_sm83_instruction_uint8_one_arg)instruction_address)(func_args[0]);
					return true;
					break;
				case 2:
					((execute_sm83_instruction_uint8_two_args)instruction_address)(func_args[0], func_args[1]);
					return true;
					break;
				default:
					write_to_logger("Incompatible number of arguments provided. Max is 2, have %d \n", 1, instruction.no_of_uint8_args);
					return false;
			}

		} else if(instruction.no_of_uint16_args != 0 && instruction.no_of_uint8_args == 0){
			uint16_t* func_args[sizeof(uint16_t*) * instruction.no_of_uint16_args];
			for(int i = 0; i < instruction.no_of_uint16_args; i++) {
				func_args[i] = instruction.uint16_args[i];
			}
			switch(instruction.no_of_uint16_args) {
				case 1:
					((execute_sm83_instruction_uint16_one_arg)instruction_address)(func_args[0]);
					return true;
					break;
				case 2:
					((execute_sm83_instruction_uint16_two_args)instruction_address)(func_args[0], func_args[1]);
					return true;
					break;
				default:
					write_to_logger("Incompatible number of arguments provided. Max is 2, have %d \n", 1, instruction.no_of_uint16_args);
					return false;
			}

		} else{
			((execute_sm83_instruction)instruction_address)();
			return true;
		}
	}
}

void dump_register_values(const sm83_instruction* instruction_ptr) {
	sm83_instruction instruction = *instruction_ptr;
	char* opcode = instruction.opcode;
	write_to_logger("AF: %.2X%.2X BC: %.2X%.2X DE: %.2X%.2X HL: %.2X%.2X SP: %.4X PC: %.4X Current instruction: %s (%.2X %.2X %.2X %.2X)\n", 
		15,
		registers.A, registers.F, registers.B, registers.C, 
		registers.D, registers.E, registers.H, registers.L, 
		registers.SP, registers.PC, opcode, 
		address_bus_read(registers.PC),
		address_bus_read(registers.PC + 1),
		address_bus_read(registers.PC + 2),
		address_bus_read(registers.PC + 3));
}
