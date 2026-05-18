#pragma once
#include "pebble.h"
#include "map.h"

void encounter_init(int map_id);
void encounter_reset(void);   // call on map load
bool encounter_check(void);   // call after each move — returns true if combat started