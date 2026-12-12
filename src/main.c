#include "sm83/control.h"
#include "logger/logger.h"
#include <string.h>
#include <stdlib.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#define SDL_MAIN_HANDLED

int SDLCALL jameboy_run(int argc, char** argv);
void parse_args(int argc, char** argv);
graphics_context* init_core_graphics_controller(char* window_title, unsigned int width, unsigned int height);

int main(int argc, char* argv[]) {
	parse_args(argc, argv);
	return SDL_RunApp(argc, argv, jameboy_run, NULL);
}

int SDLCALL jameboy_run(int argc, char** argv) {
	if(!SDL_Init(SDL_INIT_VIDEO)) {
		write_to_logger("Failed to initialise SDL core video functions.", 0);
		return -1;
	}
	if(!init_core()) {
		write_to_logger("Failed to initialise JameBoy sm83 CPU core.", 0);
		return -1;
	}

	core_loop();
	shutdown_core();
	
	SDL_Quit();

	return 0;
}

void parse_args(int argc, char* argv[]) {
	for(int i = 1; i < argc; i++) {
		if(strcmp(argv[i], "-l") == 0) {
			set_log_mode(true);
		}
		if(strcmp(argv[i], "-f") == 0) {
			using_log_file(true);
		}
		if(strcmp(argv[i], "-ncmd") == 0) {
			using_terminal(false);
		}
	}
}