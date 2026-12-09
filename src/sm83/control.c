#include <stdint.h>
#include <signal.h>
#include <unistd.h>
#include "control.h"
#include "interrupts.h"
#include "timer.h"
#include "../cartridge/cartridge.h"
#include "cpu.h"
#include "../logger/logger.h"

volatile sig_atomic_t running = 1;
bool shutdown_signal = false;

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
	const char* default_rom_path = "../roms/test_roms/cpu_instrs/individual/11-op a,(hl).gb";
	cartridge_loaded = load_cartridge_data(default_rom_path);

	if(!cartridge_loaded) {
		printf("No cartridge loaded. Cannot perform fetch cycle. \n");
		return false;
	}

	sm83_reset();
	init_timer();
	print_cart_info();
	return true;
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
			instruction_ptr = sm83_fetch_cycle();
		}
		if(enable_logging) {
			dump_register_values(instruction_ptr);
		}
		if(!is_cpu_halted()) {
			if(!sm83_execute_cycle(instruction_ptr)) {
				set_shutdown_signal(true);
			}
			instruction_counter+=1;
			instruction_ptr = sm83_fetch_cycle(); // fetch comes after execute to emulate the fetch/execute overlap of the sm83 chip
		} else {
			increment_clock_one_tick();
		}
	}
	if(!running) {
		printf("Intercepted SIGINT. Exiting...\n");
	}
	
}

void shutdown_core() {
	if(enable_logging) {	
		close_log_file();
		set_log_mode(false);
	}
}
