#include "pebble.h"
#include "player.h"
#include "map1.h"
#include "save.h"
#include "event.h"
#include "encounter.h"

// ---- Global player instance ---------------------------------------------
Player g_player;

// ---- Init ---------------------------------------------------------------
void player_init(void) {

    g_player = (Player){
        .x       = MAP1_START_X,
        .y       = MAP1_START_Y,
        .map_id  = 0,
        .facing  = MAP1_START_FACING,
        .hp      = 25,
        .max_hp  = 25,
        .def     = 0,
        .dex     = 5,
        .weapon  = WEAPON_FIST,
        .armor   = ARMOR_NONE,
        .respawn_x = MAP1_START_X,
        .respawn_y = MAP1_START_Y,
        .respawn_facing = MAP1_START_FACING,
    };

    // clear inventory
    for (int i = 0; i < INVENTORY_SLOTS; i++) {
        g_player.inventory[i].quantity = 0;
    }
}

// ---- Equipment tables ---------------------------------------------------
static const WeaponDef s_weapons[WEAPON_COUNT] = {
    { "FIST",  0, 0,  0 },  // slot 0 = fist icon
    { "STICK", 2, 0,  14 },  // slot 3 = stick icon — tune to your atlas
    { "DAGGER", 4, 0,  18 },  // slot 3 = stick icon — tune to your atlas
};

static const ArmorDef s_armor[ARMOR_COUNT] = {
    { "NONE",  0,  0 },
    { "CLOAK", 2,  15 },  // slot 4 = cloak icon
};

void player_set_weapon(WeaponId id) {
    if (id < WEAPON_COUNT && g_player.weapon < (uint8_t)id) g_player.weapon = (uint8_t)id;
}

void player_set_armor(ArmorId id) {
    if (id < ARMOR_COUNT && g_player.armor < (uint8_t)id) g_player.armor = (uint8_t)id;
}

const WeaponDef *player_get_weapon(void) {
    return &s_weapons[(int)g_player.weapon];
}

const ArmorDef *player_get_armor(void) {
    return &s_armor[(int)g_player.armor];
}

int8_t player_weapon_atk(void) {
    return s_weapons[(int)g_player.weapon].bonus_atk;
}

int8_t player_armor_def(void) {
    return g_player.def + s_armor[(int)g_player.armor].bonus_def;
}

// ---- Inventory ----------------------------------------------------------
void player_give_item(int slot, int quantity) {
    if (slot < 0 || slot >= INVENTORY_SLOTS) return;
    g_player.inventory[slot].quantity += quantity;
    if (g_player.inventory[slot].quantity > 99)
        g_player.inventory[slot].quantity = 99;
}

void player_take_item(int slot, int quantity) {
    if (slot < 0 || slot >= INVENTORY_SLOTS) return;
    g_player.inventory[slot].quantity -= quantity;
    if (g_player.inventory[slot].quantity < 0)
        g_player.inventory[slot].quantity = 0;
}

bool player_has_item(int slot) {
    if (slot < 0 || slot >= INVENTORY_SLOTS) return false;
    return g_player.inventory[slot].quantity > 0;
}

int player_item_count(int slot) {
    if (slot < 0 || slot >= INVENTORY_SLOTS) return 0;
    return g_player.inventory[slot].quantity;
}

int player_get_mapid(void) {
    return g_player.map_id;
}

// ---- Stats --------------------------------------------------------------
void player_heal(int amount) {
    g_player.hp += amount;
    if (g_player.hp > g_player.max_hp)
        g_player.hp = g_player.max_hp;
}

void player_take_damage(int amount) {
    int reduced = amount - player_armor_def();
    if (reduced < 1) reduced = 1;  // always take at least 1
    g_player.hp -= reduced;
    if (g_player.hp < 0) g_player.hp = 0;
}

bool player_is_dead(void) {
    return g_player.hp <= 0;
}

bool player_is_hurt(void) {
    return g_player.hp <= g_player.max_hp / 3;
}

// ---- Respawn ------------------------------------------------------------
void player_set_respawn(void) {
    g_player.respawn_map = g_player.map_id;
    g_player.respawn_x   = g_player.x;
    g_player.respawn_y   = g_player.y;
    g_player.respawn_facing = g_player.facing;
}

void player_respawn(void) {

    g_player.hp = g_player.max_hp;
    
    // Check if respawn is on different map
    if (g_player.respawn_map != g_player.map_id) {
        // Save current map deltas
        save_flush_map_deltas(g_player.map_id);
        
        // Switch to respawn map
        g_player.map_id = g_player.respawn_map;
        map_init_for(g_player.map_id);
        event_load_map(g_player.map_id);
        encounter_init(g_player.map_id);
        save_load_map_deltas(g_player.map_id);
    }
    
    // Move to respawn point
    g_player.x = g_player.respawn_x;
    g_player.y = g_player.respawn_y;
    g_player.facing = g_player.respawn_facing;
    
}