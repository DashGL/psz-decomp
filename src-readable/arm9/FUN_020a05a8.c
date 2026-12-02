// FUN_020a05a8 - readable. matched: src/arm9/FUN_020a05a8.c
/* Initialize a 3-word stage action tag with tag kind 1 and two caller parameters. */
#include <psz_hud_sys.h>

void StageActionTag_Init(StageActionTag *tag_obj, u32 param_a, u32 param_b)
{
    tag_obj->tag_kind = STAGE_ACTION_TAG_DEFAULT;
    tag_obj->param_a = param_a;
    tag_obj->param_b = param_b;
}
