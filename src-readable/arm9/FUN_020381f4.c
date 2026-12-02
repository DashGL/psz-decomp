// FUN_020381f4 - readable. matched: src/arm9/FUN_020381f4.c
/* Copy a 100-byte PlayerAppearance record via its three typed sub-blocks. */
#include <psz_player.h>

PlayerAppearanceBlocks *PlayerAppearance_Copy(PlayerAppearanceBlocks *dest,
                                              const PlayerAppearanceBlocks *source)
{
    dest->header = source->header;
    dest->colors = source->colors;
    dest->equip = source->equip;
    return dest;
}
