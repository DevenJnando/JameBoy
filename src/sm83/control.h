#include <stdint.h>
#include <stdbool.h>

extern uint32_t sm83_clock_counter;
extern bool shutdown_signal;

bool shutdown_signal_recieved();
void set_shutdown_signal(bool shutdown);
void request_ime();
void schedule_ime();
bool init_core();
void core_loop();
void shutdown_core();
void increment_clock_one_tick();