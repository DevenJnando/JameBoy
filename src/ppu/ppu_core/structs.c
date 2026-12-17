#include "structs.h"

oam_struct oam_builder(uint16_t* oam_index_ptr, uint8_t data_bus[]) {
	oam_struct oam_entry;
	if(*oam_index_ptr >= 0xFE00 && *oam_index_ptr <= 0xFE9C) {
		oam_entry.object_y = data_bus[*oam_index_ptr];
		*oam_index_ptr+=1;
		oam_entry.object_x = data_bus[*oam_index_ptr];
		*oam_index_ptr+=1;
		oam_entry.tile_index = data_bus[*oam_index_ptr];
		*oam_index_ptr+=1;
		oam_entry.object_attributes = data_bus[*oam_index_ptr];
	}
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

