// FUN_020be76c - readable. matched: src/arm9/FUN_020be76c.c
/* Update body bounds and run filtered broadphase/narrowphase collision checks across three lists. */
#include "psz_upper_v7.h"

void ColWorld_StepAllPairs(UpperColWorld *world)
{
    UpperColListNode *node_a;
    UpperColListNode *node_b;
    u32 *mask_a;
    u32 *mask_b = 0;
    for (node_a = world->dynamic_list; node_a; node_a = node_a->next)
        ColBody_UpdateBounds(node_a->body);
    for (node_a = world->static_list; node_a; node_a = node_a->next)
        ColBody_UpdateBounds(node_a->body);
    for (node_a = world->trigger_list; node_a; node_a = node_a->next)
        ColBody_UpdateBounds(node_a->body);
    for (node_b = world->dynamic_list; node_b; node_b = node_b->next) {
        mask_a = node_b->body->layer_masks;
        for (node_a = node_b->next; node_a; node_a = node_a->next) {
            if (UPPER7_COLLISION_FILTER(mask_a, node_a, mask_b) && ColWorld_TestBroadphase(world, node_b, node_a))
                ColWorld_ResolveDynamicPair(world, node_b, node_a);
        }
    }
    for (node_a = world->static_list; node_a; node_a = node_a->next) {
        mask_a = node_a->body->layer_masks;
        for (node_b = world->dynamic_list; node_b; node_b = node_b->next) {
            if (UPPER7_COLLISION_FILTER(mask_a, node_b, mask_b) && ColWorld_TestBroadphase(world, node_a, node_b))
                ColWorld_ResolveStaticPair(world, node_b, node_a);
        }
        for (node_b = world->trigger_list; node_b; node_b = node_b->next) {
            if (UPPER7_COLLISION_FILTER(mask_a, node_b, mask_b) && ColWorld_TestBroadphase(world, node_a, node_b))
                ColWorld_ResolveStaticPair(world, node_b, node_a);
        }
    }
    for (node_a = world->trigger_list; node_a; node_a = node_a->next) {
        mask_a = node_a->body->layer_masks;
        for (node_b = world->dynamic_list; node_b; node_b = node_b->next) {
            if (UPPER7_COLLISION_FILTER(mask_a, node_b, mask_b) && ColWorld_TestBroadphase(world, node_a, node_b))
                ColWorld_ResolveStaticPair(world, node_a, node_b);
        }
    }
}
