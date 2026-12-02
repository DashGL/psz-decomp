// FUN_020772b0 - readable. matched: src/arm9/FUN_020772b0.c
/* Map a warp portal descriptor kind (0, 3, or 4) to its quest area slot index. */
#include <psz_quest_data.h>

int QuestPortal_GetSlotIndex(QuestPortal *portal, int *out_slot)
{
    QuestPortalDesc *desc = portal->desc;

    switch (desc->kind) {
    case 0:
        *out_slot = 0;
        return 1;
    case 3:
        *out_slot = 1;
        return 1;
    case 4:
        *out_slot = 2;
        return 1;
    }
    return 0;
}
