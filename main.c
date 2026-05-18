#include <stdio.h>
#include <libdragon.h>

// ---------------------------------------------------------------------------
// menu options (stub)
// ---------------------------------------------------------------------------

static const char *menu_options[] = {
    "Test A",
    "Test B",
};
#define NUM_OPTIONS ((int)(sizeof(menu_options) / sizeof(menu_options[0])))

static int menu_selection = 0;
static int in_test        = 0;

// ---------------------------------------------------------------------------
// draw_menu
// Renders option list with a highlighted cursor on the selected entry.
// Yellow = selected, gray = unselected. B returns from any test.
// ---------------------------------------------------------------------------
static void draw_menu(surface_t *disp) {
    graphics_fill_screen(disp, 0);

    graphics_set_color(graphics_make_color(255, 255, 255, 255), 0);
    graphics_draw_text(disp, 20, 16, "N64 Test ROM");
    graphics_draw_text(disp, 20, 28, "------------");

    for (int i = 0; i < NUM_OPTIONS; i++) {
        // Selected entry in yellow; unselected in white.
        uint32_t color = (i == menu_selection)
            ? graphics_make_color(255, 255,   0, 255)
            : graphics_make_color(255, 255, 255, 255);
        graphics_set_color(color, 0);

        char line[48];
        snprintf(line, sizeof(line), "%s %s",
                 (i == menu_selection) ? ">" : " ",
                 menu_options[i]);
        graphics_draw_text(disp, 20, 56 + i * 16, line);
    }

    graphics_set_color(graphics_make_color(255, 255, 255, 255), 0);
    graphics_draw_text(disp, 20, 220, "DPAD: Select  A: Run");
}

// ---------------------------------------------------------------------------
// run_test (stub)
// ---------------------------------------------------------------------------
static void run_test(surface_t *disp) {
    graphics_fill_screen(disp, 0);

    graphics_set_color(graphics_make_color(255, 255, 255, 255), 0);
    char buf[48];
    snprintf(buf, sizeof(buf), "Running: %s", menu_options[menu_selection]);
    graphics_draw_text(disp, 20, 20, buf);
    graphics_draw_text(disp, 20, 220, "B: Back");
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------
int main(void) {
    display_init(RESOLUTION_320x240, DEPTH_16_BPP, 2, GAMMA_NONE, ANTIALIAS_RESAMPLE_FETCH_ALWAYS);
    joypad_init();
    timer_init();
    debug_init_usblog();

    while (1) {
        joypad_poll();
        joypad_buttons_t keys = joypad_get_buttons_pressed(JOYPAD_PORT_1);

        if (!in_test) {
            if (keys.d_up   && menu_selection > 0)               menu_selection--;
            if (keys.d_down && menu_selection < NUM_OPTIONS - 1)  menu_selection++;
            if (keys.a)                                           in_test = 1;
        } else {
            if (keys.b) in_test = 0;
        }

        surface_t *disp = display_get();

        if (!in_test)
            draw_menu(disp);
        else
            run_test(disp);

        display_show(disp);
    }

    return 0;
}
