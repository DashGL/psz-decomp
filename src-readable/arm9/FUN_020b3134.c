// FUN_020b3134 - readable. matched: src/arm9/FUN_020b3134.c
/* Allocate and construct a stage debris group from the supplied spawn descriptor. */
#include <psz_ui_v3.h>

void *StageDebrisGroup_Create(void *spawn_desc)
{
    void *group = psz_new(STAGE_DEBRIS_GROUP_BYTES);

    if (group)
        group = StageDebrisGroup_Ctor(group, spawn_desc);
    return group;
}
