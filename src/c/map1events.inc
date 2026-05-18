#include "pebble.h"
#include "event.h"
#include "map.h"
#include "player.h"
#include "combat.h"

// ============================================================
// MAP 1 EVENTS — THE PRISON
// Adapted from JS events 0-20 (prison map scripts)
//
// Flag index definitions:
// ============================================================

typedef enum {
    // Intro
    FLAG_STARTGAME   = 0,

    // Cell block steps (earthquake puzzle)
    FLAG_STEP1       = 1,
    FLAG_STEP2       = 2,
    FLAG_STEP3       = 3,

    // Switches
    FLAG_SWITCH1_1   = 4,   // switch opens gate at (9,3) -> (10,4)
    FLAG_SWITCH1_2   = 5,   // switch opens gate at (13,1) -> (13,6)

    // Chests
    FLAG_CHEST1_1    = 6,   // key chest
    FLAG_CHEST1_2    = 7,   // potion chest
    FLAG_CHEST1_3    = 8,   // gold chest
    FLAG_CHEST1_4    = 9,   // stick weapon chest
    FLAG_CHEST1_5    = 10,  // second key chest
    FLAG_CHEST1_6    = 11,  // cloak chest
    FLAG_CHEST1_7    = 12,  // gold chest 2
    FLAG_CHEST1_8    = 13,  // potion chest 2
    FLAG_CHEST1_9    = 14,  // potion chest 2
    FLAG_CHEST1_10    = 22,  // Dagger chest

    // Keyholes
    FLAG_KEYHOLE1_1  = 15,  // first gate unlock
    FLAG_KEYHOLE1_2  = 16,  // second gate unlock (rumble)

    FLAG_HIDDEN_SWITCH1_1  = 17,  // hidden switch 1
    FLAG_HIDDEN_SWITCH1_2  = 18,  // hidden switch 2

    FLAG_PUZZLE_SWITCH_1  = 19,  // hidden switch 1
    FLAG_PUZZLE_SWITCH_2  = 20,  // hidden switch 2
    FLAG_PUZZLE_SWITCH_3  = 21,  // hidden switch 3


    FLAG_BROKE_GATE1  = 23,  // hidden switch 3
    FLAG_BROKE_GATE2  = 24,  // hidden switch 3
    FLAG_BROKE_GATE3  = 25,  // hidden switch 3

} Map1Flag;

// Item slot definitions (match menu.c s_items order)
#define ITEM_SLOT_POTION  0
#define ITEM_SLOT_KEY     1
#define ITEM_SLOT_PAGE    2
#define MAP1_START_EVENT 23

// ============================================================
// Event 0 — Cell block step puzzle (3-step earthquake)
// Step on floor tile in cell corridor — cycles through steps
// ============================================================


// Event 0 — Step check of earthquake sequence
static const EventCmd s_ev0_cmds[] = {
    { .type=CMD_FLAG_CHECK, .flag_check={ FLAG_STEP3, -1 } }, // step3 set -> stop (done)
    { .type=CMD_FLAG_CHECK, .flag_check={ FLAG_STEP1, 21 } },  // step1 set -> go to ev1
    { .type=CMD_FLAG_CHECK, .flag_check={ FLAG_STEP2, 22 } },  // step2 set -> go to ev2
    { .type=CMD_FLAG_CHANGE,.flag_change={ FLAG_STEP2, true } },
};

// Event 1 — haybed full heal
static const EventCmd s_ev1_cmds[] = {
    { .type = CMD_SET_RESPAWN                                             },
    { .type = CMD_HEAL_HP,       .heal_hp     = { -1                } },
    { .type = CMD_DISPLAY_MESSAGE,.message    = { "YOU RESTED.", 30 } },
};

// Event 21 — Step 2 of earthquake sequence
static const EventCmd s_ev21_cmds[] = {
    { .type=CMD_FLAG_CHANGE, .flag_change={ FLAG_STEP1, false } },
    { .type=CMD_FLAG_CHANGE, .flag_change={ FLAG_STEP2, true  } },
};

// Event 22 — Step 3: earthquake! opens a passage
static const EventCmd s_ev22_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change ={ FLAG_STEP2, false        } },
    { .type=CMD_FLAG_CHANGE,  .flag_change ={ FLAG_STEP3, true         } },
    { .type=CMD_DISPLAY_MESSAGE,.message   ={ "EARTHQUAKE!",        30 } },
    { .type=CMD_SHAKE,        .shake       ={ 12, 4                    } },

    { .type=CMD_CHANGE_TILE,  .change_tile ={ 4, 1, TILE_FLOOR         } },
};

// ============================================================
// Event 3 — Switch 1 (opens gate north of corridor)
// Forward trigger on DECOR_SWITCH_DOWN at (9,0)
// ============================================================
static const EventCmd s_ev3_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_SWITCH1_1, -1             } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_SWITCH1_1, true           } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 9, 0, DECOR_SWITCH_UP          } },
    { .type=CMD_CHANGE_DECOR,  .change_decor  ={ 10, 4, DECOR_NONE              } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "YOU HEAR A\nGATE OPEN.", 30    } },
};

// ============================================================
// Event 4 — Switch 2 (opens gate in east corridor)
// Forward trigger on DECOR_SWITCH_DOWN at (18,6)
// ============================================================
static const EventCmd s_ev4_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_SWITCH1_2, -1             } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_SWITCH1_2, true           } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 13, 0, DECOR_SWITCH_UP         } },
    { .type=CMD_CHANGE_DECOR, .change_decor  ={ 13, 6, DECOR_NONE              } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "YOU HEAR A\nGATE OPEN.", 30   } },
};

// ============================================================
// Event 5 — Keyhole 1: use key opens 16,4 gate
// ============================================================
static const EventCmd s_ev5_cmds[] = {
    { .type = CMD_SET_FAIL_EVENT,  .set_fail_event  = { 24             } },
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_KEYHOLE1_1, -1         } },
    { .type=CMD_ITEM_CHECK,      .item_check   ={ ITEM_SLOT_KEY,   -1          } },  // no key -> ev24
    { .type=CMD_TAKE_ITEM,       .take_item    ={ ITEM_SLOT_KEY, 1            } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_KEYHOLE1_1, true       } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR A\nGATE OPEN.", 30   } },
    { .type=CMD_CHANGE_DECOR,    .change_decor  ={ 16, 4, DECOR_NONE           } },
};

// ============================================================
// Event 6 — Chest 1: Useless Gold
// Step trigger on DECOR_CHEST at (18,2)
// ============================================================

static const EventCmd s_ev6_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_4, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_4, true         } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "FOUND SOME\nUSELESS\nGOLD.", 25      } },
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 18, 2, DECOR_NONE            } },
};

// ============================================================
// Event 7 — Chest 2: Potion
// Step trigger on DECOR_CHEST at (18,6)
// ============================================================
static const EventCmd s_ev7_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_CHEST1_2, -1              } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_CHEST1_2, true            } },
    { .type=CMD_GIVE_ITEM,    .give_item    ={ ITEM_SLOT_POTION, 1               } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "FOUND\nA POTION.", 30             } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 9, 30                       } },  // potion icon
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 18, 6, DECOR_NONE              } },
};

// ============================================================
// Event 8 — Chest 3: Stick
// Step trigger on DECOR_CHEST at (25,3)
// ============================================================
static const EventCmd s_ev8_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_3, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_3, true         } },
    { .type=CMD_SET_WEAPON,      .set_weapon  ={ WEAPON_STICK                 } },
    { .type=CMD_DISPLAY_MESSAGE, .message     ={ "FOUND\nA STICK.\n+2 ATK",30 } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 14, 30                       } },  // stick icon
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 25, 3, DECOR_NONE           } },
};

// ============================================================
// Event 10 — Exit door (west wall row 10)
// Player steps on exit tile -> transition to catacombs
// (Map transition not yet implemented — show message for now)
// ============================================================
static const EventCmd s_ev10_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 18, 9, -1         } },
};

// ============================================================
// Event 11 — Chest 4: Key (8,7)
// ============================================================
static const EventCmd s_ev11_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_CHEST1_1, -1              } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_CHEST1_1, true            } },
    { .type=CMD_GIVE_ITEM,    .give_item    ={ ITEM_SLOT_KEY, 1               } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "FOUND\nA KEY.", 30             } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 11, 30                       } },  // key icon
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 8, 7, DECOR_NONE              } },
};


// ============================================================
// Event 12 — Unpassable Loose Gate
// ============================================================
static const EventCmd s_ev12_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_BROKE_GATE3, -1              } },
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_BROKE_GATE2, 33              } },
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_BROKE_GATE1, 32              } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_BROKE_GATE1, true            } },
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE GATE\nWONT MOVE.", 30 } },
};

static const EventCmd s_ev32_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_BROKE_GATE2, true            } },
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE GATE\nFEELS\nLOOSE.", 30 } },
};

static const EventCmd s_ev33_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_BROKE_GATE3, true            } },
    { .type=CMD_DISPLAY_MESSAGE, .message = { "YOU BROKE\nTHROUGH\nTHE GATE.", 30 } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 4, 7, DECOR_NONE              } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 4, 7, -1         } },
};


// ============================================================
// Event 13 — Keyhole 2: second gate (rumble)
// ============================================================
static const EventCmd s_ev13_cmds[] = {
    { .type = CMD_SET_FAIL_EVENT,  .set_fail_event  = { 24             } },
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_KEYHOLE1_2, -1         } },
    { .type=CMD_ITEM_CHECK,      .item_check   ={ ITEM_SLOT_KEY,   -1          } },  // no key -> ev24
    { .type=CMD_TAKE_ITEM,       .take_item    ={ ITEM_SLOT_KEY, 1            } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_KEYHOLE1_2, true       } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 19, 14, TILE_FLOOR          } },
};

// ============================================================
// Event 14 — Chest 5: second Key
// ============================================================
static const EventCmd s_ev14_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_6, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_6, true         } },
    { .type=CMD_SET_ARMOR,       .set_armor   = { ARMOR_CLOAK                  } },
    { .type=CMD_DISPLAY_MESSAGE, .message     = { "FOUND\nA CLOAK.\n+2 DEF",30 } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 15, 30                       } },  // cloak icon
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 19, 15, DECOR_NONE          } },
    // TODO: CMD_SET_ARMOR
};

// ============================================================
// Event 15 — Chest 6: Cloak (armor)
// ============================================================
static const EventCmd s_ev15_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_8, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_8, true         } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "IT'S EMPTY!", 30          } },
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 25, 16, DECOR_NONE          } },
};

// ============================================================
// Event 16 — Chest 7: Potion 2
// ============================================================
static const EventCmd s_ev16_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_5, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_5, true         } },
    { .type=CMD_GIVE_ITEM,       .give_item    ={ ITEM_SLOT_KEY, 1               } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "FOUND A KEY.", 30             } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 11, 30                       } },  // key icon
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 9, 23, DECOR_NONE          } },
};

// ============================================================
// Event 17 — Chest 8 : Its Empty!
// ============================================================
static const EventCmd s_ev17_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_7, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_7, true         } },
    { .type=CMD_GIVE_ITEM,       .give_item    ={ ITEM_SLOT_POTION, 1         } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "FOUND\nA POTION.", 30       } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 9, 30                       } },  // potion icon
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 15, 19, DECOR_NONE          } },
};

// ============================================================
// Event 18 — Exit door (west wall row 10)
// Player steps on exit tile -> transition to catacombs
// (Map transition not yet implemented — show message for now)
// ============================================================
static const EventCmd s_ev18_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 21, 19, -1         } },
};

// ============================================================
// Event 19 — Chest 9: 
// ============================================================
static const EventCmd s_ev19_cmds[] = {
    { .type=CMD_FLAG_CHECK,      .flag_check   ={ FLAG_CHEST1_9, -1           } },
    { .type=CMD_FLAG_CHANGE,     .flag_change  ={ FLAG_CHEST1_9, true         } },
    { .type=CMD_GIVE_ITEM,       .give_item    ={ ITEM_SLOT_POTION, 1         } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "FOUND\nA POTION.", 30       } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 9, 30                       } },  // potion icon
    { .type=CMD_CHANGE_DECOR,    .change_decor ={ 23, 19, DECOR_NONE          } },
};

// ============================================================
// Event 2, 9 - Skeleton story elements
// ============================================================
static const DialogPage s_skull1_pages[] = {
    { "SCRATCHED\nINTO THE\nSTONE WALL:" },
    { "DAY 40.\nTHEY TOOK\nHARLAN\nLAST NIGHT." },
    { "HE DID NOT\nCOME BACK." },
    { "NONE OF\nUS DO.\n- T.R." },
};
static const DialogDef s_skull1_dialog = {
    .title      = "OLD BONES",
    .pages      = s_skull1_pages,
    .page_count = ARRAY_LENGTH(s_skull1_pages),
};
static const EventCmd s_ev2_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_skull1_dialog } },
};

// Event 9 — Skull further in the cell block east wing
// This one hints directly at your identity
static const DialogPage s_skull2_pages[] = {
    { "A CRUDE\nDRAWING ON\nTHE FLOOR."       },
    { "A SOLDIER,\nCROSSED\nSWORDS"     },
    { "BENEATH IT\nSEVEN MARKS"        },
    { "ONE WORD:\nSUBJECT."            },
};
static const DialogDef s_skull2_dialog = {
    .title      = "OLD BONES",
    .pages      = s_skull2_pages,
    .page_count = ARRAY_LENGTH(s_skull2_pages),
};
static const EventCmd s_ev9_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_skull2_dialog } },
};

// ============================================================
// Event 20 - End Demo Dialog
// ============================================================
static const DialogPage s_endDemo_pages[] = {
    { "END OF DEMO\nTHANKS\nFOR PLAYING!" },
    { "FIND ME\nON BLUESKY\n@BRIANENDERS\n.bsky.social" },
};
static const DialogDef s_endDemo_dialog = {
    .title      = "DUNGEON\nESCAPE",
    .pages      = s_endDemo_pages,
    .page_count = ARRAY_LENGTH(s_endDemo_pages),
};
static const EventCmd s_ev20_cmds[] = {
    { .type = CMD_CHANGE_MAP,     .change_map = { 1, 21, 9, 3 } },
};

// ============================================================
// Event 23 — Intro: wake up in cell (START event)
// Fires once when game begins
// ============================================================
static const DialogPage s_intro_pages[] = {
    { "YOU WAKE IN\nA CELL."  },
    { "YOU\nREMEMBER\nNOTHING."           },
    { "YOU ARE\nACCUSED OF\nA MURDER\nYOU DID"   },
    { "NOT COMMIT.\nYOU NEED TO" },
    { "ESCAPE!\nSTART!"             },
};
static const DialogDef s_intro_dialog = {
    .title      = "WRONGLY\nACCUSED",
    .pages      = s_intro_pages,
    .page_count = ARRAY_LENGTH(s_intro_pages),
};

static const EventCmd s_ev23_cmds[] = {
    { .type=CMD_SET_FAIL_EVENT,  .set_fail_event  = { 24             } },
    { .type=CMD_FLAG_CHECK,  .flag_check ={ FLAG_STARTGAME, -1       } },
    { .type=CMD_FLAG_CHANGE, .flag_change={ FLAG_STARTGAME, true     } },
    { .type=CMD_DIALOG,      .dialog     ={ &s_intro_dialog          } },
};

// ============================================================
// Event 24 — No key message (fall-through from key check)
// ============================================================
static const EventCmd s_ev24_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "NO EFFECT.", 20 } },
};

// ============================================================
// Event 25 — Puzzle Switch 1 (Shift pillar 3 and 4)
// Forward trigger on DECOR_SWITCH_DOWN at (0,11)
// Pillar 3 (4,15) gets shifted to (3,14)
// Pillar 4 (5,13) gets shifted to (6,14)
// ============================================================
static const EventCmd s_ev25_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_PUZZLE_SWITCH_1, 26 } }, // if FLAG_PUZZLE_SWITCH_1 is true, go to event 26
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_1, true     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 11, DECOR_SWITCH_DOWN    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 15, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 14, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 13, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 14, TILE_PILLAR          } },
};

// ============================================================
// Event 26 — Reverse Event 25
// Forward trigger on DECOR_SWITCH_DOWN at (0,11)
// Pillar 3 (4,15) gets shifted to (3,14)
// Pillar 4 (5,13) gets shifted to (6,14)
// ============================================================
static const EventCmd s_ev26_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_1, false     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 11, DECOR_SWITCH_UP    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 15, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 14, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 13, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 14, TILE_FLOOR          } },
};

// ============================================================
// Event 27 — Puzzle Switch 2 (Shift pillar 2 and 5)
// Forward trigger on DECOR_SWITCH_DOWN at (0,13)
// Pillar 2 (4,14) gets shifted to (3,13)
// Pillar 5 (5,14) gets shifted to (6,15)
// ============================================================
static const EventCmd s_ev27_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_PUZZLE_SWITCH_2, 28 } }, // if FLAG_PUZZLE_SWITCH_2 is true, go to event 27
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_2, true     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 13, DECOR_SWITCH_DOWN    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 14, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 13, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 14, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 15, TILE_PILLAR          } },
};

// ============================================================
// Event 28 — Puzzle Switch 2 Reset (Shift pillar 2 and 5)
// Forward trigger on DECOR_SWITCH_DOWN at (0,13)
// Pillar 2 (4,14) gets shifted to (3,13)
// Pillar 5 (5,14) gets shifted to (6,15)
// ============================================================
static const EventCmd s_ev28_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_2, false     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 13, DECOR_SWITCH_UP    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 14, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 13, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 14, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 15, TILE_FLOOR          } },
};

// ============================================================
// Event 29 — Puzzle Switch 3 (Shift pillar 1 and 6)
// Forward trigger on DECOR_SWITCH_DOWN at (0,15)
// Pillar 1 (4,13) gets shifted to (3,15)
// Pillar 5 (5,15) gets shifted to (6,13)
// ============================================================
static const EventCmd s_ev29_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_PUZZLE_SWITCH_3, 30 } }, // if FLAG_PUZZLE_SWITCH_2 is true, go to event 27
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_3, true     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 15, DECOR_SWITCH_DOWN    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 13, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 15, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 15, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 13, TILE_PILLAR          } },
};

static const EventCmd s_ev30_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_PUZZLE_SWITCH_3, false     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 0, 15, DECOR_SWITCH_UP    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 30    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 4, 13, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 3, 15, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 5, 15, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 6, 13, TILE_FLOOR          } },
};

static const EventCmd s_ev31_cmds[] = {
    { .type = CMD_FLAG_CHECK,    .flag_check    = { FLAG_CHEST1_10, -1      } },
    { .type = CMD_FLAG_CHANGE,   .flag_change   = { FLAG_CHEST1_10, true    } },
    { .type = CMD_SET_WEAPON,    .set_weapon    = { WEAPON_DAGGER              } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 18, 30                     } },
    { .type = CMD_DISPLAY_MESSAGE,.message      = { "DAGGER\n+4 ATK", 30  } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 6, 18, DECOR_NONE          } },
};

// ============================================================
// Event table
// ============================================================
const Event MAP1_EVENT_TABLE[] = {
    { s_ev0_cmds,  ARRAY_LENGTH(s_ev0_cmds),  EVENT_TRIGGER_STEP    },  // 0  cell step
    { s_ev1_cmds,  ARRAY_LENGTH(s_ev1_cmds),  EVENT_TRIGGER_STEP    },  // 1  haybed heal
    { s_ev2_cmds,  ARRAY_LENGTH(s_ev2_cmds),  EVENT_TRIGGER_STEP    },  // 2  skull 1 story
    { s_ev3_cmds,  ARRAY_LENGTH(s_ev3_cmds),  EVENT_TRIGGER_FORWARD },  // 3  switch 1
    { s_ev4_cmds,  ARRAY_LENGTH(s_ev4_cmds),  EVENT_TRIGGER_FORWARD },  // 4  switch 2
    { s_ev5_cmds,  ARRAY_LENGTH(s_ev5_cmds),  EVENT_TRIGGER_ITEM    },  // 5  keyhole 1
    { s_ev6_cmds,  ARRAY_LENGTH(s_ev6_cmds),  EVENT_TRIGGER_STEP    },  // 6  Chest 1 Useless Gold (18, 2)
    { s_ev7_cmds,  ARRAY_LENGTH(s_ev7_cmds),  EVENT_TRIGGER_STEP    },  // 7  Chest 2 Potion (18, 6)
    { s_ev8_cmds,  ARRAY_LENGTH(s_ev8_cmds),  EVENT_TRIGGER_STEP    },  // 8  Chest 3 Stick (25, 3)
    { s_ev9_cmds,  ARRAY_LENGTH(s_ev9_cmds),  EVENT_TRIGGER_STEP    },  // 9  skull 2 story
    { s_ev10_cmds, ARRAY_LENGTH(s_ev10_cmds), EVENT_TRIGGER_FORWARD },  // 10 hidden door switch 1
    { s_ev11_cmds, ARRAY_LENGTH(s_ev11_cmds), EVENT_TRIGGER_STEP    },  // 11 Chest 4 Key (8, 7)
    { s_ev12_cmds, ARRAY_LENGTH(s_ev12_cmds), EVENT_TRIGGER_FORWARD },  // 12 Unpassable Gate
    { s_ev13_cmds, ARRAY_LENGTH(s_ev13_cmds), EVENT_TRIGGER_ITEM    },  // 13 keyhole 2
    { s_ev14_cmds, ARRAY_LENGTH(s_ev14_cmds), EVENT_TRIGGER_STEP    },  // 14 Chest 5 Key (19, 15) new cloak
    { s_ev15_cmds, ARRAY_LENGTH(s_ev15_cmds), EVENT_TRIGGER_STEP    },  // 15 Chest 6 Cloak (25, 16) empty
    { s_ev16_cmds, ARRAY_LENGTH(s_ev16_cmds), EVENT_TRIGGER_STEP    },  // 16 Chest 7 Potion ( 9, 23) new key
    { s_ev17_cmds, ARRAY_LENGTH(s_ev17_cmds), EVENT_TRIGGER_STEP    },  // 17 Chest 8 EMPTY! (15, 19) potion
    { s_ev18_cmds, ARRAY_LENGTH(s_ev18_cmds), EVENT_TRIGGER_FORWARD },  // 18 hidden door switch 2
    { s_ev19_cmds, ARRAY_LENGTH(s_ev19_cmds), EVENT_TRIGGER_STEP    },  // 19 Chest 9 Potion (23, 19)
    { s_ev20_cmds, ARRAY_LENGTH(s_ev20_cmds), EVENT_TRIGGER_FORWARD },  // 20 End Demo
    { s_ev21_cmds, ARRAY_LENGTH(s_ev21_cmds), NO_EVENT_TRIGGER      },  // 21 step logic
    { s_ev22_cmds, ARRAY_LENGTH(s_ev22_cmds), NO_EVENT_TRIGGER      },  // 22 earthquake logic
    { s_ev23_cmds, ARRAY_LENGTH(s_ev23_cmds), NO_EVENT_TRIGGER      },  // 23 start of game
    { s_ev24_cmds, ARRAY_LENGTH(s_ev24_cmds), NO_EVENT_TRIGGER      },  // 24 key fail
    { s_ev25_cmds, ARRAY_LENGTH(s_ev25_cmds), EVENT_TRIGGER_FORWARD },  // 25 Puzzle Switch 1
    { s_ev26_cmds, ARRAY_LENGTH(s_ev26_cmds), NO_EVENT_TRIGGER      },  // 26 Puzzle Switch 1 Reset
    { s_ev27_cmds, ARRAY_LENGTH(s_ev27_cmds), EVENT_TRIGGER_FORWARD },  // 27 Puzzle Switch 2
    { s_ev28_cmds, ARRAY_LENGTH(s_ev28_cmds), NO_EVENT_TRIGGER      },  // 28 Puzzle Switch 2 Reset
    { s_ev29_cmds, ARRAY_LENGTH(s_ev29_cmds), EVENT_TRIGGER_FORWARD },  // 29 Puzzle Switch 3
    { s_ev30_cmds, ARRAY_LENGTH(s_ev30_cmds), NO_EVENT_TRIGGER      },  // 30 Puzzle Switch 3 Reset
    { s_ev31_cmds, ARRAY_LENGTH(s_ev31_cmds), EVENT_TRIGGER_STEP    },  // 31 Chest 10 secret dagger
    { s_ev32_cmds, ARRAY_LENGTH(s_ev32_cmds), NO_EVENT_TRIGGER      },  // 32 Loose Gate
    { s_ev33_cmds, ARRAY_LENGTH(s_ev33_cmds), NO_EVENT_TRIGGER      },  // 33 Loose Gate

};

const int MAP1_EVENT_COUNT = ARRAY_LENGTH(MAP1_EVENT_TABLE);