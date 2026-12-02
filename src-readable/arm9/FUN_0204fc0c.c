// FUN_0204fc0c - readable. matched: src/arm9/FUN_0204fc0c.c
/* Allocate, construct, and initialize a Mag effect node. */
#include <psz_stage_v3.h>

MagEffectNodeV3 *MagEffectNode_Create(void *arg_a, void *arg_b, void *arg_c, void *arg_d)
{
    MagEffectNodeV3 *node = psz_new(MAG_EFFECT_NODE_SIZE);
    if (node)
        node = MagEffectNode_Ctor(node);
    if (node)
        MagEffectNode_InitV3(node, arg_a, arg_b, arg_c, arg_d);
    return node;
}
