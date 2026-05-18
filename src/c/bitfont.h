// bitfont.h
#pragma once
#include "pebble.h"

typedef enum {
    JUSTIFY_LEFT   = 0,
    JUSTIFY_CENTER = 1,
    JUSTIFY_RIGHT  = 2,
    JUSTIFY_CENTERV  = 3,
} BitfontJustify;

// Renders text with \n support
// x,y is the CENTER of the whole text block when JUSTIFY_CENTER
// For JUSTIFY_LEFT/RIGHT, x is the left/right anchor, y is top of block
void bitfont_render(GBitmap *fb, const char *text,
                    int x, int y, BitfontJustify justify);

// Returns total height of a multi-line string
int bitfont_calc_height(const char *text);
                    
int  bitfont_calc_width(const char *text);