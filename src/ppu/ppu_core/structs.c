#include "structs.h"

oam_struct oam_builder(uint8_t object_y, uint8_t object_x, uint8_t tile_index, uint8_t object_attributes) {
	oam_struct oam_entry;
	oam_entry.object_y = object_y;
	oam_entry.object_x = object_x;
	oam_entry.tile_index = tile_index;
	oam_entry.object_attributes = object_attributes;
	return oam_entry;
}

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

