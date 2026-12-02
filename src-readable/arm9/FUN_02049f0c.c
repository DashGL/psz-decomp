// FUN_02049f0c - readable. matched: src/arm9/FUN_02049f0c.c
/* Allocate, construct, and bind a sound-and-color effect node to its parent and element color. */
#include <psz_stage_v3.h>

FxSoundColorNodeV3 *FxSoundColorNode_Create(void *parent, u32 color_idx)
{
    FxSoundColorNodeV3 *node = psz_new(FX_SOUND_COLOR_NODE_SIZE);
    if (node)
        node = FxSoundColorNode_Ctor(node);
    if (node) {
        FxSoundNode_InitFromParentV3(node, parent);
        ElementColor_GetByIndexV3(&node->elem_color, color_idx);
    }
    return node;
}
