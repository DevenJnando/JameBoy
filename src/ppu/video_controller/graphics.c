#include "../../logger/logger.h"
#include "graphics.h"

graphics_context* graphics_init(char* window_name, unsigned int width, unsigned int height) {
	graphics_context* gc = (graphics_context*)malloc(sizeof(graphics_context));
	if(!gc) {
		return NULL;
	}
	if(!SDL_CreateWindowAndRenderer(window_name, width, height, SDL_WINDOW_RESIZABLE, &gc->gcWindow, &gc->gcRenderer)){
		write_to_logger("Could not initialise graphics context. Failed to create SDL window and renderer.", 0);
		graphics_cleanup(gc);
		return NULL;
	}
	SDL_SetWindowMinimumSize(gc->gcWindow, LCD_SCREEN_WIDTH, LCD_SCREEN_HEIGHT);
	gc->gcTexture = SDL_CreateTexture(gc->gcRenderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_STREAMING, width, height);
	SDL_SetTextureScaleMode(gc->gcTexture, SDL_SCALEMODE_PIXELART);
	if(!gc->gcTexture) {
		write_to_logger("Could not initialise graphics context. Failed to create SDL Texture.", 0);
		graphics_cleanup(gc);
		return NULL;
	}
	return gc;
}

void graphics_format_renderer(graphics_context* gc, SDL_Color colour) {
	SDL_SetRenderDrawColor(gc->gcRenderer, colour.r, colour.g, colour.b, colour.a);
}

void graphics_clear(graphics_context* gc, SDL_Color colour) {
	graphics_format_renderer(gc, colour);
	SDL_RenderClear(gc->gcRenderer);
}

void graphics_update(graphics_context* gc) {
	SDL_RenderPresent(gc->gcRenderer);
}

void graphics_render(graphics_context* gc, unsigned int x_pos, unsigned int y_pos, SDL_Color colour) {
	graphics_format_renderer(gc, colour);
	SDL_RenderPoint(gc->gcRenderer, x_pos, y_pos);
}

void graphics_cleanup(graphics_context* gc) {
	SDL_DestroyTexture(gc->gcTexture);
	SDL_DestroyRenderer(gc->gcRenderer);
	SDL_DestroyWindow(gc->gcWindow);
	free(gc);
}

void poll_events(graphics_context* gc) {
	if(gc->event.type == SDL_EVENT_WINDOW_RESIZED) {
		printf("Resized: %dx%d\n", gc->event.window.data1, gc->event.window.data2);
		const SDL_Color BLACK_SCREEN = {0, 0, 0, 0};
		graphics_clear(gc, BLACK_SCREEN);
		graphics_update(gc);
	}
}