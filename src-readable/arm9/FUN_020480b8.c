// FUN_020480b8 - readable. matched: src/arm9/FUN_020480b8.c
/* Clear or set the hidden flag bit on an AuraFxNode according to visible. */
#include <psz_combat.h>

void AuraFx_SetVisible(AuraFxNode *node, s32 visible)
{
    if (visible)
        node->flags &= ~AURAFX_FLAG_HIDDEN;
    else
        node->flags |= AURAFX_FLAG_HIDDEN;
}
