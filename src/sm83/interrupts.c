#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "../utils/common.h"
#include "interrupts.h"
#include "control.h"
#include "cpu.h"
#include "operations.h"
#include "registers.h"
#include "address_bus.h"

bool master_interrupt = false;
uint8_t* interrupt_enable_register = &memory_map[IE_ADDRESS];
uint8_t* interrupt_flag_register = &memory_map[IF_ADDRESS];


void toggle_master_interrupt(bool enable) {
	if(enable) {
		master_interrupt = true;
	} else {
		master_interrupt = false;
	}
}

void set_interrupt_enable(uint8_t value_to_write) {
	*interrupt_enable_register = value_to_write;
}

void set_interrupt_flag(uint8_t value_to_write) {
	*interrupt_flag_register = value_to_write;
}

/*
	VBlank sets/unsets
*/

void set_vblank_enable() {
	*interrupt_enable_register = SET_BIT(*interrupt_enable_register, SET_VBLANK_FLAG_MASK);
}

void unset_vblank_enable() {
	*interrupt_enable_register = UNSET_BIT(*interrupt_enable_register, UNSET_VBLANK_FLAG_MASK);
}

void set_vblank_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, SET_VBLANK_FLAG_MASK);
}

void unset_vblank_flag() {
	*interrupt_flag_register = UNSET_BIT(*interrupt_flag_register, UNSET_VBLANK_FLAG_MASK);
}

/*
	STAT sets/unsets
*/

void set_stat_enable() {
	*interrupt_enable_register = SET_BIT(*interrupt_enable_register, SET_STAT_FLAG_MASK);
}

void unset_stat_enable() {
	*interrupt_enable_register = UNSET_BIT(*interrupt_enable_register, UNSET_STAT_FLAG_MASK);
}

void set_stat_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, SET_STAT_FLAG_MASK);
}

void unset_stat_flag() {
	*interrupt_flag_register = UNSET_BIT(*interrupt_flag_register, UNSET_STAT_FLAG_MASK);
}

/*
	Timer sets/unsets
*/

void set_timer_enable() {
	*interrupt_enable_register = SET_BIT(*interrupt_enable_register, SET_TIMER_FLAG_MASK);
}

void unset_timer_enable() {
	*interrupt_enable_register = UNSET_BIT(*interrupt_enable_register, UNSET_TIMER_FLAG_MASK);
}

void set_timer_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, SET_TIMER_FLAG_MASK);
}

void unset_timer_flag() {
	*interrupt_flag_register = UNSET_BIT(*interrupt_flag_register, UNSET_TIMER_FLAG_MASK);
}

/*
	Serial sets/unsets
*/

void set_serial_enable() {
	*interrupt_enable_register = SET_BIT(*interrupt_enable_register, SET_SERIAL_FLAG_MASK);
}

void unset_serial_enable() {
	*interrupt_enable_register = UNSET_BIT(*interrupt_enable_register, UNSET_SERIAL_FLAG_MASK);
}

void set_serial_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, SET_SERIAL_FLAG_MASK);
}

void unset_serial_flag() {
	*interrupt_flag_register = UNSET_BIT(*interrupt_flag_register, UNSET_SERIAL_FLAG_MASK);
}

/*
	Joypad sets/unsets
*/

void set_joypad_enable() {
	*interrupt_enable_register = SET_BIT(*interrupt_enable_register, SET_JOYPAD_FLAG_MASK);
}

void unset_joypad_enable() {
	*interrupt_enable_register = UNSET_BIT(*interrupt_enable_register, UNSET_JOYPAD_FLAG_MASK);
}

void set_joypad_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_enable_register, SET_JOYPAD_FLAG_MASK);
}

void unset_joypad_flag() {
	*interrupt_flag_register = UNSET_BIT(*interrupt_enable_register, UNSET_JOYPAD_FLAG_MASK);
}

/*
	Interrupt handlers + executive functions
*/

bool handle_interrupts() {
	if(((*interrupt_enable_register & *interrupt_flag_register) & 0x1F)!= 0) {
		if(is_cpu_halted()) {
			increment_clock_one_tick();
			set_cpu_halt_flag(false);
			return false;
		}
		if(master_interrupt) {
			bool vblank_enabled = IS_BIT_SET(*interrupt_enable_register, VBLANK_POSITION);
			bool vblank_flagged = IS_BIT_SET(*interrupt_flag_register, VBLANK_POSITION);

			bool stat_enabled = IS_BIT_SET(*interrupt_enable_register, STAT_POSITION);
			bool stat_flagged = IS_BIT_SET(*interrupt_flag_register, STAT_POSITION);

			bool timer_enabled = IS_BIT_SET(*interrupt_enable_register, TIMER_POSITION);
			bool timer_flagged = IS_BIT_SET(*interrupt_flag_register, TIMER_POSITION);

			bool serial_enabled = IS_BIT_SET(*interrupt_enable_register, SERIAL_POSITION);
			bool serial_flagged = IS_BIT_SET(*interrupt_flag_register, SERIAL_POSITION);

			bool joypad_enabled = IS_BIT_SET(*interrupt_enable_register, JOYPAD_POSITION);
			bool joypad_flagged = IS_BIT_SET(*interrupt_flag_register, JOYPAD_POSITION);

			if(vblank_enabled && vblank_flagged) {
				unset_vblank_flag();
				master_interrupt = false;
				execute_interrupt_jump(VBLANK_INTERRUPT_ADDRESS);
				return true;
			} else if(stat_enabled && stat_flagged) {
				unset_stat_flag();
				master_interrupt = false;
				execute_interrupt_jump(STAT_INTERRUPT_ADDRESS);
				return true;
			} else if(timer_enabled && timer_flagged) {
				unset_timer_flag();
				master_interrupt = false;
				execute_interrupt_jump(TIMER_INTERRUPT_ADDRESS);
				return true;
			} else if(serial_enabled && serial_flagged) {
				unset_serial_flag();
				master_interrupt = false;
				execute_interrupt_jump(SERIAL_INTERRUPT_ADDRESS);
				return true;
			} else if(joypad_enabled && joypad_flagged) {
				unset_joypad_flag();
				master_interrupt = false;
				execute_interrupt_jump(JOYPAD_INTERRUPT_ADDRESS);
				return true;
			} else {
				return false;
			}
		}
		return false;
	}
	return false;
}

void execute_interrupt_jump(uint16_t address) {
	increment_clock_one_tick();
	increment_clock_one_tick();

	uint8_t pc_hi = registers.PC >> 8;
	uint8_t pc_lo = registers.PC;

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_hi);

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_lo);

	increment_clock_one_tick();
	registers.PC = address;
}