#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#ifndef MAX_FIFO_LENGTH
#define MAX_FIFO_LENGTH 8
#endif
#ifndef MAX_FETCHER_LENGTH
#define MAX_FETCHER_LENGTH 8
#endif

typedef enum {
	BACKGROUND,
	WINDOW,
	SPRITE
} pixel_type;

typedef enum {
	WHITE,
	LIGHT_GRAY,
	DARK_GRAY,
	BLACK
} colour_value;

typedef struct {
	uint8_t initial_index;
	uint8_t object_y;
	uint8_t object_x;
	uint8_t tile_index;
	uint8_t object_attributes;
	bool rendered;
	bool drawn;
} oam_struct;

typedef struct {
	bool object_is_hidden;
	int16_t oam_initial_index;
	uint8_t x_coord;
} priority_struct;

typedef struct {
	uint8_t extra_dots;
} extra_dot_closure;

typedef struct {
	colour_value colour;
	bool using_alt_palette;
	//uint16_t sprite_priority; doesn't exist in DMG mode. Will implement later
	bool is_hidden;
} fifo_pixel;

typedef struct {
	fifo_pixel pixel_queue[MAX_FIFO_LENGTH];
	size_t head, tail, count;
} fifo_queue;

typedef struct {
	fifo_pixel pixel_queue[MAX_FETCHER_LENGTH];
	size_t head, tail, count;
} fetcher_queue;

typedef struct {
	uint16_t tile_index;
	uint8_t low_byte;
	uint8_t high_byte;
} fetcher_closure;

typedef struct {
	int obj_index;
} obj_index_closure;

typedef struct {
	bool has_triggered;
	bool has_completed;
	uint8_t penalty_term;
} obj_fetch_penalty_closure;

void init_queue(fifo_queue* queue);
bool fifo_enqueue(fifo_queue* queue, fifo_pixel pixel);
fifo_pixel* fifo_dequeue(fifo_queue* queue);
void clear_fifo_queue(fifo_queue* queue);

void init_fetcher(fetcher_queue* queue);
bool fetcher_enqueue(fetcher_queue* queue, fifo_pixel pixel);
fifo_pixel* fetcher_dequeue(fetcher_queue* queue);
void clear_fetcher_queue(fetcher_queue* queue);

void set_extra_dots(extra_dot_closure* closure, uint8_t extra_dots);
void extra_dot_countdown(extra_dot_closure* closure);

void set_tile_index(fetcher_closure* closure, uint16_t tile_index);
void set_tile_low_byte(fetcher_closure* closure, uint8_t low_byte);
void set_tile_high_byte(fetcher_closure* closure, uint8_t high_byte);
void clear_fetcher_closure(fetcher_closure* closure);

void set_obj_index(obj_index_closure* closure, int obj_index);
void set_penalty(obj_fetch_penalty_closure* closure, uint8_t penalty);
void penalty_triggered(obj_fetch_penalty_closure* closure, bool has_triggered);
void penalty_completed(obj_fetch_penalty_closure* closure, bool has_completed);

oam_struct oam_builder(uint8_t* oam_index, uint8_t data_bus[]);
