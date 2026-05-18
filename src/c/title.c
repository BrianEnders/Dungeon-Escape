#include "pebble.h"
#include "title.h"
#include "bitfont.h"
#include "player.h"
#include "map.h"
#include "event.h"
#include "encounter.h"
#include "save.h"
#include "renderer.h"

#define TITLE_VIEW_X       3
#define TITLE_VIEW_Y       2
#define TITLE_VIEW_FACING  FACING_NORTH

// ---- State --------------------------------------------------------------
typedef enum {
    TITLE_ITEM_CONTINUE  = 0,
    TITLE_ITEM_NEW_GAME  = 1,
} TitleItem;

static bool   s_active      = true;
static int    s_selected    = 0;
static bool   s_has_save    = false;
static Layer *s_canvas_ref  = NULL;

// menu items — dynamic based on save existence
#define MAX_MENU_ITEMS 2
static const char *s_menu_items[MAX_MENU_ITEMS];
static int         s_menu_count = 0;

static void build_menu(void) {
    s_menu_count = 0;
    if (s_has_save) {
        s_menu_items[s_menu_count++] = "CONTINUE";
    }
    s_menu_items[s_menu_count++] = "NEW GAME";
    // clamp selection
    if (s_selected >= s_menu_count) s_selected = 0;
}

// ---- Public API ---------------------------------------------------------
void title_init(Layer *canvas, GBitmap *fb_ref) {
    s_canvas_ref = canvas;
    s_active     = true;
    s_selected   = 0;
    // check if a save exists
    s_has_save   = save_exists();
    build_menu();
}

bool title_is_active(void) {
    return s_active;
}

void title_input_up(void) {
    if (!s_active) return;
    if (s_selected > 0) s_selected--;
    if (s_canvas_ref) layer_mark_dirty(s_canvas_ref);
}

void title_input_down(void) {
    if (!s_active) return;
    if (s_selected < s_menu_count - 1) s_selected++;
    if (s_canvas_ref) layer_mark_dirty(s_canvas_ref);
}

void title_input_select(void) {
    if (!s_active) return;

    const char *item = s_menu_items[s_selected];

    if (strcmp(item, "NEW GAME") == 0) {
        // wipe any existing save and start fresh
        save_delete();
        map_init_for(0);
        event_load_map(0);
        encounter_init(0);
        player_init();
        start_event_run();  // intro dialog
        s_active = false;

    } else if (strcmp(item, "CONTINUE") == 0) {
        // load will be implemented next
        // for now just start fresh if no load system yet
        map_init_for(0);
        event_load_map(0);
        encounter_init(0);
        player_init();
        if (!save_read()) { // then overwrite with save data
            // save was corrupt — fall back to new game
            save_delete();
        }
        start_event_run();
        s_active = false;
    }

    if (s_canvas_ref) layer_mark_dirty(s_canvas_ref);
}

// ---- Draw ---------------------------------------------------------------
void title_draw(GBitmap *fb, GContext *ctx) {
    
    if (!s_active) return;

    for (int slot = 0; slot < VIEW_SLOT_COUNT; slot++) {
        Offset off = VIEW_OFFSETS[slot][TITLE_VIEW_FACING];
        int map_x  = TITLE_VIEW_X + off.dx;
        int map_y  = TITLE_VIEW_Y + off.dy;
        draw_slot (fb, ctx, slot, map_x, map_y);
        draw_decor(fb, ctx, slot, map_x, map_y);
    }

    GRect fb_bounds = gbitmap_get_bounds(fb);
    int cx = fb_bounds.size.w / 2;
    int cy = fb_bounds.size.h / 2;

    // Title
    bitfont_render(fb, "DUNGEON\nESCAPE",  cx, cy - 80, JUSTIFY_CENTER);

    // Menu items
    for (int i = 0; i < s_menu_count; i++) {
        int item_y = cy - 27 + i * 27;
        if (i == s_selected) {
            // wrap selected item in brackets
            static char sel_buf[32];
            snprintf(sel_buf, sizeof(sel_buf), "[ %s ]", s_menu_items[i]);
            bitfont_render(fb, sel_buf, cx, item_y, JUSTIFY_CENTERV);
        } else {
            bitfont_render(fb, s_menu_items[i], cx, item_y, JUSTIFY_CENTERV);
        }
    }

    // Credits
    bitfont_render(fb, "2026 BRIAN\nOUELLETTE", cx, cy + 80,  JUSTIFY_CENTER);
}