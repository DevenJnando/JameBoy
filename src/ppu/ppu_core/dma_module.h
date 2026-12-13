#include <stdbool.h>
#include "../../sm83/address_bus.h"

#ifndef DMA_DESTINATION_ADDRESS
#define DMA_DESTINATION_ADDRESS 0xFE00
#endif
#ifndef OAM_MACHINE_CYCLES
#define OAM_MACHINE_CYCLES 160
#endif

extern bool dma_transfer_in_progress;
extern uint8_t current_oam_cycle;

void reset_dma_cycles();
void reset_source_address();
void reset_destination_address();
void start_dma_transfer(uint16_t source_address);
void single_byte_dma_copy();
