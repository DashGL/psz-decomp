// FUN_02018c78 - readable. matched: src/arm9/FUN_02018c78.c
/* Unlink a specific animation object from a singly-linked G3D animation list if present. */
#include <psz_sdk_arm_v2.h>

s32 NNSi_G3dRemoveAnmObjFromList(NnsV2G3dAnmObj **list_head, NnsV2G3dAnmObj *target_anm)
{
    NnsV2G3dAnmObj *prev_anm = *list_head;
    NnsV2G3dAnmObj *next_anm;

    if (!prev_anm)
        return 0;
    if (prev_anm == target_anm) {
        *list_head = prev_anm->next;
        target_anm->next = 0;
        return 1;
    }
    next_anm = prev_anm->next;
    while (next_anm) {
        if (next_anm == target_anm) {
            prev_anm->next = next_anm->next;
            next_anm->next = 0;
            return 1;
        }
        prev_anm = next_anm;
        next_anm = next_anm->next;
    }
    return 0;
}
