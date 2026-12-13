#include "dma_module.h"
#include "../../logger/logger.h"
#include "../video_controller/viewport.h"

bool dma_transfer_in_progress = false;
uint8_t current_oam_cycle = 0;
uint16_t current_source = 0x0000;
uint16_t current_dest = 0x0000;

void reset_dma_cycles() {
	current_oam_cycle = 0;
}

void reset_source_address() {
	current_source = 0x0000;
}

void reset_destination_address() {
	current_dest = 0x0000;
}

void start_dma_transfer(uint16_t source_address) {
	*(viewport_registers_ptr->dma_transfer) = (uint8_t) source_address;
	current_source = source_address;
	current_dest = DMA_DESTINATION_ADDRESS;
	reset_dma_cycles();
	dma_transfer_in_progress = true;
}

void single_byte_dma_copy() {
	if(current_source != 0x0000 && current_dest != 0x0000) {
		if(current_oam_cycle < OAM_MACHINE_CYCLES) {
			direct_copy(current_source, current_dest);
			current_source+=1;
			current_dest+=1;
			current_oam_cycle+=1;
		} else {
			dma_transfer_in_progress = false;
			reset_dma_cycles();
			reset_source_address();
			reset_destination_address();
		}
	} else {
		write_to_logger("DMA transfer memory corruption: both source and destination address point to 0x0000. \n", 0);
	}
}


