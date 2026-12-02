// FUN_02034abc - readable. matched: src/arm9/FUN_02034abc.c
/* Populate a stage slot descriptor with its primary word and four tag/mode bytes. */
#include <psz_stage_v2.h>

StageSlotDesc *StageSlotDesc_Init(StageSlotDesc *desc, u32 word_val, u32 mode_c, u32 mode_d, s8 tag_a, u8 tag_b)
{
    desc->word = word_val;
    desc->tag_a = tag_a;
    desc->tag_b = tag_b;
    desc->mode_c = mode_c;
    desc->mode_d = mode_d;
    return desc;
}
