#include <SDL3Start.h>
#include <stdio.h>
#include <stdlib.h>

#define SDL_MAIN_USE_CALLBACKS
#include <SDL3/SDL_main.h>

int window_width = 800, window_height = 450;

SDL_AppResult SDL_AppInit(void **appstate, int argc, char **argv) {
    if (!initialize_window(SDL_INIT_VIDEO, "Test Resizing", window_width, window_height)) {
        fprintf(stderr, "could not initialize window\n");
        return SDL_APP_FAILURE;
    }

    set_window_resizable(true);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
        case SDL_EVENT_WINDOW_RESIZED:
            resize_window();
            get_window_size(&window_width, &window_height);
            break;
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    SDL_Delay(10);

    clear_array_window(0);
    draw_rect_rgb(0, 0, window_width - 100, window_height - 100, C_WHITE);

    present_window();

    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    destroy_window();
}