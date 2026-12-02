// FUN_020485b0 - readable. matched: src/arm9/FUN_020485b0.c
/* Return non-zero when an AuraFxOwner has a child node whose hidden flag bit is clear. */
#include <psz_combat.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 AuraFxOwner_IsChildVisible(AuraFxOwner *owner)
{
    u32 hidden_mask = AURAFX_FLAG_HIDDEN;

    return owner->child && !(owner->child->flags & hidden_mask);
}

#ifdef __cplusplus
}
#endif
