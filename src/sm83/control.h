#include <stdint.h>
#include <stdbool.h>
#include "../ppu/video_controller/graphics.h"

#ifndef DEBUG_PPU
#define DEBUG_PPU
#endif

extern uint32_t sm83_clock_counter;
extern bool shutdown_signal;
extern graphics_context* context;
extern graphics_context* debug_context;

bool shutdown_signal_recieved();
void set_shutdown_signal(bool shutdown);
void request_ime();
void schedule_ime();

bool init_core();
graphics_context* init_core_graphics_controller(char* window_title, unsigned int width, unsigned int height);

void core_loop();

void shutdown_core();

void increment_clock_one_tick();