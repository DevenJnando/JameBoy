#include <SDL3/SDL.h>
#ifndef LCD_SCREEN_WIDTH
#define LCD_SCREEN_WIDTH 160
#endif
#ifndef LCD_SCREEN_HEIGHT
#define LCD_SCREEN_HEIGHT 144
#endif
#ifndef SCALING_FACTOR
#define SCALING_FACTOR 5
#endif

typedef struct {
	SDL_Window* gcWindow;
	SDL_Event event;
	SDL_Renderer* gcRenderer;
	SDL_Texture* gcTexture;
} graphics_context;

graphics_context* graphics_init(char* window_name, unsigned int width, unsigned int height);
void graphics_format_renderer(graphics_context* gc, SDL_Color colour);
void graphics_clear(graphics_context* gc, SDL_Color colour);
void graphics_update(graphics_context* gc);
void graphics_render(graphics_context* gc, unsigned int x_pos, unsigned int y_pos, SDL_Color colour);
void graphics_cleanup(graphics_context* gc);
void poll_events(graphics_context* gc);
