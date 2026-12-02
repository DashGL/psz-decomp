// FUN_020b2718 - readable. matched: src/arm9/FUN_020b2718.c
/* Run room generator build steps and compact the active room queue until either step terminates. */
#include <psz_ui_v3.h>

void RoomGen_ProcessAndCompact(RoomGeneratorObj *gen)
{
    if (gen->room_queue && gen->room_table) {
        while (RoomGen_StepBuild(gen))
            if (!RoomQueue_CompactActive(gen->room_queue))
                break;
    }
}
