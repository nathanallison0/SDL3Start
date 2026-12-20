#define TRUE 1
#define FALSE 0

#ifndef SDLStart_h
#define SDLStart_h

#include <stdio.h>
#include <SDL3/SDL.h>

#include <math.h>

#define PI ((float) M_PI)
#define PI_2 ((float) M_PI_2)
#define PI_4 ((float) M_PI_4)
#define rad_deg(radians) (radians * (180 / PI))
#define deg_rad(degrees) (degrees * (PI / 180))

// RGB colors
typedef struct rgb {
    Uint8 r;
    Uint8 g;
    Uint8 b;
} rgb;

typedef struct rgba {
    Uint8 r, g, b, a;
} rgba;

#define C_BLACK (rgb) {0, 0, 0}
#define C_WHITE (rgb) {255, 255, 255}
#define C_YELLOW (rgb) {255, 255, 0}
#define C_RED (rgb) {255, 0, 0}
#define C_PURPLE (rgb) {255, 0, 255}
#define C_BLUE (rgb) {0, 0, 255}
#define C_GREEN (rgb) {0, 255, 0}
#define C_ORANGE (rgb) {255, 127, 0}

#define A_BLACK (rgba) {0, 0, 0, 255}
#define A_WHITE (rgba) {255, 255, 255, 255}
#define A_YELLOW (rgba) {255, 255, 0, 255}
#define A_RED (rgba) {255, 0, 0, 255}
#define A_PURPLE (rgba) {255, 0, 255, 255}
#define A_BLUE (rgba) {0, 0, 255, 255}
#define A_GREEN (rgba) {0, 255, 0, 255}
#define A_ORANGE (rgba) {255, 127, 0, 255}

extern SDL_Window *window;
extern SDL_Renderer *renderer;

int initialize_window(SDL_InitFlags flags, const char *window_title, int window_width, int window_height);

void clear_array_window(Uint8 value);

void present_window(void);

void destroy_window(void);

bool set_window_resizable(bool resizeable);

bool resize_window(void);

void get_window_size(int *width, int *height);

// Utilities
int max(int val1, int val2);

int min(int val1, int val2);

int bounds(int minVal, int val, int maxVal);

// Colors
rgb brighten(rgb color, int offset);

void print_rgb(rgb color);

// Graphics
void set_draw_color_rgb(rgb color);

void clear_renderer(void);

void set_pixel(int x, int y, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

void set_pixel_rgb(int x, int y, rgb color);

void set_pixel_rgba(int x, int y, rgba color);

void draw_col_frgb(int x, float y, float height, rgb color);

void draw_rect_to(int x, int y, int end_x, int end_y, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

void draw_rect(int x, int y, int width, int height, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

void draw_rect_rgb(int x, int y, int width, int height, rgb color);

void draw_rect_rgba(int x, int y, int width, int height, rgba color);

void draw_rect_f(float x, float y, float width, float height, Uint8 r, Uint8 g, Uint8 b);

void draw_rect_frgb(float x, float y, float width, float height, rgb color);

void draw_outline_to(int x, int y, int end_x, int end_y, Uint8 r, Uint8 g, Uint8 b, Uint8 a);

void draw_rect_bordered_f(float x, float y, float width, float height, Uint8 fill_r, Uint8 fill_g, Uint8 fill_b, Uint8 border_r, Uint8 border_g, Uint8 border_b);

void draw_rect_bordered_frgb(float x, float y, float width, float height, rgb fill, rgb border);

void draw_point_f(float x, float y, float radius, Uint8 r, Uint8 g, Uint8 b);

void draw_point_frgb(float x, float y, float radius, rgb color);

void draw_line_f(float x1, float y1, float x2, float y2, float weight, int count, Uint8 r, Uint8 g, Uint8 b);

void vertical_gradient(int x, int y, int width, int height, rgb top_color, rgb bottom_color);

rgb get_gradient_color_dist(rgb start, rgb end, int length, int dist);

#endif