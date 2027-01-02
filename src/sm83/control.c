#include <stdint.h>
#include <signal.h>
#include <unistd.h>
#include "control.h"
#include "cpu.h"
#include "interrupts.h"
#include "timer.h"
#include "../cartridge/cartridge.h"
#include "../ppu/ppu_core/ppu.h"
#include "../logger/logger.h"

volatile sig_atomic_t running = 1;
bool shutdown_signal = false;
graphics_context* context = NULL;
graphics_context* debug_context = NULL;

void sigint_handler(int sig) {
	(void)sig;
	running = 0;
}

bool shutdown_signal_received() {
	return shutdown_signal;
}

void set_shutdown_signal(bool shutdown) {
	shutdown_signal = shutdown;
}

bool init_core() {
	const char* default_rom_path = "../roms/Legend of Zelda, The - Link's Awakening (U) (V1.2) [!].gb";
	cartridge_loaded = load_cartridge_data(default_rom_path);

	if(!cartridge_loaded) {
		printf("No cartridge loaded. Cannot perform fetch cycle. \n");
		return false;
	}
	context = init_core_graphics_controller("JameBoy", LCD_SCREEN_WIDTH * SCALING_FACTOR, LCD_SCREEN_HEIGHT * SCALING_FACTOR);
	if(!context) {
		return false;
	}

#ifdef DEBUG_PPU
	debug_context = init_core_graphics_controller("JameBoy Debug", 512, 512);
	if(!debug_context) {
		return false;
	}
#endif

	sm83_reset();
	init_timer();
	init_ppu();
	print_cart_info();

	return true;
}

graphics_context* init_core_graphics_controller(char* window_title, unsigned int width, unsigned int height) {
	graphics_context* context = graphics_init(window_title, width, height);
	if(!context){
		write_to_logger("Failed to initialise SDL graphics video controller.", 0);
		return NULL;
	}
	const SDL_Color BLACK_SCREEN = {0, 0, 0, 0};
	graphics_clear(context, BLACK_SCREEN);
	graphics_update(context);
	return context;
}

void core_loop() {
	struct sigaction sa;
	sa.sa_handler = sigint_handler;
	sigemptyset(&sa.sa_mask);
	sa.sa_flags = 0;

	if(sigaction(SIGINT, &sa, NULL) == -1) {
		printf("Failed to register SIGINT sigaction \n");
		set_shutdown_signal(true);
	}

	// initial fetch
	int instruction_counter = 0;
	const sm83_instruction* instruction_ptr = sm83_fetch_cycle();
	while(!shutdown_signal_received() && running) {
		if(handle_interrupts()) {
			interrupt_triggered = true;
			instruction_ptr = sm83_fetch_cycle();
		}
		/*
		This is obscenely expensive...will have to see if it's feasible later, but for now commenting it out
		while(SDL_PollEvent(&context->event)) {
			poll_events(context);
		}
		*/
		if(enable_logging) {
			dump_register_values(instruction_ptr);
		}
		if(!is_cpu_halted()) {
			if(!sm83_execute_cycle(instruction_ptr)) {
				set_shutdown_signal(true);
			}
			instruction_counter+=1;
			instruction_ptr = sm83_fetch_cycle(); // fetch comes after execute to emulate the fetch/execute overlap of the sm83 chip
			increment_clock_one_tick();
		} else {
			increment_clock_one_tick();
		}
	}
	if(!running) {
		printf("Intercepted SIGINT. Exiting...\n");
	}
	
}

void shutdown_core() {
	graphics_cleanup(context);
	if(enable_logging) {	
		close_log_file();
		set_log_mode(false);
		graphics_cleanup(debug_context);
	}
}
