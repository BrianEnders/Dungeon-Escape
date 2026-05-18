// map2events.inc
// Event definitions for Map 2: Catacombs
// This file is #included into event.c

// ============================================================================
// MAP 2 FLAGS
// ============================================================================

typedef enum {
    // Entry
    FLAG_MAP2_ENTERED        = 30,
    
    // Switches
    FLAG_MAP2_SWITCH1        = 31,  // opens gate at (16,16)
    FLAG_MAP2_SWITCH2        = 32,  // opens gate at (22,16)
    FLAG_MAP2_SWITCH3        = 33,  // opens gate at (4,1)
    
    // Chests
    FLAG_MAP2_CHEST1         = 34,  // health potion
    FLAG_MAP2_CHEST2         = 35,  // EMPTY
    FLAG_MAP2_CHEST3         = 36,  // Page
    FLAG_MAP2_CHEST4         = 37,  // Useless Gold
    FLAG_MAP2_CHEST5         = 38,  // Dagger
    FLAG_MAP2_CHEST6         = 39,  // Key
    FLAG_MAP2_CHEST7         = 40,  // Health Potion
    FLAG_MAP2_CHEST8         = 41,  // Health potion
    FLAG_MAP2_CHEST9         = 42,  // Page
    FLAG_MAP2_CHEST10        = 43,  // Key
    FLAG_MAP2_CHEST11        = 44,  // Key
    FLAG_MAP2_CHEST12        = 45,  // Page
        
    // Keyholes
    FLAG_KEYHOLE2_1          = 46,  
    FLAG_KEYHOLE2_2          = 47, 
    FLAG_KEYHOLE2_3          = 48, 
    FLAG_KEYHOLE2_4          = 49, 
    
    // Pillar puzzle
    FLAG_MAP2_PILLAR2_1      = 50,
    FLAG_MAP2_PILLAR2_2      = 51,
    FLAG_MAP2_PILLAR2_3      = 52,
    FLAG_MAP2_PILLAR2_4      = 53,

    //NPCs
    FLAG_WARDEN_DEFEATED     = 54,
    FLAG_FREED_MAREN         = 55,
    FLAG_SUBJECT6_MAREN      = 56,
    FLAG_JOURNAL_MAREN       = 57,
    FLAG_MET_MAREN           = 58,

    //Pages Used
    FLAG_PAGE1               = 59,
    FLAG_PAGE2               = 60,
    FLAG_PAGE3               = 61,

    FLAG_BONESKEY            = 62,

} Map2Flag;

#define MAP2_START_EVENT   0

// ============================================================================
// EVENT 0-9: Entrance area, initial chests and encounters
// ============================================================================

// Event 0 — Entrance message from prison
static const EventCmd s_map2_ev0_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_ENTERED, -2           } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_ENTERED, true         } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "CATACOMBS\n \nTHE AIR\nGROWS COLD.", 30      } },
};

// Event 1 — Switch 1 (opens gate at 21,6)
static const EventCmd s_map2_ev1_cmds[] = {
    { .type=CMD_SET_FAIL_EVENT, .set_fail_event  = { 53                      } },
    { .type=CMD_FLAG_CHECK,     .flag_check   ={ FLAG_KEYHOLE2_1, -1         } },
    { .type=CMD_ITEM_CHECK,     .item_check   ={ ITEM_SLOT_KEY,   -1         } }, 
    { .type=CMD_TAKE_ITEM,      .take_item    ={ ITEM_SLOT_KEY,    1         } },
    { .type=CMD_FLAG_CHANGE,    .flag_change  ={ FLAG_KEYHOLE2_1,  true      } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 20, 12, TILE_FLOOR_R          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 20, 21, TILE_FLOOR_R          } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 21, 6, DECOR_NONE                } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "A HEAR\nA DISTANT\nNOISE.", 25               } },
};

// Event 2 — Switch 2 (opens gate at 21,4)
static const EventCmd s_map2_ev2_cmds[] = {
    { .type=CMD_SET_FAIL_EVENT, .set_fail_event  = { 53                      } },
    { .type=CMD_FLAG_CHECK,     .flag_check   ={ FLAG_KEYHOLE2_2, -1         } },
    { .type=CMD_ITEM_CHECK,     .item_check   ={ ITEM_SLOT_KEY,   -1         } }, 
    { .type=CMD_TAKE_ITEM,      .take_item    ={ ITEM_SLOT_KEY,    1         } },
    { .type=CMD_FLAG_CHANGE,    .flag_change  ={ FLAG_KEYHOLE2_2,  true      } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 15, 23, TILE_FLOOR_R          } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 21, 4, DECOR_NONE                } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "A HEAR\nA DISTANT\nNOISE.", 25               } },
};

// Event 3 — Switch 3 (opens gate at 21,2)
static const EventCmd s_map2_ev3_cmds[] = {
    { .type=CMD_SET_FAIL_EVENT, .set_fail_event  = { 53                      } },
    { .type=CMD_FLAG_CHECK,     .flag_check   ={ FLAG_KEYHOLE2_3, -1         } },
    { .type=CMD_ITEM_CHECK,     .item_check   ={ ITEM_SLOT_KEY,   -1         } }, 
    { .type=CMD_TAKE_ITEM,      .take_item    ={ ITEM_SLOT_KEY,    1         } },
    { .type=CMD_FLAG_CHANGE,    .flag_change  ={ FLAG_KEYHOLE2_3,  true      } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 21, 2, DECOR_NONE                } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "GATE\nOPENED.", 25               } },
};

// Event 4 — OLD BONES CLUE 1
static const DialogPage s_map2_dialog0_pages[] = {
    { "A SKULL LIES\nAGAINST THE\nWALL." },
    { "SCRATCHED\nIN STONE:" },
    { "'THEY TOOK\nUS BELOW.'" },
    { "'THE PALE\nFLAME BURNS\nETERNAL.'" },
};
static const DialogDef s_map2_dialog0 = {
    .title      = "OLD BONES",
    .pages      = s_map2_dialog0_pages,
    .page_count = ARRAY_LENGTH(s_map2_dialog0_pages),
};
static const EventCmd s_map2_ev4_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_map2_dialog0 } },
};

// Event 5 — NOTHING IN THE BONES
static const EventCmd s_map2_ev5_cmds[] = {
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "BONES\nCRUNCH", 30                    } }
};

// Event 6 — Chest: Health Potion
static const EventCmd s_map2_ev6_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST1, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST1, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_POTION, 1             } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 9, 30                           } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nPOTION", 30              } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 26, 8, DECOR_NONE               } },
};

// Event 7 — EMPTY CHEST!
static const EventCmd s_map2_ev7_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST2, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST2, true             } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "THE CHEST\nIS EMPTY!", 30              } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 25, 5, DECOR_NONE               } },
};

// Event 8 — Open Maren's Cell
static const EventCmd s_map2_ev8_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_MAP2_SWITCH1, -1             } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_MAP2_SWITCH1, true           } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_FREED_MAREN, true     } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 26, 0, DECOR_SWITCH_DOWN          } },
    { .type=CMD_CHANGE_DECOR,  .change_decor  ={ 16, 16, DECOR_NONE              } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "YOU HEAR\nA DISTANT\nGATE OPEN.", 30    } },
};

// Event 9 — Hidden Passage
static const EventCmd s_map2_ev9_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 16, 3, -1         } },
};

// ============================================================================
// EVENT 10-19: Mid-level exploration
// ============================================================================

// Event 10 — Chest: Maren's Journal page 2
static const EventCmd s_map2_ev10_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST3, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST3, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_PAGE, 1               } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 19, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND\nA PAGE.", 30            } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 15, 3, DECOR_NONE               } },
};

// Event 11 — Haybed: Rest point
static const EventCmd s_map2_ev11_cmds[] = {
    { .type = CMD_SET_RESPAWN                                             },
    { .type = CMD_HEAL_HP,        .heal_hp       = { -1                              } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "YOU RESTED.", 30                } },
};

// Event 12 — Maren Person Trigger
static const EventCmd s_map2_ev12_cmds[] = {
    { .type = CMD_JUMP,       .jump       = { 55           } },  // Jump to Maren Main Event
};

// Event 13 — Chest: Health Potion
static const EventCmd s_map2_ev13_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST5, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST5, true          } },
    { .type = CMD_SET_WEAPON,    .set_weapon    = { WEAPON_DAGGER              } },
    { .type = CMD_DISPLAY_ICON,  .display_icon  = { 18, 30                     } },
    { .type = CMD_DISPLAY_MESSAGE,.message      = { "FOUND A\nDAGGER\n+4 ATK", 30  } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 26, 16, DECOR_NONE              } },
};

// Event 14 BAD NO REAL 14— Haybed: Rest point
//static const EventCmd s_map2_ev14_cmds[] = {
//    { .type = CMD_SET_RESPAWN                                                         },
//    { .type = CMD_HEAL_HP,        .heal_hp       = { -1                              } },
//    { .type = CMD_DISPLAY_MESSAGE,.message       = { "YOU RESTED.", 30                } },
//};

// Event 14, 50-52 — Sliding Pillar Puzzle
static const EventCmd s_map2_ev14_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check      ={ FLAG_MAP2_PILLAR2_1, 50 } }, 
    { .type=CMD_FLAG_CHECK,   .flag_check      ={ FLAG_MAP2_PILLAR2_2, 51 } }, 
    { .type=CMD_FLAG_CHECK,   .flag_check      ={ FLAG_MAP2_PILLAR2_3, 52 } }, 
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "DOESN'T\nWORK.", 15    } },
    { .type=CMD_FLAG_CHECK,   .flag_check      ={ FLAG_MAP2_PILLAR2_4, -1 } }, 
    { .type=CMD_CHANGE_DECOR, .change_decor    ={ 27, 22, DECOR_SWITCH_DOWN    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 15    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 25, TILE_FLOOR_R          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 24, TILE_PILLAR          } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_1, true     } },
};

static const EventCmd s_map2_ev50_cmds[] = {
    { .type=CMD_CHANGE_DECOR, .change_decor    ={ 27, 22, DECOR_SWITCH_UP    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 15    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 23, TILE_PILLAR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 24, TILE_FLOOR          } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_1, false     } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_2, true     } },
};

static const EventCmd s_map2_ev51_cmds[] = {
    { .type=CMD_CHANGE_DECOR, .change_decor    ={ 27, 22, DECOR_SWITCH_DOWN    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 15    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 23, TILE_FLOOR_R          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 22, TILE_PILLAR          } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_2, false     } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_3, true     } },
};

static const EventCmd s_map2_ev52_cmds[] = {
    { .type=CMD_CHANGE_DECOR, .change_decor    ={ 27, 22, DECOR_SWITCH_UP    } },
    { .type=CMD_DISPLAY_MESSAGE, .message      ={ "YOU HEAR\nA RUMBLE.", 15    } },
    { .type=CMD_SHAKE,           .shake        ={ 6, 3                        } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 22, TILE_FLOOR          } },
    { .type=CMD_CHANGE_TILE,     .change_tile  ={ 25, 21, TILE_PILLAR          } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_3, false     } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_MAP2_PILLAR2_4, true     } },
};

// Event 15 — Chest: Key
static const EventCmd s_map2_ev15_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST6, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST6, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_KEY, 1              } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 11, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nKEY", 30                    } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 24, 26, DECOR_NONE              } },
};

// Event 16 — Chest: Health Potion
static const EventCmd s_map2_ev16_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST7, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST7, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_POTION, 1             } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 9, 30                           } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nPOTION", 30           } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 26, 26, DECOR_NONE              } },
};

// Event 17-25 — Pillar Rotation Puzzle
static const EventCmd s_map2_ev17_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 19, 24, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 19, 24, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 17, 24, TILE_PILLAR         } },
};

static const EventCmd s_map2_ev18_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 20, 24, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 20, 24, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 18, 24, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 18, 24, DECOR_NONE          } },
};
static const EventCmd s_map2_ev19_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 21, 24, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 21, 24, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 19, 24, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 19, 24, DECOR_NONE          } },
};

static const EventCmd s_map2_ev20_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 21, 25, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 21, 25, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 20, 24, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 20, 24, DECOR_NONE          } },
};

static const EventCmd s_map2_ev21_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 20, 25, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 20, 25, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 21, 24, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 21, 24, DECOR_NONE          } },
};

static const EventCmd s_map2_ev22_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 19, 25, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 19, 25, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 21, 25, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 21, 25, DECOR_NONE          } },
};
static const EventCmd s_map2_ev23_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 18, 25, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 18, 25, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 20, 25, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 20, 25, DECOR_NONE              } },
};
static const EventCmd s_map2_ev24_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 17, 25, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 17, 25, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 19, 25, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 19, 25, DECOR_NONE             } },
};
static const EventCmd s_map2_ev25_cmds[] = {
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 17, 24, TILE_FLOOR          } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 18, 24, DECOR_F_SWITCH      } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 18, 24, TILE_FLOOR         } },
    { .type=CMD_CHANGE_TILE,     .change_tile   = { 18, 25, TILE_PILLAR         } },
    { .type = CMD_CHANGE_DECOR,  .change_decor  = { 18, 25, DECOR_NONE           } },
};

// Event 26 — Chest Potion
static const EventCmd s_map2_ev26_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST8, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST8, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_POTION, 1             } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 9, 30                           } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nPOTION", 30              } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 19, 23, DECOR_NONE               } },
};

// Event 27 — Chest Page 1
static const EventCmd s_map2_ev27_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST9, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST9, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_PAGE, 1               } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 19, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND\nA PAGE.", 30            } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 22, 25, DECOR_NONE               } },
};

// Event 28 — Chest Key
static const EventCmd s_map2_ev28_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST10, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST10, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_KEY, 1              } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 11, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nKEY", 30              } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 19, 26, DECOR_NONE              } },
};

// ============================================================================
// EVENT 29-36: West wing — Hidden passage puzzle
// ============================================================================

static const EventCmd s_map2_ev29_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 9, 24, -1         } },
};
static const EventCmd s_map2_ev30_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 8, 24, -1         } },
};
static const EventCmd s_map2_ev31_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 9, 23, -1         } },
};
static const EventCmd s_map2_ev32_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 8, 23, -1         } },
};
static const EventCmd s_map2_ev33_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 7, 23, -1         } },
};
static const EventCmd s_map2_ev34_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 9, 22, -1         } },
};
static const EventCmd s_map2_ev35_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 8, 22, -1         } },
};
static const EventCmd s_map2_ev36_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 7, 22, -1         } },
};

// Event 37 — OLD BONES CLUE 2
static const DialogPage s_map2_dialog1_pages[] = {
    { "ANOTHER\nSKULL." },
    { "THE BONE IS\nSTRANGELY\nSMOOTH." },
    { "A CRUDE\nSYMBOL IS\nCARVED HERE." },
    { "SEVEN\nVERTICAL\nLINES." },
    { "A FLAME\nBENEATH." },
};
static const DialogDef s_map2_dialog1 = {
    .title      = "OLD BONES",
    .pages      = s_map2_dialog1_pages,
    .page_count = ARRAY_LENGTH(s_map2_dialog1_pages),
};
static const EventCmd s_map2_ev37_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_map2_dialog1 } },
};

// ============================================================================
// EVENT 38-42: North wing — corridor events
// ============================================================================

// Event 38-42 — North corridor placeholder events
static const EventCmd s_map2_ev38_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST11, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST11, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_KEY, 1              } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 11, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND A\nKEY", 30              } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 7, 14, DECOR_NONE              } },
};
static const EventCmd s_map2_ev39_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 7, 13, -1         } },
};
static const EventCmd s_map2_ev40_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_BONESKEY, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_BONESKEY, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_KEY, 1              } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 11, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "THE BONES\nHAS A KEY!", 30              } },
};

static const EventCmd s_map2_ev41_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_MAP2_SWITCH2, -1             } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_MAP2_SWITCH2, true           } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 7, 11, DECOR_SWITCH_DOWN          } },
    { .type=CMD_CHANGE_DECOR,  .change_decor  ={ 22, 16, DECOR_NONE              } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "YOU HEAR\nA DISTANT\nGATE OPEN.", 30    } },
};

// Event 42 — OLD BONES CLUE 3
static const DialogPage s_map2_dialog2_pages[] = {
    { "THE SKULL\nRESTS ON\nTHE FLOOR." },
    { "SCRATCHED\nWORDS:" },
    { "'THEY\nREMEMBER\nEVERYTHING.'" },
    { "'DO NOT\nLET THEM\nMAKE YOU\nFORGET.'" },
};
static const DialogDef s_map2_dialog2 = {
    .title      = "OLD BONES",
    .pages      = s_map2_dialog2_pages,
    .page_count = ARRAY_LENGTH(s_map2_dialog2_pages),
};
static const EventCmd s_map2_ev42_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_map2_dialog2 } },
};

// ============================================================================
// EVENT 43-49: Entrance area — gates and triggers
// ============================================================================

// Event 43-45 — Gate events near entrance
static const EventCmd s_map2_ev43_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 8, 1, -1         } },
};
static const EventCmd s_map2_ev44_cmds[] = {
    { .type=CMD_FLAG_CHECK,   .flag_check   ={ FLAG_MAP2_SWITCH3, -1             } },
    { .type=CMD_FLAG_CHANGE,  .flag_change  ={ FLAG_MAP2_SWITCH3, true           } },
    { .type=CMD_CHANGE_DECOR, .change_decor ={ 6, 1, DECOR_SWITCH_DOWN          } },
    { .type=CMD_CHANGE_DECOR,  .change_decor  ={ 3, 8, DECOR_NONE              } },
    { .type=CMD_DISPLAY_MESSAGE,.message    ={ "YOU HEAR\nA DISTANT\nGATE OPEN.", 30    } },
};
static const EventCmd s_map2_ev45_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "THE WAY\nIS OPEN.", 30 } },
    { .type = CMD_MOVE_PLAYER,     .move_player = { 5, 5, -1         } },
};

// Event 46-49 — Entrance environmental messages and switches
static const EventCmd s_map2_ev46_cmds[] = {
    { .type=CMD_SET_FAIL_EVENT, .set_fail_event  = { 53                      } },
    { .type=CMD_FLAG_CHECK,     .flag_check   ={ FLAG_KEYHOLE2_4, -1         } },
    { .type=CMD_ITEM_CHECK,     .item_check   ={ ITEM_SLOT_KEY,   -1         } },  // no key -> ev24
    { .type=CMD_TAKE_ITEM,      .take_item    ={ ITEM_SLOT_KEY, 1            } },
    { .type=CMD_FLAG_CHANGE,    .flag_change  ={ FLAG_KEYHOLE2_4, true       } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 6, 1, DECOR_SWITCH_DOWN                } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 3, 2, DECOR_NONE                } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "GATE\nOPENED.", 25               } },
};

static const EventCmd s_map2_ev47_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_MAP2_CHEST12, -1            } },
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MAP2_CHEST12, true          } },
    { .type = CMD_GIVE_ITEM,      .give_item     = { ITEM_SLOT_PAGE, 1               } },
    { .type = CMD_DISPLAY_ICON,   .display_icon  = { 19, 30                          } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "FOUND\nA PAGE.", 30            } },
    { .type = CMD_CHANGE_DECOR,   .change_decor  = { 1, 2, DECOR_NONE               } },
};

// Event 48 — OLD BONES CLUE 4
static const DialogPage s_map2_dialog3_pages[] = {
    { "THIS SKULL\nIS DIFFERENT." },
    { "A NAME\nETCHED IN\nTHE BONE:" },
    { "'HARLAN'" },
    { "'SUBJECT\nSIX'" },
    { "IF THERE\nWAS A\nSIXTH..." },
};
static const DialogDef s_map2_dialog3 = {
    .title      = "OLD BONES",
    .pages      = s_map2_dialog3_pages,
    .page_count = ARRAY_LENGTH(s_map2_dialog3_pages),
};
static const EventCmd s_map2_ev48_cmds[] = {
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_SUBJECT6_MAREN, true          } },
    { .type = CMD_DIALOG, .dialog = { &s_map2_dialog3 } },
};


// ============================================================
// Event 53 - End Demo Dialog
// ============================================================
static const DialogPage s_endDemo_pages2[] = {
    { "END OF\nPART TWO." },
    { "THANKS FOR\nPLAYING!" },
    { "FIND ME ON\nBLUESKY:" },
    { "@BRIANENDERS\n.bsky.social" },
};
static const DialogDef s_endDemo_dialog2 = {
    .title      = "DUNGEON\nESCAPE",
    .pages      = s_endDemo_pages2,
    .page_count = ARRAY_LENGTH(s_endDemo_pages2),
};
static const EventCmd s_map2_ev49_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_endDemo_dialog2 } },
};

static const EventCmd s_map2_ev53_cmds[] = {
    { .type=CMD_DISPLAY_MESSAGE, .message = { "NO EFFECT.", 20 } },
};

// Event 54 - Maren Gate Trigger
static const EventCmd s_map2_ev54_cmds[] = {
    { .type = CMD_JUMP,       .jump       = { 55                       } },  // Jump to Maren Main Event
};

// ============================================================
// Event 55 - Maren Intro
// ============================================================
static const DialogPage s_maren_pages1[] = {
    { "WHO...\nWHO'S THERE?" },
    { "YOU'RE NOT\nONE OF THEM." },
    { "I'M MAREN." },
    { "I WAS A\nSCRIBE FOR\nTHE CROWN." },
    { "UNTIL I\nFOUND\nDOCUMENTS..." },
    { "DOCUMENTS\nI WASN'T\nMEANT\nTO SEE." },
    { "THEY\nBROUGHT ME\nHERE." },
    { "THE ORDER\nOF THE PALE\nFLAME." },
    { "YOU DON'T\nREMEMBER\nTHEM..." },
    { "DO YOU?" },
};
static const DialogDef s_maren_dialog1 = {
    .title      = "MAREN",
    .pages      = s_maren_pages1,
    .page_count = ARRAY_LENGTH(s_maren_pages1),
};
static const EventCmd s_map2_ev55_cmds[] = {
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_MET_MAREN, 62 } },    
    { .type = CMD_FLAG_CHANGE,    .flag_change   = { FLAG_MET_MAREN, true          } },
    { .type = CMD_DIALOG, .dialog = { &s_maren_dialog1 } },
};

// ============================================================
// Event 56 - Maren Journal Item
// ============================================================
static const DialogPage s_maren_pages2[] = {
    { "YOU\nFOUND MY\nJOURNAL?" },
    { "I HID THE\nPAGES..." },
    { "BEFORE THEY\nTOOK MY\nMEMORIES." },
    { "THE ORDER\nHAS\nINFILTRATED\nTHE COURT." },
    { "JUDGES.\nADVISORS.\nEVEN THE\nROYAL GUARD." },
    { "THEY DECIDE\nWHO IS\nGUILTY." },
    { "WHO\nDISAPPEARS." },
    { "YOU WERE\nONE OF THEM\nONCE." },
    { "I KNOW YOUR\nFACE." },
};
static const DialogDef s_maren_dialog2 = {
    .title      = "MAREN",
    .pages      = s_maren_pages2,
    .page_count = ARRAY_LENGTH(s_maren_pages2),
};
static const EventCmd s_map2_ev56_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_maren_dialog2 } },
};

// ============================================================
// Event 57 - Maren Subject 6 Skull
// ============================================================
static const DialogPage s_maren_pages3[] = {
    { "YOU'RE\nSTARTING TO\nREMEMBER..." },
    { "AREN'T YOU?" },
    { "THEY CALLED\nYOU SUBJECT\nSEVEN." },
    { "THE ORDER'S\nFINEST\nSOLDIER." },
    { "UNTIL YOU\nQUESTIONED\nTHEIR\nMETHODS." },
    { "SO THEY\nERASED YOU." },
    { "FRAMED YOU\nFOR MURDER." },
    { "THE MAN YOU\n'KILLED'..." },
    { "WAS ONE OF\nTHEM." },
};
static const DialogDef s_maren_dialog3 = {
    .title      = "MAREN",
    .pages      = s_maren_pages3,
    .page_count = ARRAY_LENGTH(s_maren_pages3),
};
static const EventCmd s_map2_ev57_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_maren_dialog3 } },
};

// ============================================================
// Event 58 - Maren Subject Freed
// ============================================================
static const DialogPage s_maren_pages4[] = {
    { "YOU'RE\nFREEING ME?" },
    { "THERE'S A\nPASSAGE..." },
    { "BEHIND THE\nWARDEN'S\nCHAMBER." },
    { "IT LEADS TO\nTHE SANCTUM." },
    { "THE HEART\nOF THE ORDER." },
    { "IF YOU FACE\nTHE WARDEN..." },
    { "HE WILL\nRECOGNIZE\nYOU." },
    { "HE WAS YOUR\nCOMMANDER." },
};
static const DialogDef s_maren_dialog4 = {
    .title      = "MAREN",
    .pages      = s_maren_pages4,
    .page_count = ARRAY_LENGTH(s_maren_pages4),
};
static const EventCmd s_map2_ev58_cmds[] = {
    { .type = CMD_DIALOG, .dialog = { &s_maren_dialog4 } },
};

// ============================================================
// Event 59 - Warden Intro
// ============================================================
static const DialogPage s_warden_pages1[] = {
    { "A FIGURE\nBLOCKS YOUR\nPATH." },
    { "HEAVY ARMOR.\nPALE FLAME\nINSIGNIA." },
    { "THE WARDEN." },
    { "'SUBJECT\nSEVEN.'" },
    { "HIS VOICE\nIS CALM." },
    { "'THEY TOLD\nME YOU WERE\nEXECUTED.'" },
    { "'I SHOULD\nHAVE KNOWN\nBETTER.'" },
    { "'YOU ALWAYS\nWERE HARD TO\nKILL.'" },
    { "HE DRAWS\nHIS WEAPON." },
};
static const DialogDef s_warden_dialog1 = {
    .title      = "THE WARDEN",
    .pages      = s_warden_pages1,
    .page_count = ARRAY_LENGTH(s_warden_pages1),
};
static const EventCmd s_map2_ev59_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_WARDEN_DEFEATED, -1     } },
    { .type = CMD_DIALOG, .dialog = { &s_warden_dialog1 } },
    { .type = CMD_BATTLE,         .battle        = { ENEMY_WARDEN, 60  ,false          } },
};

// ============================================================
// Event 60 - Warden Defeted
// ============================================================
static const DialogPage s_warden_pages2[] = {
    { "THE WARDEN\nCOLLAPSES." },
    { "'THE\nARCHITECT...'" },
    { "'WAS WRONG.'" },
    { "'YOU'RE NOT\nA WEAPON\nANYMORE.'" },
    { "'YOU'RE\nFREE.'" },
    { "HE HANDS YOU\nA KEY." },
    { "'THE\nSANCTUM...'" },
    { "'IT'S WHERE\nTHEY BROKE\nYOU.'" },
    { "'MAYBE YOU\nCAN FIX IT.'" },
    { "HE CLOSES\nHIS EYES." },
};
static const DialogDef s_warden_dialog2 = {
    .title      = "THE WARDEN",
    .pages      = s_warden_pages2,
    .page_count = ARRAY_LENGTH(s_warden_pages2),
};
static const EventCmd s_map2_ev60_cmds[] = {
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_WARDEN_DEFEATED, true     } },
    { .type = CMD_DIALOG, .dialog = { &s_warden_dialog2 } },
};

static const EventCmd s_map2_ev61_cmds[] = {
    { .type = CMD_FLAG_CHECK,     .flag_check    = { FLAG_WARDEN_DEFEATED, -1     } },
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "YOU HEAR\nHEAVY\nFOOTSTEPS.", 30 } },
};

static const EventCmd s_map2_ev62_cmds[] = {
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_FREED_MAREN, 58 } },      // if freed, show stage 4
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_SUBJECT6_MAREN, 57 } },   // if found subject 6, show stage 3
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_JOURNAL_MAREN, 56 } },    // if use journal, show stage 2
    { .type = CMD_DIALOG, .dialog = { &s_maren_dialog1 } },
};

// ============================================================
// Event 63 — Use Page Main Event
// ============================================================
static const EventCmd s_map2_ev63_cmds[] = {
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_PAGE3, -2 } },      // All pages are gone, should not be here
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_PAGE2, 66 } },   // if found subject 6, show stage 3
    { .type = CMD_FLAG_CHECK, .flag_check = { FLAG_PAGE1, 65 } },    // if use journal, show stage 2
    { .type = CMD_JUMP,       .jump       = { 64             } },  // else jump intro dialog
};

// ============================================================
// Event 64 - Journal Page 1
// ============================================================
static const DialogPage s_journal_pages1[] = {
    { "'THE ORDER\nPLACES\nTHEIR OWN\nIN POWER.'" },
    { "'SUBJECT\nSEVEN\nWAS THEIR\nWEAPON.'" },
    { "'UNTIL HE\nWASN'T.'" },
};
static const DialogDef s_journal_dialog1 = {
    .title      = "JOURNAL\nFRAGMENT",
    .pages      = s_journal_pages1,
    .page_count = ARRAY_LENGTH(s_journal_pages1),
};
static const EventCmd s_map2_ev64_cmds[] = {
    { .type=CMD_TAKE_ITEM,    .take_item       = { ITEM_SLOT_PAGE,    1         } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     = { FLAG_PAGE1, true     } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     = { FLAG_JOURNAL_MAREN, true     } },
    { .type = CMD_DIALOG, .dialog = { &s_journal_dialog1 } },
};

// ============================================================
// Event 65 - Journal Page 2
// ============================================================
static const DialogPage s_journal_pages2[] = {
    { "'MEMORY\nWIPES LEAVE\nSCARRING...'" },
    { "'ON THE\nMIND.'" },
    { "'SEVEN WILL\nNEVER BE\nWHOLE.'" },
    { "'BUT HE\nMIGHT\nREMEMBER.'" },
};
static const DialogDef s_journal_dialog2 = {
    .title      = "JOURNAL\nFRAGMENT",
    .pages      = s_journal_pages2,
    .page_count = ARRAY_LENGTH(s_journal_pages2),
};
static const EventCmd s_map2_ev65_cmds[] = {
    { .type=CMD_TAKE_ITEM,  .take_item  = { ITEM_SLOT_PAGE,    1         } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_PAGE2, true     } },
    { .type = CMD_DIALOG, .dialog = { &s_journal_dialog2 } },
};

// ============================================================
// Event 66 - Journal Page 3
// ============================================================
static const DialogPage s_journal_pages3[] = {
    { "'THE WARDEN\nWAS SEVEN'S\nCOMMANDER.'" },
    { "'IF THEY\nMEET AGAIN...'" },
    { "'WHAT WILL\nHAPPEN?'" },
};
static const DialogDef s_journal_dialog3 = {
    .title      = "JOURNAL\nFRAGMENT",
    .pages      = s_journal_pages3,
    .page_count = ARRAY_LENGTH(s_journal_pages3),
};
static const EventCmd s_map2_ev66_cmds[] = {
    { .type=CMD_TAKE_ITEM,  .take_item  = { ITEM_SLOT_PAGE,    1         } },
    { .type=CMD_FLAG_CHANGE,  .flag_change     ={ FLAG_PAGE3, true     } },
    { .type = CMD_DIALOG,   .dialog     = { &s_journal_dialog3 } },
};

static const EventCmd s_map2_ev67_cmds[] = {
    { .type = CMD_DISPLAY_MESSAGE,.message       = { "RETURNED\nTO THE\nPRISON.", 25       } },
    { .type = CMD_CHANGE_MAP,     .change_map = { 0, 25, 8, 1 } },
};

// ============================================================================
// EVENT TABLE
// ============================================================================

static const Event MAP2_EVENT_TABLE[] = {
    { s_map2_ev0_cmds,  ARRAY_LENGTH(s_map2_ev0_cmds),  EVENT_TRIGGER_STEP    },  // 0  X - Enter Map
    { s_map2_ev1_cmds,  ARRAY_LENGTH(s_map2_ev1_cmds),  EVENT_TRIGGER_ITEM    },  // 1  X - Keyhole 1 - Gate 1
    { s_map2_ev2_cmds,  ARRAY_LENGTH(s_map2_ev2_cmds),  EVENT_TRIGGER_ITEM    },  // 2  X - Keyhole 2 - Gate 2
    { s_map2_ev3_cmds,  ARRAY_LENGTH(s_map2_ev3_cmds),  EVENT_TRIGGER_ITEM    },  // 3  X - Keyhole 3 - Gate 3
    { s_map2_ev4_cmds,  ARRAY_LENGTH(s_map2_ev4_cmds),  EVENT_TRIGGER_STEP    },  // 4  X - Dialog Old bones clue 1 
    { s_map2_ev5_cmds,  ARRAY_LENGTH(s_map2_ev5_cmds),  EVENT_TRIGGER_STEP    },  // 5  X - Nothing in the bones
    { s_map2_ev6_cmds,  ARRAY_LENGTH(s_map2_ev6_cmds),  EVENT_TRIGGER_STEP    },  // 6  X - Chest 1 - Potion
    { s_map2_ev7_cmds,  ARRAY_LENGTH(s_map2_ev7_cmds),  EVENT_TRIGGER_STEP    },  // 7  X - Chest 2 - Empty
    { s_map2_ev8_cmds,  ARRAY_LENGTH(s_map2_ev8_cmds),  EVENT_TRIGGER_FORWARD },  // 8  X - Switch 1 - Maran's Cell
    { s_map2_ev9_cmds,  ARRAY_LENGTH(s_map2_ev9_cmds),  EVENT_TRIGGER_FORWARD },  // 9  X - Hidden Passage (16, 3)
    { s_map2_ev10_cmds, ARRAY_LENGTH(s_map2_ev10_cmds), EVENT_TRIGGER_STEP    },  // 10 X - Chest 3 - Journal Page 2
    { s_map2_ev11_cmds, ARRAY_LENGTH(s_map2_ev11_cmds), EVENT_TRIGGER_STEP    },  // 11 X - Rest haybed
    { s_map2_ev12_cmds, ARRAY_LENGTH(s_map2_ev12_cmds), EVENT_TRIGGER_FORWARD },  // 12 X - Maren Person NPC
    { s_map2_ev13_cmds, ARRAY_LENGTH(s_map2_ev13_cmds), EVENT_TRIGGER_STEP    },  // 13 X - Chest 4 - Dagger
    { s_map2_ev14_cmds, ARRAY_LENGTH(s_map2_ev14_cmds), EVENT_TRIGGER_FORWARD },  // 14 X - Rest haybed
    { s_map2_ev15_cmds, ARRAY_LENGTH(s_map2_ev15_cmds), EVENT_TRIGGER_STEP    },  // 15 X - Chest 5 - Key
    { s_map2_ev16_cmds, ARRAY_LENGTH(s_map2_ev16_cmds), EVENT_TRIGGER_STEP    },  // 16 X - Chest 6 - Potion
    { s_map2_ev17_cmds, ARRAY_LENGTH(s_map2_ev17_cmds), EVENT_TRIGGER_STEP    },  // 17 X - Pillar rotation puzzle 1
    { s_map2_ev18_cmds, ARRAY_LENGTH(s_map2_ev18_cmds), EVENT_TRIGGER_STEP    },  // 18 X - Pillar rotation puzzle 2
    { s_map2_ev19_cmds, ARRAY_LENGTH(s_map2_ev19_cmds), EVENT_TRIGGER_STEP    },  // 19 X - Pillar rotation puzzle 3
    { s_map2_ev20_cmds, ARRAY_LENGTH(s_map2_ev20_cmds), EVENT_TRIGGER_STEP    },  // 20 X - Pillar rotation puzzle 4
    { s_map2_ev21_cmds, ARRAY_LENGTH(s_map2_ev21_cmds), EVENT_TRIGGER_STEP    },  // 21 X - Pillar rotation puzzle 5
    { s_map2_ev22_cmds, ARRAY_LENGTH(s_map2_ev22_cmds), EVENT_TRIGGER_STEP    },  // 22 X - Pillar rotation puzzle 6
    { s_map2_ev23_cmds, ARRAY_LENGTH(s_map2_ev23_cmds), EVENT_TRIGGER_STEP    },  // 23 X - Pillar rotation puzzle 7
    { s_map2_ev24_cmds, ARRAY_LENGTH(s_map2_ev24_cmds), EVENT_TRIGGER_STEP    },  // 24 X - Pillar rotation puzzle 8
    { s_map2_ev25_cmds, ARRAY_LENGTH(s_map2_ev25_cmds), EVENT_TRIGGER_STEP    },  // 25 X - Pillar rotation puzzle 9
    { s_map2_ev26_cmds, ARRAY_LENGTH(s_map2_ev26_cmds), EVENT_TRIGGER_STEP    },  // 26 X - Chest 7 - Potion
    { s_map2_ev27_cmds, ARRAY_LENGTH(s_map2_ev27_cmds), EVENT_TRIGGER_STEP    },  // 27 X - Chest 9 - Journal Page 1
    { s_map2_ev28_cmds, ARRAY_LENGTH(s_map2_ev28_cmds), EVENT_TRIGGER_STEP    },  // 28 X - Chest 10 - Key
    { s_map2_ev29_cmds, ARRAY_LENGTH(s_map2_ev29_cmds), EVENT_TRIGGER_FORWARD },  // 29 X - Hidden Passage Puzzle 1
    { s_map2_ev30_cmds, ARRAY_LENGTH(s_map2_ev30_cmds), EVENT_TRIGGER_FORWARD },  // 30 X - Hidden Passage Puzzle 2
    { s_map2_ev31_cmds, ARRAY_LENGTH(s_map2_ev31_cmds), EVENT_TRIGGER_FORWARD },  // 31 X - Hidden Passage Puzzle 3
    { s_map2_ev32_cmds, ARRAY_LENGTH(s_map2_ev32_cmds), EVENT_TRIGGER_FORWARD },  // 32 X - Hidden Passage Puzzle 4
    { s_map2_ev33_cmds, ARRAY_LENGTH(s_map2_ev33_cmds), EVENT_TRIGGER_FORWARD },  // 33 X - Hidden Passage Puzzle 5
    { s_map2_ev34_cmds, ARRAY_LENGTH(s_map2_ev34_cmds), EVENT_TRIGGER_FORWARD },  // 34 X - Hidden Passage Puzzle 6
    { s_map2_ev35_cmds, ARRAY_LENGTH(s_map2_ev35_cmds), EVENT_TRIGGER_FORWARD },  // 35 X - Hidden Passage Puzzle 7
    { s_map2_ev36_cmds, ARRAY_LENGTH(s_map2_ev36_cmds), EVENT_TRIGGER_FORWARD },  // 36 X - Hidden Passage Puzzle 8
    { s_map2_ev37_cmds, ARRAY_LENGTH(s_map2_ev37_cmds), EVENT_TRIGGER_STEP    },  // 37 X - Dialog Old bones clue 2
    { s_map2_ev38_cmds, ARRAY_LENGTH(s_map2_ev38_cmds), EVENT_TRIGGER_STEP    },  // 38 X - Chest 11 - Key
    { s_map2_ev39_cmds, ARRAY_LENGTH(s_map2_ev39_cmds), EVENT_TRIGGER_FORWARD },  // 39 X - Hidden Passage (7, 13)
    { s_map2_ev40_cmds, ARRAY_LENGTH(s_map2_ev40_cmds), EVENT_TRIGGER_STEP    },  // 40 X - Hidden Key In Bones
    { s_map2_ev41_cmds, ARRAY_LENGTH(s_map2_ev41_cmds), EVENT_TRIGGER_FORWARD },  // 41 X - Switch 2 - Gate (22, 16)
    { s_map2_ev42_cmds, ARRAY_LENGTH(s_map2_ev42_cmds), EVENT_TRIGGER_STEP    },  // 42 X - Dialog Old bones clue 3
    { s_map2_ev43_cmds, ARRAY_LENGTH(s_map2_ev43_cmds), EVENT_TRIGGER_FORWARD },  // 43 X - Hidden Passage (8, 1)
    { s_map2_ev44_cmds, ARRAY_LENGTH(s_map2_ev44_cmds), EVENT_TRIGGER_FORWARD },  // 44 X - Switch 3 - Gate (3, 8)
    { s_map2_ev45_cmds, ARRAY_LENGTH(s_map2_ev45_cmds), EVENT_TRIGGER_FORWARD },  // 45 X - Hidden Passage 
    { s_map2_ev46_cmds, ARRAY_LENGTH(s_map2_ev46_cmds), EVENT_TRIGGER_ITEM    },  // 46 X - Keyhole 4 - Treasure Gate
    { s_map2_ev47_cmds, ARRAY_LENGTH(s_map2_ev47_cmds), EVENT_TRIGGER_STEP    },  // 47 X - Chest 12 - Page 3
    { s_map2_ev48_cmds, ARRAY_LENGTH(s_map2_ev48_cmds), EVENT_TRIGGER_STEP    },  // 48 X - Dialog Old bones clue 4
    { s_map2_ev49_cmds, ARRAY_LENGTH(s_map2_ev49_cmds), EVENT_TRIGGER_STEP    },  // 49 X - End of Level 2 Dialog
    { s_map2_ev50_cmds, ARRAY_LENGTH(s_map2_ev50_cmds), EVENT_TRIGGER_STEP    },  // 50 X - Sliding Pillar Puzzle 1
    { s_map2_ev51_cmds, ARRAY_LENGTH(s_map2_ev51_cmds), EVENT_TRIGGER_STEP    },  // 51 X - Sliding Pillar Puzzle 2
    { s_map2_ev52_cmds, ARRAY_LENGTH(s_map2_ev52_cmds), EVENT_TRIGGER_STEP    },  // 52 X - Sliding Pillar Puzzle 3
    { s_map2_ev53_cmds, ARRAY_LENGTH(s_map2_ev53_cmds), NO_EVENT_TRIGGER      },  // 53 X - Item Event Fail
    { s_map2_ev54_cmds, ARRAY_LENGTH(s_map2_ev54_cmds), EVENT_TRIGGER_FORWARD },  // 54 X - Dialog Maren through gate
    { s_map2_ev55_cmds, ARRAY_LENGTH(s_map2_ev55_cmds), NO_EVENT_TRIGGER      },  // 55 X - Maren Dialog 1
    { s_map2_ev56_cmds, ARRAY_LENGTH(s_map2_ev56_cmds), NO_EVENT_TRIGGER      },  // 56 X - Maren Dialog 2
    { s_map2_ev57_cmds, ARRAY_LENGTH(s_map2_ev57_cmds), NO_EVENT_TRIGGER      },  // 57 X - Maren Dialog 3
    { s_map2_ev58_cmds, ARRAY_LENGTH(s_map2_ev58_cmds), NO_EVENT_TRIGGER      },  // 58 X - Maren Dialog 4
    { s_map2_ev59_cmds, ARRAY_LENGTH(s_map2_ev59_cmds), EVENT_TRIGGER_STEP    },  // 59 X - Warden Dialog 1 / Fight
    { s_map2_ev60_cmds, ARRAY_LENGTH(s_map2_ev60_cmds), NO_EVENT_TRIGGER      },  // 60 X - Warden Dialog 2
    { s_map2_ev61_cmds, ARRAY_LENGTH(s_map2_ev61_cmds), EVENT_TRIGGER_STEP    },  // 61 X - Warden Heavy Footsteps
    { s_map2_ev62_cmds, ARRAY_LENGTH(s_map2_ev62_cmds), NO_EVENT_TRIGGER      },  // 62 X - Maren Event Check
    { s_map2_ev63_cmds, ARRAY_LENGTH(s_map2_ev63_cmds), NO_EVENT_TRIGGER      },  // 63 X - Page Use Check
    { s_map2_ev64_cmds, ARRAY_LENGTH(s_map2_ev64_cmds), NO_EVENT_TRIGGER      },  // 64 X - Page Dialog 1
    { s_map2_ev65_cmds, ARRAY_LENGTH(s_map2_ev65_cmds), NO_EVENT_TRIGGER      },  // 65 X - Page Dialog 2
    { s_map2_ev66_cmds, ARRAY_LENGTH(s_map2_ev66_cmds), NO_EVENT_TRIGGER      },  // 66 X - Page Dialog 3
    { s_map2_ev67_cmds, ARRAY_LENGTH(s_map2_ev67_cmds), EVENT_TRIGGER_STEP    },  // 67 X - Page Dialog 3
};

#define MAP2_EVENT_COUNT ARRAY_LENGTH(MAP2_EVENT_TABLE)
