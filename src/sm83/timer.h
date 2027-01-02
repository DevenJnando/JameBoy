#include <stdint.h>
#include <stdbool.h>

extern uint8_t* timer_div; // divider
extern uint8_t* timer_tima; // counter
extern uint8_t* timer_tma; // modulo (for handling overflows)
extern uint8_t* timer_tac; // control register
extern bool tima_overflow;
extern bool tma_overwrote_tima;

void init_timer();
uint16_t get_clock_value();
void advance_clock_timer(const uint8_t cycles);
void reset_timer();
bool check_for_falling_edge(const uint16_t old_value, const uint16_t new_value, const uint8_t selected_bit);
bool check_for_tima_increment(const uint16_t old_clock_value, bool disabled_this_cycle);
void increment_tima();
void toggle_tac(bool enable);
void set_tima_clock_frequency(const uint8_t clock_select);
void increment_clock_one_tick();
