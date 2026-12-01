#include <stdio.h>
#include <stdlib.h>
#include "../utils/common.h"
#include "timer.h"
#include "address_bus.h"

uint16_t sm83_system_clock = 0x0000;
uint8_t interrupt_delay = 0x00;

uint8_t* timer_div = &memory_map[DIV_ADDRESS];
uint8_t* timer_tima = &memory_map[TIMA_ADDRESS];
uint8_t* timer_tma = &memory_map[TMA_ADDRESS];
uint8_t* timer_tac = &memory_map[TAC_ADDRESS];

void init_timer() {
	sm83_system_clock = 0xABCC;
	*timer_div = 0xAB;
	*timer_tima = 0x00;
	*timer_tma = 0x00;
	*timer_tac = 0x00;
}

void advance_clock_timer(const uint8_t cycles) {
	//TODO: Implement interrupt and halt behaviour.
	const uint16_t old_clock_value = sm83_system_clock;
	for(uint8_t i = 0; i < cycles; i++) {
		sm83_system_clock+=1;
	}
	if(check_for_tima_increment(old_clock_value)) {
		increment_tima();
	}
	*timer_div = sm83_system_clock >> 8;
}

void reset_timer() {
	const uint16_t old_clock_value = sm83_system_clock;
	sm83_system_clock = 0x0000;
	if(check_for_tima_increment(old_clock_value)) {
		increment_tima();
	}
	*timer_div = sm83_system_clock >> 8;
}

bool check_for_falling_edge(const uint16_t old_value, const uint16_t new_value, const uint8_t selected_bit) {
	bool selected_bit_was_set = IS_BIT_SET(old_value, selected_bit);
	bool selected_bit_is_set = IS_BIT_SET(new_value, selected_bit);
	if(selected_bit_was_set && !selected_bit_is_set) {
		return true;
	} else {
		return false;
	}
}

bool check_for_tima_increment(const uint16_t old_clock_value) {
	bool tac_enabled = IS_BIT_SET(*timer_tac, 2);
	if(tac_enabled) {
		uint8_t selected_bit;
		uint8_t selected_clock = *timer_tac & 0x03;
		switch(selected_clock) {
			case 0:
				selected_bit = 9;
				break;
			case 1:
				selected_bit = 3;
				break;
			case 2:
				selected_bit = 5;
				break;
			case 3:
				selected_bit = 7;
				break;
			default:
				printf("Invalid tac bit (%d) provided. Available bits are 0-3. \n", selected_clock);
				exit(1);
		}
		if(check_for_falling_edge(old_clock_value, sm83_system_clock, selected_bit)) {
			return true;
		}
		return false;
	}
	return false;
}

void increment_tima() {
	if(*timer_tima == 0xFF) {
		*timer_tima+=1;
		//TODO: Implement interrupt T-cycle lag. Should tick for 4 T-cycles before setting tima as the tma value. An interrupt is triggered after this.
		*timer_tima = *timer_tma;
	} else {
		*timer_tima+=1;
	}
}

void toggle_tac(bool enable) {
	if(enable) {
		*timer_tac = SET_BIT(*timer_tac, TAC_MODE_ENABLE_MASK);
	} else {
		*timer_tac = SET_BIT(*timer_tac, TAC_MODE_DISABLE_MASK);
	}
}

void set_tima_clock_frequency(const uint8_t clock_select) {
	switch(clock_select) {
		case 0:
			*timer_tac = SET_BIT(*timer_tac, TAC_CLOCK_MODE_0_MASK);
			break;
		case 1:
			*timer_tac = SET_BIT(*timer_tac, TAC_CLOCK_MODE_1_MASK);
			break;
		case 2:
			*timer_tac = SET_BIT(*timer_tac, TAC_CLOCK_MODE_2_MASK);
			break;
		case 3:
			*timer_tac = SET_BIT(*timer_tac, TAC_CLOCK_MODE_3_MASK);
			break;
		default:
			printf("Invalid tac bit (%d) selected. Available bits are 0-3. \n", clock_select);
			exit(1);
	}
}