// FUN_020b3bc8 - readable. matched: src/arm9/FUN_020b3bc8.c
/* Return 1 if card->header_a is zero (empty), otherwise 0. */
#include <psz_shop_ui.h>

int ZoneCard_IsEmpty(const ZoneCard *card)
{
    if (card->header_a == 0)
        return 1;
    return 0;
}
