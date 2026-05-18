#include "pebble.h"
#include "bitfont.h"
#include "event.h"
#include "map.h"
#include "dialog.h"
#include "menu.h"
#include "player.h"
#include "combat.h"
#include "encounter.h"
#include "title.h"
#include "save.h"
#include "touch.h"

static Window  *s_window;
static Layer   *s_canvas;
static GBitmap *s_atlas;
GBitmap *s_bitfont;  // add this
GBitmap *s_icon_atlas;
GBitmap *s_monsters;  // no static — combat.c needs it

typedef struct {
    int dx, dy;   // map offset from player
} ViewSlot;

#define BLIT_ORIGIN_X (fb_bounds.size.w / 2 - 130 + g_shake_offset.x)
#define BLIT_ORIGIN_Y (fb_bounds.size.h / 2 + g_shake_offset.y)

#define MAX(a,b) ((a) > (b) ? (a) : (b))
#define MIN(a,b) ((a) < (b) ? (a) : (b))

// #define TIME_START() uint16_t _t0 = (uint16_t)(time_ms(NULL, NULL))
// #define TIME_END(label) APP_LOG(APP_LOG_LEVEL_DEBUG, label ": %u ms", 
//     (uint16_t)(time_ms(NULL, NULL)) - _t0)

static const char *facing_label(Facing f) {
    switch (f) {
        case FACING_NORTH: return "NORTH";
        case FACING_EAST:  return "EAST";
        case FACING_SOUTH: return "SOUTH";
        case FACING_WEST:  return "WEST";
        default:           return "?";
    }
}

#define SCALE 2
#define TILE_OPEN     0
#define TILE_FLOOR    1
#define TILE_FLOOR_R  2
#define TILE_WALL     3

static GColor sample_atlas(uint8_t *atlas_data, int atlas_stride,
                            GColor *palette, int x, int y) {
    uint8_t byte  = atlas_data[y * atlas_stride + (x / 2)];
    uint8_t index = (x % 2 == 0) ? (byte >> 4) & 0x0F : byte & 0x0F;
    GColor  col   = palette[index];
    //col.a = 3;  // force opaque when writing to framebuffer
    return col;
}

// static uint8_t get_atlas_pixel(uint8_t *atlas_data, int atlas_stride, 
//                                 int x, int y) {
//     uint8_t byte = atlas_data[y * atlas_stride + (x / 2)];
//     if (x % 2 == 0) {
//         return (byte >> 4) & 0x0F;  // high nibble = even pixel
//     } else {
//         return byte & 0x0F;          // low nibble  = odd pixel
//     }
// }

void blit_scaled(GBitmap *fb, GContext *ctx,
                        int src_x, int src_y, int src_w, int src_h,
                        int dest_x, int dest_y, int scale) {
  int draw_w = src_w * scale;
  int draw_h = src_h * scale;

  uint8_t *atlas_data   = gbitmap_get_data(s_atlas);
  int      atlas_stride = gbitmap_get_bytes_per_row(s_atlas);
  GColor  *palette      = gbitmap_get_palette(s_atlas);

  //GBitmap *fb = graphics_capture_frame_buffer(ctx);
  GRect fb_bounds = gbitmap_get_bounds(fb);
  //const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x;
  const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x + g_shake_offset.x;

  uint8_t row_buf[draw_w];
  bool    row_opaque[draw_w];

  for (int y = 0; y < draw_h; y += scale) {
    int map_y = src_y + (y / scale);

    for (int sx = 0; sx < src_w; sx++) {
      int map_x = src_x + sx; 
      GColor col = sample_atlas(atlas_data, atlas_stride, palette, map_x, map_y);
    //   uint8_t argb = col.a ? col.argb : 0xFF; 
    //   uint16_t doubled = (uint16_t)argb | ((uint16_t)argb << 8);
    //   *(uint16_t*)(&row_buf[sx * 2]) = doubled;

      uint8_t argb = col.argb;  // no sentinel, take value as-is
      bool    opaque = (col.a != 0);
      uint16_t doubled = (uint16_t)argb | ((uint16_t)argb << 8);
      *(uint16_t*)(&row_buf[sx * 2])     = doubled;
      row_opaque[sx * 2]     = opaque;
      row_opaque[sx * 2 + 1] = opaque;
    }

    for (int dy = 0; dy < scale; dy++) {
      //int fb_y = fb_bounds.size.h / 2 + dest_y + y + dy;
      int fb_y = fb_bounds.size.h / 2 + dest_y + y + dy + g_shake_offset.y;
      if (fb_y < 0 || fb_y >= fb_bounds.size.h) continue;
      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, fb_y);
      if (info.min_x > info.max_x) continue;

      int copy_start = MAX(0, info.min_x - fb_x_start);
      int copy_end   = MIN(draw_w, info.max_x - fb_x_start + 1);
      if (copy_start >= copy_end) continue;

      for (int x = copy_start; x < copy_end; x++) {
        if (row_opaque[x])
            info.data[fb_x_start + x] = row_buf[x];
        //if (row_buf[x] != 0xFF) // non-transparent
          
      }
    }
  }
}

void blit_scaled_flipv(GBitmap *fb, GContext *ctx,
                              int src_x, int src_y, int src_w, int src_h,
                              int dest_x, int dest_y, int scale) {
  int draw_w = src_w * scale;
  int draw_h = src_h * scale;

  uint8_t      *atlas_data   = gbitmap_get_data(s_atlas);
  int           atlas_stride = gbitmap_get_bytes_per_row(s_atlas);
  GColor       *palette      = gbitmap_get_palette(s_atlas);

  GRect    fb_bounds = gbitmap_get_bounds(fb);
  //const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x;
  const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x + g_shake_offset.x;

  uint8_t row_buf[draw_w];
  bool    row_opaque[draw_w];

  for (int y = 0; y < draw_h; y += scale) {
    int map_y = src_y + (src_h - 1 - (y / scale));
    for (int sx = 0; sx < src_w; sx++) {
      int map_x = src_x + sx; 
      GColor col = sample_atlas(atlas_data, atlas_stride, palette, map_x, map_y);
      uint8_t argb = col.argb;  // no sentinel, take value as-is
      bool    opaque = (col.a != 0);
      uint16_t doubled = (uint16_t)argb | ((uint16_t)argb << 8);
      *(uint16_t*)(&row_buf[sx * 2])     = doubled;
      row_opaque[sx * 2]     = opaque;
      row_opaque[sx * 2 + 1] = opaque;
    }

    for (int dy = 0; dy < scale; dy++) {
      int fb_y = fb_bounds.size.h/2 - dest_y - draw_h + y + dy + 2 + g_shake_offset.y;
      if (fb_y < 0 || fb_y >= fb_bounds.size.h) continue;
      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, fb_y);
      if (info.min_x > info.max_x) continue;

      int copy_start = MAX(0, info.min_x - fb_x_start);
      int copy_end   = MIN(draw_w, info.max_x - fb_x_start + 1);
      if (copy_start >= copy_end) continue;

      for (int x = copy_start; x < copy_end; x++) {
        if (row_opaque[x])
          info.data[fb_x_start + x] = row_buf[x];
      }
    }
  }
}

void blit_scaled_fliphv(GBitmap *fb, GContext *ctx,
                              int src_x, int src_y, int src_w, int src_h,
                              int dest_x, int dest_y, int scale) {
  int draw_w = src_w * scale;
  int draw_h = src_h * scale;

  uint8_t      *atlas_data   = gbitmap_get_data(s_atlas);
  int           atlas_stride = gbitmap_get_bytes_per_row(s_atlas);
  GColor       *palette      = gbitmap_get_palette(s_atlas);

  GRect    fb_bounds = gbitmap_get_bounds(fb);
  //const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x;
  const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x + g_shake_offset.x;

  uint8_t row_buf[draw_w];
  bool    row_opaque[draw_w];

  for (int y = 0; y < draw_h; y += scale) {
    int map_y = src_y + (src_h - 1 - (y / scale));
    for (int sx = 0; sx < src_w; sx++) {
      int map_x = src_x + (src_w - 1 - sx);
      GColor col = sample_atlas(atlas_data, atlas_stride, palette, map_x, map_y);
      uint8_t argb = col.argb;  // no sentinel, take value as-is
      bool    opaque = (col.a != 0);
      uint16_t doubled = (uint16_t)argb | ((uint16_t)argb << 8);
      *(uint16_t*)(&row_buf[sx * 2])     = doubled;
      row_opaque[sx * 2]     = opaque;
      row_opaque[sx * 2 + 1] = opaque;
    }

    for (int dy = 0; dy < scale; dy++) {
      int fb_y = fb_bounds.size.h/2 - dest_y - draw_h + y + dy + 2 + g_shake_offset.y;
      if (fb_y < 0 || fb_y >= fb_bounds.size.h) continue;
      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, fb_y);
      if (info.min_x > info.max_x) continue;

      int copy_start = MAX(0, info.min_x - fb_x_start);
      int copy_end   = MIN(draw_w, info.max_x - fb_x_start + 1);
      if (copy_start >= copy_end) continue;

      for (int x = copy_start; x < copy_end; x++) {
        if (row_opaque[x])
          info.data[fb_x_start + x] = row_buf[x];
      }
    }
  }
}


void blit_scaled_flipped(GBitmap *fb, GContext *ctx,
                                int src_x, int src_y, int src_w, int src_h,
                                int dest_x, int dest_y, int scale) {
  int draw_w = src_w * scale;
  int draw_h = src_h * scale;

  uint8_t *atlas_data   = gbitmap_get_data(s_atlas);
  int      atlas_stride = gbitmap_get_bytes_per_row(s_atlas);
  GColor  *palette      = gbitmap_get_palette(s_atlas);

  GRect fb_bounds = gbitmap_get_bounds(fb);

  //const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x;
  const int fb_x_start = fb_bounds.size.w / 2 - 130 + dest_x + g_shake_offset.x;

  uint8_t row_buf[draw_w];
  bool    row_opaque[draw_w];

  for (int y = 0; y < draw_h; y += scale) {
    int map_y = src_y + (y / scale);
    for (int sx = 0; sx < src_w; sx++) {
      int map_x = src_x + (src_w - 1 - sx);
      GColor col = sample_atlas(atlas_data, atlas_stride, palette, map_x, map_y);
      uint8_t argb = col.argb;  // no sentinel, take value as-is
      bool    opaque = (col.a != 0);
      uint16_t doubled = (uint16_t)argb | ((uint16_t)argb << 8);
      *(uint16_t*)(&row_buf[sx * 2])     = doubled;
      row_opaque[sx * 2]     = opaque;
      row_opaque[sx * 2 + 1] = opaque;
    }

    for (int dy = 0; dy < scale; dy++) {
      //int fb_y = fb_bounds.size.h / 2 + dest_y + y + dy;
      int fb_y = fb_bounds.size.h / 2 + dest_y + y + dy + g_shake_offset.y;
      if (fb_y < 0 || fb_y >= fb_bounds.size.h) continue;
      GBitmapDataRowInfo info = gbitmap_get_data_row_info(fb, fb_y);
      if (info.min_x > info.max_x) continue;

      int copy_start = MAX(0, info.min_x - fb_x_start);
      int copy_end   = MIN(draw_w, info.max_x - fb_x_start + 1);
      if (copy_start >= copy_end) continue;

      for (int x = copy_start; x < copy_end; x++) {
        if (row_opaque[x])
          info.data[fb_x_start + x] = row_buf[x];
      }
    }
  }
}

  
void draw_slot(GBitmap *fb, GContext *ctx, int slot, int map_x, int map_y) {
    // Bounds check
    if (map_x < 0 || map_x >= MAP_W) return;
    if (map_y < 0 || map_y >= MAP_H) return;

    uint8_t tile_type = map_get_tile(map_x, map_y);
    if (tile_type >= TILE_TYPE_COUNT) return;

    const TileView *v = &TILE_VIEWS[tile_type][slot];
    if (v->src_w == 0) return;  // TV_NONE — nothing to draw
  
    // Floor (below center)
    if (v->flip) {
        blit_scaled_flipped(fb, ctx,
            v->src_x, v->src_y, v->src_w, v->src_h,
            v->dest_x, v->dest_y, SCALE);
        if (v->draw_ceiling)
          blit_scaled_fliphv(fb, ctx,
              v->src_x, v->src_y, v->src_w, v->src_h,
              v->dest_x, v->dest_y, SCALE);
    } else {
        blit_scaled(fb, ctx,
            v->src_x, v->src_y, v->src_w, v->src_h,
            v->dest_x, v->dest_y, SCALE);
        if (v->draw_ceiling)
          blit_scaled_flipv(fb, ctx,
              v->src_x, v->src_y, v->src_w, v->src_h,
              v->dest_x, v->dest_y, SCALE);
    }
}

void draw_decor(GBitmap *fb, GContext *ctx, int slot, int map_x, int map_y) {
    if (map_x < 0 || map_x >= MAP_W) return;
    if (map_y < 0 || map_y >= MAP_H) return;

    uint8_t decor_type = map_get_decor(map_x, map_y);  // bounds checked inside
    if (decor_type == DECOR_NONE) return;
    if (decor_type >= DECOR_TYPE_COUNT) return;

    const DecorView *v = &DECOR_VIEWS[decor_type][slot];
    if (v->src_w == 0) return;

    if (v->flip) {
        if (!v->draw_ceiling)
            blit_scaled_flipped(fb, ctx,
                v->src_x, v->src_y, v->src_w, v->src_h,
                v->dest_x, v->dest_y, SCALE);
        else
            blit_scaled_fliphv(fb, ctx,
                v->src_x, v->src_y, v->src_w, v->src_h,
                v->dest_x, v->dest_y, SCALE);
    } else {
        if (!v->draw_ceiling)
            blit_scaled(fb, ctx,
                v->src_x, v->src_y, v->src_w, v->src_h,
                v->dest_x, v->dest_y, SCALE);
        else
            blit_scaled_flipv(fb, ctx,
                v->src_x, v->src_y, v->src_w, v->src_h,
                v->dest_x, v->dest_y, SCALE);
    }
}

static void draw_view(GContext *ctx, Layer *layer) {
    //TIME_START();
    GBitmap *fb = graphics_capture_frame_buffer(ctx);

    if (title_is_active()) {
        title_draw(fb, ctx);
    }else{
        for (int slot = 0; slot < VIEW_SLOT_COUNT; slot++) {
            Offset off = VIEW_OFFSETS[slot][g_player.facing];
            int map_x  = g_player.x + off.dx;
            int map_y  = g_player.y + off.dy;

            // Base tile
            draw_slot(fb, ctx, slot, map_x, map_y);

            // Decoration overlay on top
            draw_decor(fb, ctx, slot, map_x, map_y);
        }

        GRect bounds = layer_get_bounds(layer);
        int center_x = bounds.size.w / 2;

        
        if (combat_is_active()) {
            combat_draw(fb);
        } 
        else if (dialog_is_open()) {
            dialog_draw(fb);
        } 
        else if (menu_is_open()) {
            menu_draw(fb);
        }
        else {
            // normal HUD
            bitfont_render(fb, facing_label(g_player.facing), center_x, 9, JUSTIFY_CENTERV);
            event_draw_message(fb);
            event_draw_icon(fb);     // add this
        }
    }

    graphics_release_frame_buffer(ctx, fb);
    //TIME_END("blit total");
}

static void canvas_update_proc(Layer *layer, GContext *ctx) {
    graphics_context_set_fill_color(ctx, GColorBlack);
    graphics_fill_rect(ctx, layer_get_bounds(layer), 0, GCornerNone);
    draw_view(ctx, layer);
}

// void event_check_tile(int map_x, int map_y) {
//     if (map_x < 0 || map_x >= MAP_W) return;
//     if (map_y < 0 || map_y >= MAP_H) return;

//     int8_t event_id = s_event_map[map_y][map_x];
//     if (event_id < 0) return;

//     event_run(event_id);
// }



static void up_click(ClickRecognizerRef recognizer, void *ctx) {
    // Move forward in facing direction

    if (title_is_active()) { title_input_up();   return; }
    if (combat_is_active()) { combat_input_attack(); return; }
    if (dialog_is_open()) { dialog_input_prev(); return; }
    if (menu_is_open())   { menu_input_up();     return; }
    
    int dx = 0, dy = 0;
    if      (g_player.facing == FACING_NORTH) dy = -1;
    else if (g_player.facing == FACING_EAST)  dx =  1;
    else if (g_player.facing == FACING_SOUTH) dy =  1;
    else if (g_player.facing == FACING_WEST)  dx = -1;

    int nx = g_player.x + dx;
    int ny = g_player.y + dy;

    if (map_is_walkable(nx, ny)) {
        g_player.x = nx;
        g_player.y = ny;
        event_check_tile(nx, ny);
        if (!combat_is_active() && !dialog_is_open()) {      // Dont roll if in combat or in dialog
            encounter_check();
        }
        save_write();      
        layer_mark_dirty(s_canvas);
    } else {
        // movement blocked — check if the tile in front has a forward event
        event_check_forward(g_player.x, g_player.y, g_player.facing);
        layer_mark_dirty(s_canvas);
    }
}

static void walkBack(){
        // // Move backward
    int dx = 0, dy = 0;
    if      (g_player.facing == FACING_NORTH) dy =  1;
    else if (g_player.facing == FACING_EAST)  dx = -1;
    else if (g_player.facing == FACING_SOUTH) dy = -1;
    else if (g_player.facing == FACING_WEST)  dx =  1;

    int nx = g_player.x + dx;
    int ny = g_player.y + dy;

    if (map_is_walkable(nx, ny)) {
        g_player.x = nx;
        g_player.y = ny;
        event_check_tile(nx, ny); 
        layer_mark_dirty(s_canvas);
    }
}

static void down_click(ClickRecognizerRef recognizer, void *ctx) {

    if (title_is_active()) { title_input_down();  return; }
    if (combat_is_active()) { combat_input_item(0); return; }  // potion
    if (dialog_is_open()) { dialog_input_next(); return; }
    if (menu_is_open())   { menu_input_down();   return; }

    // // Move backward
    // int dx = 0, dy = 0;
    // if      (g_player.facing == FACING_NORTH) dy =  1;
    // else if (g_player.facing == FACING_EAST)  dx = -1;
    // else if (g_player.facing == FACING_SOUTH) dy = -1;
    // else if (g_player.facing == FACING_WEST)  dx =  1;

    // int nx = g_player.x + dx;
    // int ny = g_player.y + dy;

    // if (map_is_walkable(nx, ny)) {
    //     g_player.x = nx;
    //     g_player.y = ny;
    //     event_check_tile(nx, ny); 
    //     layer_mark_dirty(s_canvas);
    // }

    menu_open();
}

static void select_click(ClickRecognizerRef recognizer, void *ctx) {
    if (title_is_active()) { title_input_select(); return; }

    if (combat_is_active()) { combat_input_select(); return; }
    if (dialog_is_open()) { dialog_input_next(); return; }
    if (menu_is_open())   { menu_input_select();  return; }

    // Turn right
    g_player.facing = (g_player.facing + 1) % 4;
    layer_mark_dirty(s_canvas);
}

static void back_click(ClickRecognizerRef recognizer, void *ctx) {
    if (title_is_active()) return;  // back does nothing on title
    if (combat_is_active()) { combat_input_run(); return; }
    if (dialog_is_open()) { dialog_input_exit(); return; }
    if (menu_is_open())   { menu_input_back();   return; }
    // Turn left
    g_player.facing = (g_player.facing + 3) % 4;  // +3 mod 4 = turn left
    layer_mark_dirty(s_canvas);
}

static void click_config_provider(void *ctx) {
    window_single_click_subscribe(BUTTON_ID_UP,     up_click);
    window_single_click_subscribe(BUTTON_ID_DOWN,   down_click);
    window_single_click_subscribe(BUTTON_ID_SELECT, select_click);
    window_single_click_subscribe(BUTTON_ID_BACK,   back_click);
}

void touch_handle(int x, int y) {
    GRect bounds  = layer_get_bounds(s_canvas);
    int   w = bounds.size.w;
    int   h = bounds.size.h;

    if (title_is_active()) {
        // simple top/bottom/center for title
        TouchZone z = touch_classify_movement(x, y, w, h);
        if (z == TOUCH_UP)     title_input_up();
        if (z == TOUCH_DOWN)   title_input_down();
        if (z == TOUCH_CENTER) title_input_select();
        if (z == TOUCH_RIGHT)  title_input_select();
        return;
    }

    if (dialog_is_open()) {
        dialog_input_next();  // any tap advances
        return;
    }

    if (menu_is_open()) {
        // check row taps first
        int count = menu_row_zone_count();
        int rh    = menu_row_zone_h() / 2;
        for (int i = 0; i < count; i++) {
            int ry = menu_row_zone_y(i);
            if (y >= ry - rh && y <= ry + rh) {
                // tapped this row — select it if already selected, else move to it
                if (i + menu_get_scroll() == menu_get_selected()) {
                    menu_input_select();
                } else {
                    // jump selection to tapped row
                    menu_touch_select_row(i);
                }
                return;
            }
        }
        // top/bottom for scroll
        if (y < h * 35/100 && x > w * 33/100) { menu_input_up();   return; }
        if (y > h * 65/100 && x > w * 33/100) { menu_input_down(); return; }
        // left edge = exit
        if (x < w * 33/100) { menu_input_back(); return; }
        return;
    }

    if (combat_is_active()) {
        CombatPhase phase = combat_get_phase();
        if (phase == COMBAT_PHASE_VICTORY ||
            phase == COMBAT_PHASE_DEFEAT) {
            combat_dismiss();
            return;
        }
        if (phase == COMBAT_PHASE_INPUT) {
            // check icon tap zones
            int count = combat_icon_zone_count();
            int iy    = combat_icon_zone_y();
            int ir    = combat_icon_zone_r();
            for (int i = 0; i < count; i++) {
                int ix = combat_icon_zone_x(i);
                int dx = x - ix, dy = y - iy;
                if (dx*dx + dy*dy < ir*ir) {
                    // map icon index to action
                    // 0=attack, 1=potion(if owned), last=run
                    if (i == 0)           combat_input_attack();
                    else if (i == count-1) combat_input_run();
                    else                  combat_input_item(0);
                    return;
                }
            }
            // tapping anywhere else on combat screen = attack
            if (y < h/2) combat_input_attack();
        }
        return;
    }

    // exploration movement
    TouchZone z = touch_classify_movement(x, y, w, h);
    switch(z) {
        case TOUCH_UP:     up_click(NULL, NULL);     break;
        case TOUCH_DOWN:   walkBack();   break;
        case TOUCH_LEFT:   back_click(NULL, NULL);   break;
        case TOUCH_RIGHT:  select_click(NULL, NULL); break;
        case TOUCH_CENTER: menu_open();
                           layer_mark_dirty(s_canvas);
                           break;
        default: break;
    }
}

#if defined(PBL_TOUCH)
static void touch_service_handler(const TouchEvent *event, void *context) {
    if (!event) return;
    // only act on initial touchdown — ignore position updates and liftoff
    if (event->type == TouchEvent_Liftoff) {
        touch_handle((int)event->x, (int)event->y);
    }
}
#endif



static void window_load(Window *window) {
    Layer *root  = window_get_root_layer(window);
    GRect  bounds = layer_get_bounds(root);

    s_atlas  = gbitmap_create_with_resource(RESOURCE_ID_ATLAS);
    s_bitfont = gbitmap_create_with_resource(RESOURCE_ID_BITFONT);  // add this
    s_icon_atlas = gbitmap_create_with_resource(RESOURCE_ID_ICONS);
    s_monsters = gbitmap_create_with_resource(RESOURCE_ID_MONSTERS);
    s_canvas = layer_create(bounds);
    layer_set_update_proc(s_canvas, canvas_update_proc);
    layer_add_child(root, s_canvas);
    
    map_init_for(0);
    event_load_map(0);
    encounter_init(0);  // 0 = prison map
    player_init();

    event_init(s_canvas);  // add this
    dialog_init(s_canvas);
    menu_init(s_canvas, s_icon_atlas);  // needs its own GBitmap — see below
    combat_init(s_canvas);
    title_init(s_canvas, NULL);

    window_set_click_config_provider(s_window, click_config_provider);

    #if defined(PBL_TOUCH)
        if (touch_service_is_enabled()) {
            touch_service_subscribe(touch_service_handler, NULL);
        }
    #endif
}

static void window_unload(Window *window) {
    layer_destroy(s_canvas);  s_canvas = NULL;
    event_cleanup();
    gbitmap_destroy(s_atlas); s_atlas  = NULL;
    gbitmap_destroy(s_bitfont); s_bitfont = NULL;  // add this
    gbitmap_destroy(s_icon_atlas); s_icon_atlas = NULL;
    gbitmap_destroy(s_monsters); s_monsters = NULL;
    
    #if defined(PBL_TOUCH)
        touch_service_unsubscribe();
    #endif
}

int main(void) {
    s_window = window_create();
    window_set_background_color(s_window, GColorBlack);
    window_set_window_handlers(s_window, (WindowHandlers){
        .load   = window_load,
        .unload = window_unload,
    });
    window_stack_push(s_window, true);
    app_event_loop();
    window_destroy(s_window);
    return 0;
}