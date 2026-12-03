// FUN_0204411c - readable. matched: src/arm9/FUN_0204411c.c
/* Allocate and initialize an enemy's runtime hitbox/part descriptor array from its static part specification table. */
#define G9_SELF_0204411C
#include "psz_game_v9.h"

void EnemyParts_BuildFromSpec(G9EnemyPartsOwner *enemy)
{
    G9EnemyPartSpecTable *spec_tbl = enemy->spec_tbl;
    s32 part_idx;
    enemy->part_count = spec_tbl->part_count;
    enemy->parts = G9_AS_PART_RUNTIME_ARR(G9Heap_AllocArray(sizeof(G9EnemyPartRuntime) * G9_AS_U32(enemy->part_count)));
    for (part_idx = 0; part_idx < enemy->part_count; part_idx++) {
        G9EnemyPartSpec *spec = &spec_tbl->specs[part_idx];
        G9EnemyPartRuntime *part = &enemy->parts[part_idx];
        part->col_handle = -1;
        part->part_idx = 0;
        part->shape_mode = 2;
        part->radius = FX32_ONE;
        part->anchor_mode = 1;
        part->model_slot = 0;
        part->bone_idx = 0;
        part->off_x = 0;
        part->off_y = 0;
        part->state_flags = 0;
        part->aux_flags = 0;
        part->part_idx = part_idx;
        switch (spec->anchor_kind) {
        case 0:
            part->anchor_mode = 0;
            break;
        case 1:
            part->anchor_mode = 1;
            break;
        case 2:
            part->anchor_mode = 2;
            part->model_slot = spec->model_slot;
            part->bone_idx = spec->bone_idx;
            break;
        }
        part->off_x = spec->off_x;
        part->off_y = spec->off_y;
        part->off_z = spec->off_z;
        switch (spec->shape_kind) {
        case 0: {
            u32 *sphere_rad = G9_AS_U32_PTR(spec->shape_data);
            part->shape_mode = 0;
            part->radius = *sphere_rad;
            break;
        }
        case 1: {
            G9PartShapeCapsule *cap = G9_AS_PART_CAPSULE(spec->shape_data);
            part->shape_mode = 1;
            part->radius = cap->radius;
            part->height = cap->height;
            part->axis_flags = cap->axis_flags;
            break;
        }
        }
        G9EnemyPart_SetHitFlag(enemy, part_idx, G9_SELECT_BOOL(spec->part_flags & G9_PART_FLAG_HIT));
        if (G9_SELECT_NZ(spec->part_flags & G9_PART_FLAG_WEAK))
            part->state_flags |= G9_PART_FLAG_WEAK;
        else
            part->state_flags &= ~G9_PART_FLAG_WEAK;
        G9EnemyPart_SetGuardFlag(enemy, part_idx, G9_SELECT_BOOL(spec->part_flags & G9_PART_FLAG_GUARD));
    }
}
