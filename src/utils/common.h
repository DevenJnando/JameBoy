#ifndef IS_BIT_SET
#define IS_BIT_SET(value, position) ((value) & (1U << (position)))
#endif
#ifndef SET_BIT
#define SET_BIT(entity, value, position) ({uint8_t ret_value; ret_value = (entity ^= (-value ^ entity) & (1U << position)); ret_value;})
#endif
