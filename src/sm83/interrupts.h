#include <stdint.h>
#include <stdbool.h>

// Addresses
#ifndef VBLANK_INTERRUPT_ADDRESS
#define VBLANK_INTERRUPT_ADDRESS 0x0040
#endif
#ifndef STAT_INTERRUPT_ADDRESS
#define STAT_INTERRUPT_ADDRESS 0x0048
#endif
#ifndef TIMER_INTERRUPT_ADDRESS
#define TIMER_INTERRUPT_ADDRESS 0x0050
#endif
#ifndef SERIAL_INTERRUPT_ADDRESS
#define SERIAL_INTERRUPT_ADDRESS 0x0058
#endif
#ifndef JOYPAD_INTERRUPT_ADDRESS
#define JOYPAD_INTERRUPT_ADDRESS 0x0060
#endif

// Positions
#ifndef VBLANK_POSITION
#define VBLANK_POSITION 0
#endif
#ifndef STAT_POSITION
#define STAT_POSITION 1
#endif
#ifndef TIMER_POSITION
#define TIMER_POSITION 2
#endif
#ifndef SERIAL_POSITION
#define SERIAL_POSITION 3
#endif
#ifndef JOYPAD_POSITION
#define JOYPAD_POSITION 4
#endif

extern bool master_interrupt;
extern uint8_t* interrupt_enable_register;
extern uint8_t* interrupt_flag_register;

/*
	Master interrupt toggle
*/
void toggle_master_interrupt(bool enable);
/*
	Set/unset interrupt enable/flag by value (direct reference)
*/
void set_interrupt_enable(uint8_t value_to_write);
void set_interrupt_flag(uint8_t value_to_write);
/*
	Set/unset vblank flag by bit value (event trigger)
*/
void set_vblank_flag();
void unset_vblank_flag();
/*
	Set/unset stat flag by bit value (event trigger)
*/
void set_stat_flag();
void unset_stat_flag();
/*
	Set/unset timer flag by bit value (event trigger)
*/
void set_timer_flag();
void unset_timer_flag();
/*
	Set/unset serial flag by bit value (event trigger)
*/
void set_serial_flag();
void unset_serial_flag();
/*
	Set/unset joypad flag by bit value (event trigger)
*/
void set_joypad_flag();
void unset_joypad_flag();

bool post_fetch_interrupt();

bool handle_interrupts();
void execute_interrupt_jump(uint16_t address);