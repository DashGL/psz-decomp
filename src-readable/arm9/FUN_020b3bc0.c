// FUN_020b3bc0 - readable. matched: src/arm9/FUN_020b3bc0.c
/* Clear both 16-bit header fields on a ZoneCard structure. */
#include <psz_shop_ui.h>

void ZoneCard_ClearHeaders(ZoneCard *card)
{
    card->header_a = 0;
    card->header_b = 0;
}
