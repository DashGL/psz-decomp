// FUN_0207734c - readable. matched: src/arm9/FUN_0207734c.c
/* Initialize a field drop point with default invalid item descriptors and the zero vector. */
#include <psz_gameplay_v4.h>

FieldDropPoint *FieldDropPoint_Init(FieldDropPoint *drop)
{
    drop->flags = 0;
    drop->item_kind = FIELD_DROP_PARAM_NONE;
    drop->item_param = FIELD_DROP_PARAM_NONE;
    drop->pos = g_VecZeroConst;
    return drop;
}
