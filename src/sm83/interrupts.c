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

void set_vblank_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 1, VBLANK_POSITION);
}

void unset_vblank_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 0, VBLANK_POSITION);
}

/*
	STAT sets/unsets
*/

void set_stat_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 1, STAT_POSITION);
}

void unset_stat_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 0, STAT_POSITION);
}

/*
	Timer sets/unsets
*/

void set_timer_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 1, TIMER_POSITION);
}

void unset_timer_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 0, TIMER_POSITION);
}

/*
	Serial sets/unsets
*/

void set_serial_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 1, SERIAL_POSITION);
}

void unset_serial_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 0, SERIAL_POSITION);
}

/*
	Joypad sets/unsets
*/

void set_joypad_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 1, JOYPAD_POSITION);
}

void unset_joypad_flag() {
	*interrupt_flag_register = SET_BIT(*interrupt_flag_register, 0, JOYPAD_POSITION);
}

/*
	Interrupt handlers + executive functions
*/

bool post_fetch_interrupt() {
	if(((*interrupt_enable_register & *interrupt_flag_register) & 0x1F) != 0) {
		return true;
	} else {
		return false;
	}
}

bool handle_interrupts() {
	if(((*interrupt_enable_register & *interrupt_flag_register) & 0x1F) != 0) {
		if(is_cpu_halted()) {
			increment_clock_one_tick();
			set_cpu_halt_flag(false);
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
				//unset_vblank_flag();
				master_interrupt = false;
				execute_interrupt_jump(VBLANK_INTERRUPT_ADDRESS);
				return true;
			} else if(stat_enabled && stat_flagged) {
				//unset_stat_flag();
				master_interrupt = false;
				execute_interrupt_jump(STAT_INTERRUPT_ADDRESS);
				return true;
			} else if(timer_enabled && timer_flagged) {
				//unset_timer_flag();
				master_interrupt = false;
				execute_interrupt_jump(TIMER_INTERRUPT_ADDRESS);
				return true;
			} else if(serial_enabled && serial_flagged) {
				//unset_serial_flag();
				master_interrupt = false;
				execute_interrupt_jump(SERIAL_INTERRUPT_ADDRESS);
				return true;
			} else if(joypad_enabled && joypad_flagged) {
				//unset_joypad_flag();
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

	uint8_t pc_hi = registers.PC >> 8;
	uint8_t pc_lo = registers.PC;

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_hi);

	// After the high byte is pushed from the PC is pushed, there is a possibility that the SP points to the IE register, which may then be cleared.
	// In this scenario, any interrupt jump must be cancelled afterwards - weird hardware quirk.
	// We also have the re-check the flags, because the same thing can occur with the IF register.

	bool cancel_interrupt = false;

	if((*interrupt_enable_register & *interrupt_flag_register) & 0x1F == 0) {
		cancel_interrupt = true;
	} else {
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
			address = VBLANK_INTERRUPT_ADDRESS;
		} else if(stat_enabled && stat_flagged) {
			unset_stat_flag();
			address = STAT_INTERRUPT_ADDRESS;
		} else if(timer_enabled && timer_flagged) {
			unset_timer_flag();
			address = TIMER_INTERRUPT_ADDRESS;
		} else if(serial_enabled && serial_flagged) {
			unset_serial_flag();
			address = SERIAL_INTERRUPT_ADDRESS;
		} else if(joypad_enabled && joypad_flagged) {
			unset_joypad_flag();
			address = JOYPAD_INTERRUPT_ADDRESS;
		} else {
			cancel_interrupt = true;
		}
	}

	increment_clock_one_tick();
	decrement_sp();
	address_bus_write(registers.SP, pc_lo);

	increment_clock_one_tick();
	registers.PC = cancel_interrupt? 0x0000 : address;
}