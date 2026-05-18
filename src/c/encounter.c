#include "pebble.h"
#include "encounter.h"
#include "combat.h"

// ---- Encounter state ----------------------------------------------------
// Mirrors JS: starts at 0, increments each step, caps at max
// Chance = current - threshold (so first few steps are safe)

#define ENCOUNTER_INCREMENT  5   // percent per step
#define ENCOUNTER_MAX       30   // percent cap
#define ENCOUNTER_THRESHOLD 20   // must exceed this to trigger

// ---- Map encounter tables -----------------------------------------------
static const MapEncounterTable s_map1_encounters = {
    .enemies     = { ENEMY_RAT, ENEMY_BAT, ENEMY_RAT },
    .enemy_count = 3,
};

static const MapEncounterTable s_map2_encounters = {
    .enemies     = { ENEMY_BAT, ENEMY_GUARD, ENEMY_GUARD },
    .enemy_count = 3,
};

static int s_encounter_chance = 0;
static const MapEncounterTable *s_table = NULL;

void encounter_init(int map_id) {
    switch (map_id) {
        case 0:  s_table = &s_map1_encounters; break;
        case 1:  s_table = &s_map2_encounters; break;
        default: s_table = NULL; break;
    }
    s_encounter_chance = 0;
}

void encounter_reset(void) {
    s_encounter_chance = 0;
}

bool encounter_check(void) {
    if (!s_table || s_table->enemy_count == 0) return false;

    // build up chance each step
    s_encounter_chance += ENCOUNTER_INCREMENT;
    if (s_encounter_chance > ENCOUNTER_MAX)
        s_encounter_chance = ENCOUNTER_MAX;

    // effective chance = current - threshold (safe for first few steps)
    int effective = s_encounter_chance - ENCOUNTER_THRESHOLD;
    if (effective <= 0) return false;

    int roll = rand() % 100;

    if (roll < effective) {
        // trigger — reset chance and pick random enemy
        s_encounter_chance = 0;
        int idx = rand() % s_table->enemy_count;
        EnemyId enemy = s_table->enemies[idx];
        combat_start(enemy, -1, true);  // -1 = no victory event
        return true;
    }

    return false;
}