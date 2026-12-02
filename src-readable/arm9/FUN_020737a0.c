// FUN_020737a0 - readable. matched: src/arm9/FUN_020737a0.c
/* Initialize a ZoneCardEntry's header fields and its two embedded 16-bit strings. */
#include <psz_action_ui.h>

ZoneCardEntry *ZoneCardEntry_Ctor(ZoneCardEntry *card)
{
    card->header_a = 0;
    card->header_b = 0;
    PSZ_Str16_Init(card->name_str);
    PSZ_Str16_Init(card->note_str);
    return card;
}
