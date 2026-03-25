#include <SDL3/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_TITLE "Raycaster"
#define WINDOW_WIDTH  1280
#define WINDOW_HEIGHT 720
#define APP_VERSION "0.1"
#define MAX_WALLS 10

enum AppState {
	APP_RUNNING,
	APP_QUIT,
};

struct KeyState {
	bool up;
	bool down;
	bool left;
	bool right;
};

struct Player {
	float pos_x;
	float pos_y;
	float radius;
	float angle;
};

struct Wall {
	float x1;
	float y1;
	float x2;
	float y2;
};

struct RaycasterApp {
	SDL_Window   *window;
	SDL_Renderer *renderer;
	SDL_Texture  *screen_texture;
	SDL_Event     event;
	enum AppState state;
	struct Player player;
	struct KeyState keys;
	struct Wall   walls[10];
	int wall_num;
};

void app_add_wall(struct RaycasterApp *app, float x1, float y1, float x2, float y2) {
	if (app->wall_num >= MAX_WALLS) {
		printf("Can't add any more walls!\n");
		return;
	}

	app->walls[app->wall_num].x1 = x1;
	app->walls[app->wall_num].y1 = y1;
	app->walls[app->wall_num].x2 = x2;
	app->walls[app->wall_num].y2 = y2;
	app->wall_num++;
}

bool app_setup(struct RaycasterApp *app) {
	app->state = APP_RUNNING;
	app->player.pos_x  = 0.5;
	app->player.pos_y  = 0.5;
	app->player.radius = 10;
	app->player.angle  = 0;
	app->wall_num = 0;

	app_add_wall(app, 0.1, 0.1, 0.1, 0.8);
	app_add_wall(app, 0.1, 0.8, 0.9, 0.9);
	app_add_wall(app, 0.9, 0.9, 0.8, 0.8);
	app_add_wall(app, 0.8, 0.8, 0.8, 0.1);
	app_add_wall(app, 0.8, 0.1, 0.1, 0.1);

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
						WINDOW_WIDTH, WINDOW_HEIGHT);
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

void app_render_player(struct RaycasterApp *app) {
	struct Player p = app->player;
	int pos_x = p.pos_x * WINDOW_WIDTH - (p.radius / 2.0);
	int pos_y = p.pos_y * WINDOW_HEIGHT - (p.radius / 2.0);
        SDL_FRect rect = { pos_x, pos_y, p.radius, p.radius };
        SDL_SetRenderDrawColor(app->renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(app->renderer, &rect);
}

void app_render_walls(struct RaycasterApp *app) {
	for (int i = 0; i < app->wall_num; i++) {
		SDL_RenderLine(
			app->renderer,
			app->walls[i].x1 * WINDOW_WIDTH,
			app->walls[i].y1 * WINDOW_HEIGHT,
			app->walls[i].x2 * WINDOW_WIDTH,
			app->walls[i].y2 * WINDOW_HEIGHT
			);
	}
}

void app_render(struct RaycasterApp *app) {
	SDL_SetRenderDrawColor(app->renderer, 0, 0, 0, 255);
	SDL_RenderClear(app->renderer);
	app_render_player(app);
	app_render_walls(app);
	SDL_RenderPresent(app->renderer);
}

void app_update(struct RaycasterApp *app) {
	float speed_x = 5.0 / WINDOW_WIDTH;
	float speed_y = 5.0 / WINDOW_HEIGHT;
	if (app->keys.up)    app->player.pos_y -= speed_y;
	if (app->keys.down)  app->player.pos_y += speed_y;
	if (app->keys.left)  app->player.pos_x -= speed_x;
	if (app->keys.right) app->player.pos_x += speed_x;
}

void handle_keypress(struct RaycasterApp *app, SDL_Scancode scancode, bool is_pressed) {
	switch (scancode) {

	case SDL_SCANCODE_Q:
		app->state = APP_QUIT;
		break;

	case SDL_SCANCODE_W:
	case SDL_SCANCODE_UP:
		app->keys.up = is_pressed;
		break;

	case SDL_SCANCODE_A:
	case SDL_SCANCODE_LEFT:
		app->keys.left = is_pressed;
		break;

	case SDL_SCANCODE_S:
	case SDL_SCANCODE_DOWN:
		app->keys.down = is_pressed;
		break;

	case SDL_SCANCODE_D:
	case SDL_SCANCODE_RIGHT:
		app->keys.right = is_pressed;
		break;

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
		app_update(&app);
		app_render(&app);
	}

	app_cleanup(&app);
	return 0;
}
