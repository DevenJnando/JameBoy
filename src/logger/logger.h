#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#ifndef MAX_BUFFER
#define MAX_BUFFER 4096
#endif

extern const char* log_file_name;
extern bool enable_logging;
extern bool use_log_file;
extern bool use_terminal;
extern FILE* log_file_pointer;

void set_log_mode(bool enable);
void using_log_file(bool using_file);
void using_terminal(bool using_term);
void open_log_file();
void write_to_logger(char* format_str, int argc, ...);
void close_log_file();