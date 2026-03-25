#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_TITLE "Raycaster"
#define SCALE_FACTOR 6
#define WINDOW_WIDTH 160 * SCALE_FACTOR
#define WINDOW_HEIGHT 144 * SCALE_FACTOR
#define APP_VERSION "0.1"

enum AppState {
	APP_RUNNING,
	APP_QUIT,
};

struct RaycasterApp {
	SDL_Window   *window;
	SDL_Renderer *renderer;
	SDL_Texture  *screen_texture;
	SDL_Event    event;
	enum AppState state;
};

bool app_setup(struct RaycasterApp *app) {
	app->state = APP_RUNNING;
	SDL_SetAppMetadata(WINDOW_TITLE, APP_VERSION, NULL);

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		fprintf(stderr, "Error initializing SDL3: %s\n", SDL_GetError());
		return false;
	}

	app->window = SDL_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
	if (!app->window) {
		fprintf(stderr, "Error creating Window: %s\n", SDL_GetError());
		return false;
	}

	app->renderer = SDL_CreateRenderer(app->window, NULL);
	if (!app->renderer) {
		fprintf(stderr, "Error creating Renderer: %s\n", SDL_GetError());
		return false;
	}

	if (!SDL_SetRenderVSync(app->renderer, 1)) {
		fprintf(stderr, "Error failed to set vsync: %s\n", SDL_GetError());
		return false;
	}

	app->screen_texture = SDL_CreateTexture(app->renderer,
						SDL_PIXELFORMAT_RGBA8888,
						SDL_TEXTUREACCESS_STREAMING,
						160, 144);
	SDL_SetTextureScaleMode(app->screen_texture, SDL_SCALEMODE_NEAREST);

	if (!app->screen_texture) {
		fprintf(stderr, "Error creating screen texture: %s\n", SDL_GetError());
		return false;
	}

	return true;
}

void app_cleanup(struct RaycasterApp *app) {
	printf("Cleaning up!\n");

	SDL_DestroyTexture(app->screen_texture);
	SDL_DestroyRenderer(app->renderer);
	SDL_DestroyWindow(app->window);
	SDL_Quit();
}

void handle_keypress(struct RaycasterApp *app, SDL_Scancode scancode, bool is_pressed) {
	switch (scancode) {

	case SDL_SCANCODE_Q: app->state = APP_QUIT; break;

	case SDL_SCANCODE_W: break;
	case SDL_SCANCODE_A: break;
	case SDL_SCANCODE_S: break;
	case SDL_SCANCODE_D: break;

	case SDL_SCANCODE_UP:    break;
	case SDL_SCANCODE_LEFT:  break;
	case SDL_SCANCODE_RIGHT: break;
	case SDL_SCANCODE_DOWN:  break;

	default: return;
	}
}

void handle_events(struct RaycasterApp *app) {
	while (SDL_PollEvent(&app->event)) {
		switch (app->event.type) {

		case SDL_EVENT_QUIT:
			app->state = APP_QUIT;
			break;
		case SDL_EVENT_KEY_DOWN:
			handle_keypress(app, app->event.key.scancode, true);
			break;
		case SDL_EVENT_KEY_UP:
			handle_keypress(app, app->event.key.scancode, false);
			break;
		default:
			break;
		}
	}
}

int main(int argc, char *argv[]) {
	struct RaycasterApp app = { 0 };
	app_setup(&app);

	while (app.state != APP_QUIT) {
		handle_events(&app);
		SDL_SetRenderDrawColor(app.renderer, 0, 0, 0, 255);
		SDL_RenderClear(app.renderer);
		SDL_RenderPresent(app.renderer);
	}

	app_cleanup(&app);
	return 0;
}
