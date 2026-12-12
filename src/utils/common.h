#ifndef IS_BIT_SET
#define IS_BIT_SET(value, position) ((value) & (1U << (position)))
#endif
#ifndef SET_BIT
#define SET_BIT(value, mask) ({uint8_t ret_value; ret_value = value | mask; ret_value;})
#endif
#ifndef UNSET_BIT
#define UNSET_BIT(value, mask) ({uint8_t ret_value; ret_value = value & mask; ret_value;})
#endif
