#include "structs.h"
#include <stdio.h>
#include <string.h>

void init_queue(fifo_queue* queue) {
	queue->tail = 0;
	queue->head = 0;
	queue->count = 0;
}

bool fifo_enqueue(fifo_queue* queue, fifo_pixel pixel) {
	if(queue->count == MAX_FIFO_LENGTH) {
		return false; // queue full
	}
	queue->pixel_queue[queue->tail] = pixel;
	queue->tail = (queue->tail + 1) % MAX_FIFO_LENGTH;
	queue->count+=1;
	return true;
}

fifo_pixel* fifo_dequeue(fifo_queue* queue) {
	if(queue->count == 0) {
		return NULL; // queue empty
	}
	fifo_pixel* pixel = &queue->pixel_queue[queue->head];
	queue->head = (queue->head + 1) % MAX_FIFO_LENGTH;
	queue->count-=1;
	return pixel;
}

void clear_fifo_queue(fifo_queue* queue) {
	while(fifo_dequeue(queue) != NULL) {
		continue;
	}
	memset(queue->pixel_queue, 0, sizeof(queue->pixel_queue));
}

void init_fetcher(fetcher_queue* queue) {
	queue->tail = 0;
	queue->head = 0;
	queue->count = 0;
}

bool fetcher_enqueue(fetcher_queue* queue, fifo_pixel pixel) {
	if(queue->count == MAX_FETCHER_LENGTH) {
		return false; // queue full
	}
	queue->pixel_queue[queue->tail] = pixel;
	queue->tail = (queue->tail + 1) % MAX_FETCHER_LENGTH;
	queue->count+=1;
	return true;
}

fifo_pixel* fetcher_dequeue(fetcher_queue* queue) {
	if(queue->count == 0) {
		return NULL; // queue empty
	}
	fifo_pixel* pixel = &queue->pixel_queue[queue->head];
	queue->head = (queue->head + 1) % MAX_FETCHER_LENGTH;
	queue->count-=1;
	return pixel;
}

void clear_fetcher_queue(fetcher_queue* queue) {
	while(fetcher_dequeue(queue) != NULL) {
		continue;
	}
}

oam_struct oam_builder(uint8_t* oam_index, uint8_t data_bus[]) {
	oam_struct oam_entry = {0};
	uint16_t oam_prefix = 0xFE00;
	if(*oam_index >= 0x00 && *oam_index <= 0x9C) {
		oam_entry.initial_index = *oam_index;
		oam_entry.object_y = data_bus[oam_prefix + *oam_index];
		*oam_index+=1;
		oam_entry.object_x = data_bus[oam_prefix + *oam_index];
		*oam_index+=1;
		oam_entry.tile_index = data_bus[oam_prefix + *oam_index];
		*oam_index+=1;
		oam_entry.object_attributes = data_bus[oam_prefix + *oam_index];
		*oam_index+=1;
		oam_entry.rendered = false;
		oam_entry.drawn = false;
	}
	return oam_entry;
}

void set_extra_dots(extra_dot_closure* closure, uint8_t extra_dots) {
	closure->extra_dots = extra_dots;
}

void extra_dot_countdown(extra_dot_closure* closure) {
	closure->extra_dots--;
}

void set_tile_index(fetcher_closure* closure, uint16_t tile_index) {
	closure->tile_index = tile_index;
}

void set_tile_low_byte(fetcher_closure* closure, uint8_t low_byte) {
	closure->low_byte = low_byte;
}

void set_tile_high_byte(fetcher_closure* closure, uint8_t high_byte) {
	closure->high_byte = high_byte;
}

void clear_fetcher_closure(fetcher_closure* closure) {
	closure->tile_index = 0;
	closure->low_byte = 0;
	closure->high_byte = 0;
}

void set_obj_index(obj_index_closure* closure, int obj_index) {
	closure->obj_index = obj_index;
}

void set_penalty(obj_fetch_penalty_closure* closure, uint8_t penalty) {
	closure->penalty_term = penalty;
}

void penalty_triggered(obj_fetch_penalty_closure* closure, bool has_triggered) {
	closure->has_triggered = has_triggered;
}

void penalty_completed(obj_fetch_penalty_closure* closure, bool has_completed) {
	closure->has_completed = has_completed;
}