// FUN_02076618 - readable. matched: src/arm9/FUN_02076618.c
/* Runtime type check: return the entity pointer if non-null and tagged with FIELD_GIMMICK_TYPE_BIT. */
#include <psz_gameplay_v4.h>

FieldGimmickBase *FieldGimmickBase_DynamicCast(FieldGimmickBase *entity)
{
    FieldGimmickBase *matched = 0;

    if (entity) {
        u32 has_bit = GP4_SELECT_BOOL(entity->type_flags & FIELD_GIMMICK_TYPE_BIT);
        if (has_bit)
            matched = entity;
    }
    return matched;
}
