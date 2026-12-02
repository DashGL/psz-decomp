// FUN_02034138 - readable. matched: src/arm9/FUN_02034138.c
/* Flush stage graphics subsystems and free both dynamic stage field buffers. */
#include <psz_stage_v2.h>

void StageField_ReleaseBuffers(StageFieldBuffers *field)
{
    StageGfx_FlushA();
    StageGfx_FlushB();
    field->count_a = 0;
    psz_delete_array(field->buf_a);
    field->count_b = 0;
    psz_delete_array(field->buf_b);
}
