#include "logger.h"
#include <stdarg.h>

bool enable_logging = false;
bool use_log_file = false;
bool use_terminal = true;
FILE* log_file_pointer = NULL;

void set_log_mode(bool enable) {
	enable_logging = enable;
}

void using_log_file(bool using_file) {
	use_log_file = using_file;
}

void using_terminal(bool using_term) {
	use_terminal = using_term;
}

void open_log_file() {
	log_file_pointer = fopen("./log.txt", "w");
	if(log_file_pointer == NULL) {
		log_file_pointer = fopen("./log.txt", "x+");
		if(log_file_pointer == NULL) {
			printf("Could not open log file...\n");
			exit(1);
		}
	}
}

void write_to_logger(char* format_str, int argc, ...) {
	if(!enable_logging) {
		return;
	}
	if(use_terminal) {
		va_list args;
		va_start(args, argc);
		vprintf(format_str, args);
		va_end(args);
	}
	if(use_log_file) {
		if(log_file_pointer != NULL) {
			va_list args;
			va_start(args, argc);
			vfprintf(log_file_pointer, format_str, args);
			va_end(args);
		} else {
			open_log_file();
		}
	}
}

void close_log_file() {
	if(log_file_pointer) {
		using_log_file(false);
		fclose(log_file_pointer);
		log_file_pointer = NULL;
	}
}
