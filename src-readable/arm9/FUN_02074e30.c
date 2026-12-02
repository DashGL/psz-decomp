// FUN_02074e30 - readable. matched: src/arm9/FUN_02074e30.c
/* Update the visibility bit across all active, bound entities in the field entity pool. */
#include <psz_gameplay_v4.h>

void FieldEntityPool_SyncVisibility(FieldEntityPool *pool)
{
    s32 should_hide = Gp4_AreaIsVisibilityActive(pool->area_state) != 1;
    s32 idx;

    for (idx = 0; idx < pool->slot_count; idx++) {
        FieldEntitySlot *slot = &pool->slots[idx];
        s16 slot_flags = slot->flags;

        if ((slot_flags & FIELD_ENTITY_SLOT_ACTIVE) && (slot_flags & FIELD_ENTITY_SLOT_BOUND)) {
            FieldPropInstance *entity = slot->entity;
            if (entity) {
                if (should_hide)
                    entity->flags &= ~FIELD_ENTITY_FLAG_VISIBLE;
                else
                    entity->flags |= FIELD_ENTITY_FLAG_VISIBLE;
            }
        }
    }
}
