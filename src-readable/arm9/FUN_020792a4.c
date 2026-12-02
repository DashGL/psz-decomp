// FUN_020792a4 - readable. matched: src/arm9/FUN_020792a4.c
/* Map a numeric digit and HUD font style (0..4) to its sprite glyph index. */
#include <psz_quest_data.h>

u16 QuestHud_GetGlyphIndex(void *hud, int digit, u32 style)
{
    switch (style) {
    case 0:
        return digit + 11;
    case 1:
        return digit + 21;
    case 2:
        return digit + 8;
    case 3:
        return digit + 28;
    case 4:
        return digit + 18;
    default:
        return 0;
    }
}
