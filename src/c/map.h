#pragma once
#include "pebble.h"
#include "combat.h"
#include "map1.h"
#include "map2.h"

// ---- Dimensions ---------------------------------------------------------
#define MAP_W  MAP1_W   // 27
#define MAP_H  MAP1_H   // 25

// ---- Tile types ---------------------------------------------------------
#define TILE_BLANK    0
#define TILE_FLOOR    1
#define TILE_FLOOR_R  2
#define TILE_WALL     3
#define TILE_DOOR     4
#define TILE_PILLAR   5

#define TILE_TYPE_COUNT 6

// ---- Decor types --------------------------------------------------------
#define DECOR_NONE         0
#define DECOR_DOOR         1
#define DECOR_CHEST        2
#define DECOR_HAYBED       3
#define DECOR_SKULL        4
#define DECOR_KEYHOLE      5
#define DECOR_GATE         6
#define DECOR_SWITCH_DOWN  7
#define DECOR_SWITCH_UP    8
#define DECOR_MAREN        9
#define DECOR_F_SWITCH    10

#define DECOR_TYPE_COUNT  11

// ---- View slots ---------------------------------------------------------
#define VIEW_SLOT_COUNT 11

#define MAX_MAP_ENEMIES 4

// ---- Structs ------------------------------------------------------------
typedef struct {
    int src_x, src_y, src_w, src_h;
    int dest_x, dest_y;
    bool flip;
    bool draw_ceiling;
} TileView;

typedef struct {
    int src_x, src_y, src_w, src_h;
    int dest_x, dest_y;
    bool flip;
    bool draw_ceiling;
} DecorView;

typedef struct {
    EnemyId enemies[MAX_MAP_ENEMIES];
    uint8_t enemy_count;
} MapEncounterTable;

typedef struct {
    int dx, dy;
} Offset;

typedef enum {
    FACING_NORTH = 0,
    FACING_EAST  = 1,
    FACING_SOUTH = 2,
    FACING_WEST  = 3,
} Facing;

// ---- Map data (read-only) -----------------------------------------------
extern const uint8_t s_map[MAP_H][MAP_W];
extern const uint8_t s_decor_map[MAP_H][MAP_W];

extern uint8_t s_map_live[MAP_H][MAP_W];
extern uint8_t s_decor_map_live[MAP_H][MAP_W];

void map_init_for(uint8_t map_id);
void map_set_tile(int x, int y, uint8_t tile_type);
void map_set_decor(int x, int y, uint8_t decor_type);

// ---- View tables (read-only) --------------------------------------------
extern const Offset   VIEW_OFFSETS[VIEW_SLOT_COUNT][4];
extern const TileView TILE_VIEWS[TILE_TYPE_COUNT][VIEW_SLOT_COUNT];
extern const DecorView DECOR_VIEWS[DECOR_TYPE_COUNT][VIEW_SLOT_COUNT];

// ---- Map queries --------------------------------------------------------
bool map_is_walkable(int x, int y);
uint8_t map_get_tile(int x, int y);
uint8_t map_get_decor(int x, int y);
bool map_in_bounds(int x, int y);
