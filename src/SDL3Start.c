#include <SDL3Start.h>
#include <stdlib.h>

SDL_Window *window = NULL;
SDL_Renderer *renderer = NULL;
SDL_Texture *window_write_texture;
rgba *pixel_array = NULL;

int window_width;
int window_height;

bool resize_array_window(int width, int height) {
    rgba *new_array = realloc(pixel_array, sizeof(*pixel_array) * width * height);
    if (!new_array) {
        fprintf(stderr, "Could not create pixel array for transfer rendering\n");
        return false;
    }

    pixel_array = new_array;
    
    return true;
}

SDL_Texture *create_sdl_write_texture(int width, int height) {
    SDL_Texture *tex = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width, height
    );
    SDL_SetTextureScaleMode(tex, SDL_SCALEMODE_NEAREST);
    return tex;
}

bool initialize_array_window(void) {
    window_write_texture = create_sdl_write_texture(window_width, window_height);
    if (!window_write_texture) {
        fprintf(stderr, "Could not create window write texture for transfer rendering: %s\n", SDL_GetError());
        return false;
    }

    if (!resize_array_window(window_width, window_height)) {
        fprintf(stderr, "Could not create texture array for render buffer\n");
        return false;
    }

    return true;
}

void clear_array_window(Uint8 value) {
    SDL_memset(pixel_array, value, sizeof(*pixel_array) * window_width * window_height);
}

bool resize_window(void) {
    int new_width, new_height;
    get_window_size(&new_width, &new_height);

    // Don't resize in case this call was made mistakenly without any window resize
    if (new_width == window_width && new_height == window_height) {
        return true;
    }

    SDL_Texture *new_tex = create_sdl_write_texture(new_width, new_height);
    if (!new_tex) {
        fprintf(stderr, "could not create new SDL_Texture for window writing\n");
        return false;
    }

    if (!resize_array_window(new_width, new_height)) {
        fprintf(stderr, "could not resize pixel buffer\n");
        SDL_DestroyTexture(new_tex);
        return false;
    }

    SDL_DestroyTexture(window_write_texture);
    window_write_texture = new_tex;
    window_width = new_width;
    window_height = new_height;

    return true;
}

int initialize_window(SDL_InitFlags flags, const char *window_title, int width, int height) {
    window_width = width;
    window_height = height;

    if (!SDL_Init(flags)) {
        fprintf(stderr, "Error initializing SDL.\n");
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(window_title, window_width, window_height, SDL_WINDOW_HIGH_PIXEL_DENSITY, &window, &renderer)) {
        fprintf(stderr, "Error creating SDL Window.\n");
        return false;
    }

    return initialize_array_window();
}

void present_array_window(void) {
    int pitch;
    void *pixels;
    SDL_LockTexture(window_write_texture, NULL, &pixels, &pitch);

    for (size_t y = 0; y < window_height; y++) {
        SDL_memcpy(&((Uint8 *) pixels)[y * pitch], &pixel_array[y * window_width], window_width * sizeof(rgba));
    }

    SDL_UnlockTexture(window_write_texture);

    SDL_RenderTexture(renderer, window_write_texture, NULL, NULL);
}

void present_window(void) {
    present_array_window();
    SDL_RenderPresent(renderer);
}

void destroy_array_window(void) {
    SDL_DestroyTexture(window_write_texture);
    free(pixel_array);
}

void destroy_window(void) {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    destroy_array_window();
}

bool set_window_resizable(bool resizeable) {
    return SDL_SetWindowResizable(window, resizeable);
}

void get_window_size(int *width, int *height) {
    SDL_GetWindowSizeInPixels(window, width, height);
}

int max(int val1, int val2) {
    if (val1 > val2) return val1; else return val2;
}

int min(int val1, int val2) {
    if (val1 < val2) return val1; else return val2;
}

int bounds(int minVal, int val, int maxVal) {
    return max( min(val, maxVal), minVal );
}

rgb brighten(rgb color, int offset) {
    int new_r = color.r;
    int new_g = color.g;
    int new_b = color.b;
    new_r += offset; new_g += offset; new_b += offset;
    new_r = bounds(0, new_r, 255);
    new_g = bounds(0, new_g, 255);
    new_b = bounds(0, new_b, 255);
    return (rgb) {new_r, new_g, new_b};
}

void print_rgb(rgb color) {
    printf("(%d, %d, %d)", color.r, color.g, color.b);
}

void set_draw_color_rgb(rgb color) {
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255);
}

void clear_renderer(void) {
    set_draw_color_rgb(C_BLACK);
    SDL_RenderClear(renderer);
    clear_array_window(0);
}

void set_pixel(int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    float dec_a = a / 255.0f;
    rgba *pixel = pixel_array + (y * window_width) + x;
    pixel->r = (dec_a * r) + ((1 - dec_a) * pixel->r);
    pixel->g = (dec_a * g) + ((1 - dec_a) * pixel->g);
    pixel->b = (dec_a * b) + ((1 - dec_a) * pixel->b);
    pixel->a = 255;
}

void set_pixel_rgb(int x, int y, rgb color) {
    set_pixel(x, y, color.r, color.g, color.b, 255);
}

void set_pixel_rgba(int x, int y, rgba color) {
    set_pixel(x, y, color.r, color.g, color.b, color.a);
}

void draw_col_frgb(int x, float y, float height, rgb color) {
    int end_y = min(roundf(y + height), window_height);
    for (int row = max(0, roundf(y)); row < end_y; row++) {
        set_pixel_rgb(x, row, color);
    }
}

void draw_rect_to(int x, int y, int end_x, int end_y, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    end_x = min(end_x, window_width);
    end_y = min(end_y, window_height);
    for (int row = max(y, 0); row < end_y; row++) {
        for (int col = max(x, 0); col < end_x; col++) {
            set_pixel(col, row, r, g, b, a);
        }
    }
}

void draw_rect(int x, int y, int width, int height, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    draw_rect_to(x, y, x + width, y + height, r, g, b, a);
}

void draw_rect_rgb(int x, int y, int width, int height, rgb color) {
    draw_rect(x, y, width, height, color.r, color.g, color.b, 255);
}

void draw_rect_rgba(int x, int y, int width, int height, rgba color) {
    draw_rect(x, y, width, height, color.r, color.g, color.b, color.a);
}

void draw_rect_f(float x, float y, float width, float height, Uint8 r, Uint8 g, Uint8 b) {
    draw_rect_to(roundf(x), roundf(y), roundf(x + width), roundf(y + height), r, g, b, 255);
}

void draw_rect_frgb(float x, float y, float width, float height, rgb color) {
    draw_rect_f(x, y, width, height, color.r, color.g, color.b);
}

void draw_outline_to(int x, int y, int end_x, int end_y, Uint8 r, Uint8 g, Uint8 b, Uint8 a) {
    end_x = min(end_x, window_width - 1);
    end_y = min(end_y, window_height - 1);
    for (int border_row = max(y, 0); border_row < end_y; border_row++) {
        if (0 <= x && x < window_width)
            set_pixel(x, border_row, r, g, b, a);
        
        if (0 <= end_x - 1 && end_x - 1 < window_width)
            set_pixel(end_x - 1, border_row, r, g, b, a);
    }

    for (int border_col = max(x + 1, 0); border_col < end_x - 1; border_col++) {
        if (0 <= y && y < window_height)
            set_pixel(border_col, y, r, g, b, a);
        
        if (0 <= end_y - 1 && end_y - 1 < window_height)
            set_pixel(border_col, end_y - 1, r, g, b, a);
    }
}

void draw_rect_bordered_f(float x, float y, float width, float height, Uint8 fill_r, Uint8 fill_g, Uint8 fill_b, Uint8 border_r, Uint8 border_g, Uint8 border_b) {
    int row = roundf(y), end_row = roundf(y + height);
    int col = roundf(x), end_col = roundf(x + width);
    
    draw_outline_to(col, row, end_col, end_row, border_r, border_g, border_b, 255);
    draw_rect_to(col + 1, row + 1, end_col - 1, end_row - 1, fill_r, fill_g, fill_b, 255);
}

void draw_rect_bordered_frgb(float x, float y, float width, float height, rgb fill, rgb border) {
    draw_rect_bordered_f(x, y, width, height, fill.r, fill.g, fill.b, border.r, border.g, border.b);
}

void draw_point_f(float x, float y, float radius, Uint8 r, Uint8 g, Uint8 b) {
    draw_rect_bordered_f(x - radius, y - radius, radius * 2, radius * 2, r, g, b, 0, 0, 0);
}

void draw_point_frgb(float x, float y, float radius, rgb color) {
    draw_point_f(x, y, radius, color.r, color.g, color.b);
}

void draw_line_f(float x1, float y1, float x2, float y2, float weight, int count, Uint8 r, Uint8 g, Uint8 b) {
    float step_x = (x2 - x1) / (count - 1);
    float step_y = (y2 - y1) / (count - 1);
    x1 -= weight / 2;
    y1 -= weight / 2;
    for (int i = 0; i < count; i++) {
        draw_rect_f(x1, y1, weight, weight, r, g, b);
        x1 += step_x;
        y1 += step_y;
    }
}

void vertical_gradient(int x, int y, int width, int height, rgb top_color, rgb bottom_color) {
    float c_r = (float) (top_color.r - bottom_color.r) / -height;
    float c_g = (float) (top_color.g - bottom_color.g) / -height;
    float c_b = (float) (top_color.b - bottom_color.b) / -height;

    float grad_r = top_color.r;
    float grad_g = top_color.g;
    float grad_b = top_color.b;

    for (int i = 0; i < height; i++) {
        draw_rect_f(x, y + i, width, 1, round(grad_r), round(grad_g), round(grad_b));
        grad_r += c_r;
        grad_g += c_g;
        grad_b += c_b;
    }
}

rgb get_gradient_color_dist(rgb start, rgb end, int length, int dist) {
    float c_r = (float) (start.r - end.r) / -length;
    float c_g = (float) (start.g - end.g) / -length;
    float c_b = (float) (start.b - end.b) / -length;

    return (rgb) { roundf(start.r + (c_r * dist)), roundf(start.g + (c_g * dist)), roundf(start.b + (c_b * dist)) };
}

