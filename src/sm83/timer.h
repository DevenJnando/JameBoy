#include <stdint.h>
#include <stdbool.h>
#ifndef TAC_MODE_ENABLE_MASK
#define TAC_MODE_ENABLE_MASK (1 << 2)
#endif
#ifndef TAC_MODE_DISABLE_MASK
#define TAC_MODE_DISABLE_MASK (0 << 2)
#endif
#ifndef TAC_CLOCK_MODE_0_MASK
#define TAC_CLOCK_MODE_0_MASK ((0 << 0) | (0 << 1))
#endif
#ifndef TAC_CLOCK_MODE_1_MASK
#define TAC_CLOCK_MODE_1_MASK ((1 << 0) | (0 << 1))
#endif
#ifndef TAC_CLOCK_MODE_2_MASK
#define TAC_CLOCK_MODE_2_MASK ((0 << 0) | (1 << 1))
#endif
#ifndef TAC_CLOCK_MODE_3_MASK
#define TAC_CLOCK_MODE_3_MASK ((1 << 0) | (1 << 1))
#endif

extern uint8_t* timer_div; // divider
extern uint8_t* timer_tima; // counter
extern uint8_t* timer_tma; // modulo (for handling overflows)
extern uint8_t* timer_tac; // control register

void init_timer();
void advance_clock_timer(const uint8_t cycles);
void reset_timer();
bool check_for_falling_edge(const uint16_t old_value, const uint16_t new_value, const uint8_t selected_bit);
bool check_for_tima_increment(const uint16_t old_clock_value);
void increment_tima();
void toggle_tac(bool enable);
void set_tima_clock_frequency(const uint8_t clock_select);
void increment_clock_one_tick();
