// FUN_020a16a8 - readable. matched: src/arm9/FUN_020a16a8.c
/* Allocate and construct a stage prop group from the supplied spawn descriptor. */
#include <psz_ui_v3.h>

void *StagePropGroup_Create(void *spawn_desc)
{
    void *group = psz_new(STAGE_PROP_GROUP_BYTES);

    if (group)
        group = StagePropGroup_Ctor(group, spawn_desc);
    return group;
}
