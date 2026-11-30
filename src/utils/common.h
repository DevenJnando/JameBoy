#define MAX_WIDTH 160
#define MAX_HEIGHT 144

#define IS_BIT_SET(value, position) ((value) & (1U << (position)))
#define SET_BIT(value, mask) ({uint8_t retvalue; retvalue = value | mask; retvalue;})
