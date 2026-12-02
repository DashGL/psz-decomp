// FUN_02090b44 - readable. matched: src/arm9/FUN_02090b44.c
/* Zero all sprite, palette, flag, and position fields of a SubHudSpriteDesc. */
#include <psz_msg_ui.h>

void SubHudSpriteDesc_Reset(SubHudSpriteDesc *desc)
{
    desc->sprite_id = 0;
    desc->palette_id = 0;
    desc->flags = 0;
    desc->pos_y = 0;
    desc->pos_x = 0;
}
