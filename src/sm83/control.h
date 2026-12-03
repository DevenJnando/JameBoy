#include <stdint.h>
#include <stdbool.h>

extern uint32_t sm83_clock_counter;
extern bool shutdown_signal;

bool shutdown_signal_recieved();
bool init_core();
void core_loop();
void shutdown_core();
void set_shutdown_signal(bool shutdown);
void increment_clock_one_tick();