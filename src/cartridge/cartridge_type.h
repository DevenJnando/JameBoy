#include <stdint.h>
#include <stdbool.h>

typedef enum {
	ROM_ONLY,
	MBC1,
	MBC2,
	MBC3,
	MBC5,
	MBC6,
	MBC7,
	MMM01,
	POCKET_CAMERA,
	BANDAI_TAMA5,
	HuC1,
	HuC3,
	UNUSED
} cartridge_types;

typedef struct {
	cartridge_types type;
	char* type_name;
	bool ram;
	bool battery;
	bool timer;
	bool rumble;
	bool accelerometer;
} cartridge_hardware_details;

cartridge_hardware_details get_cartridge_hardware_details(uint8_t cartridge_type_value);



