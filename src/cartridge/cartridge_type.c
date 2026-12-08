#include "cartridge_type.h"

cartridge_hardware_details get_cartridge_hardware_details(uint8_t cartridge_type_value) {
	cartridge_hardware_details details;
	switch(cartridge_type_value) {
		case 0x00:
			details.type = ROM_ONLY;
			details.type_name = "ROM Only";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x01:
			details.type = MBC1;
			details.type_name = "MBC1";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x02:
			details.type = MBC1;
			details.type_name = "MBC1 + RAM";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x03:
			details.type = MBC1;
			details.type_name = "MBC1 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x05:
			details.type = MBC2;
			details.type_name = "MBC2";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x06:
			details.type = MBC2;
			details.type_name = "MBC2 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x08:
			details.type = ROM_ONLY;
			details.type_name = "ROM + RAM";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x09:
			details.type = ROM_ONLY;
			details.type_name = "ROM + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x0B:
			details.type = MMM01;
			details.type_name = "MMM01";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x0C:
			details.type = MMM01;
			details.type_name = "MMM01 + RAM";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x0D:
			details.type = MMM01;
			details.type_name = "MMM01 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x0F:
			details.type = MBC3;
			details.type_name = "MBC3 + Timer + Battery";
			details.ram = false;
			details.battery = true;
			details.timer = true;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x10:
			details.type = MBC3;
			details.type_name = "MBC3 + RAM + Timer + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = true;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x11:
			details.type = MBC3;
			details.type_name = "MBC3";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x12:
			details.type = MBC3;
			details.type_name = "MBC3 + RAM";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x13:
			details.type = MBC3;
			details.type_name = "MBC3 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x19:
			details.type = MBC5;
			details.type_name = "MBC5";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x1A:
			details.type = MBC5;
			details.type_name = "MBC5 + RAM";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x1B:
			details.type = MBC5;
			details.type_name = "MBC5 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x1C:
			details.type = MBC5;
			details.type_name = "MBC5 + Rumble";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = true;
			details.accelerometer = false;
			break;
		case 0x1D:
			details.type = MBC5;
			details.type_name = "MBC5 + RAM + Rumble";
			details.ram = true;
			details.battery = false;
			details.timer = false;
			details.rumble = true;
			details.accelerometer = false;
			break;
		case 0x1E:
			details.type = MBC5;
			details.type_name = "MBC5 + RAM + Battery + Rumble";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = true;
			details.accelerometer = false;
			break;
		case 0x20:
			details.type = MBC6;
			details.type_name = "MBC6 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0x22:
			details.type = MBC7;
			details.type_name = "MBC7 + RAM + Battery + accelerometer";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = true;
			break;
		case 0xFC:
			details.type = POCKET_CAMERA;
			details.type_name = "Pocket camera";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0xFD:
			details.type = BANDAI_TAMA5;
			details.type_name = "BANDAI TAMA5";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0xFE:
			details.type = HuC3;
			details.type_name = "HuC3";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		case 0xFF:
			details.type = HuC1;
			details.type_name = "HuC1 + RAM + Battery";
			details.ram = true;
			details.battery = true;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
		default:
			details.type = UNUSED;
			details.type_name = "Unused";
			details.ram = false;
			details.battery = false;
			details.timer = false;
			details.rumble = false;
			details.accelerometer = false;
			break;
	}
	return details;
}
