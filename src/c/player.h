#pragma once
#include "pebble.h"
#include "map.h"

// ---- Inventory ----------------------------------------------------------
#define INVENTORY_SLOTS 16  // max distinct item types

typedef struct {
    int8_t quantity;  // 0 = not owned, >0 = count, -1 = unlimited
} InventorySlot;

// ---- Equipment ----------------------------------------------------------
typedef struct {
    const char *name;
    int8_t      bonus_atk;  // added to attack damage
    int8_t      bonus_def;  // damage reduction
    uint8_t     icon_slot;  // icon atlas slot
} WeaponDef;

typedef struct {
    const char *name;
    int8_t      bonus_def;
    uint8_t     icon_slot;
} ArmorDef;

// ---- Player -------------------------------------------------------------
typedef struct {

    // position
    int     x;
    int     y;
    int     map_id;
    Facing  facing;

    // core stats
    int8_t  hp;
    int8_t  max_hp;
    int8_t  def;      // damage reduction
    int8_t  dex;      // affects hit chance / turn order later

    // inventory
    InventorySlot inventory[INVENTORY_SLOTS];

    // respawn point
    int8_t  respawn_map;
    int8_t  respawn_x;
    int8_t  respawn_y;
    Facing  respawn_facing;

    uint8_t weapon;  // WeaponId — plain int, not WeaponDef
    uint8_t armor;   // ArmorId  — plain int, not ArmorDef
    

} Player;



// Weapon IDs
typedef enum {
    WEAPON_FIST   = 0,  // default — no weapon
    WEAPON_STICK  = 1,
    WEAPON_DAGGER = 2,  // +4 atk
    WEAPON_COUNT
} WeaponId;

// Armor IDs
typedef enum {
    ARMOR_NONE  = 0,  // default
    ARMOR_CLOAK = 1,
    ARMOR_COUNT
} ArmorId;

// ---- Global player instance ---------------------------------------------
extern Player g_player;

// ---- API ----------------------------------------------------------------
void player_init(void);

// Inventory
void player_give_item(int slot, int quantity);
void player_take_item(int slot, int quantity);
bool player_has_item(int slot);
int  player_item_count(int slot);
int  player_get_mapid(void);

// Stats
void player_heal(int amount);
void player_take_damage(int amount);
bool player_is_dead(void);
bool player_is_hurt(void);   // hp <= max_hp / 3


// Respawn
void player_set_respawn(void);
void player_respawn(void);

// Equipment API
void          player_set_weapon(WeaponId id);
void          player_set_armor(ArmorId id);
const WeaponDef *player_get_weapon(void);
const ArmorDef  *player_get_armor(void);
int8_t        player_weapon_atk(void);  // total bonus atk
int8_t        player_armor_def(void);   // total bonus def