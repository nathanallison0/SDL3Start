#include <SDL3Start.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    if (!initialize_window(SDL_INIT_VIDEO, "Test Resizing", 800, 450)) {
        fprintf(stderr, "could not initialize window\n");
    }

    set_window_resizable(true);

    int window_width = 800, window_height = 450;

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
                case SDL_EVENT_WINDOW_RESIZED:
                    resize_window();
                    get_window_size(&window_width, &window_height);
                    break;
            }
        }

        SDL_Delay(10);

        clear_array_window(0);
        draw_rect_rgb(0, 0, window_width - 100, window_height - 100, C_WHITE);

        present_window();
    }
}