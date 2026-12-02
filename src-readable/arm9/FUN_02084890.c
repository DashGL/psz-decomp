// FUN_02084890 - readable. matched: src/arm9/FUN_02084890.c
/* Destroy ItemParamDB: release all 8 RelResourceSlots and delete wpneqprm_zarc. */
#include <psz_item.h>

typedef struct ZarcObject {
    void (**vtable)(struct ZarcObject *);
} ZarcObject;

void ItemParamDB_Dtor(ItemParamDB *db)
{
    int i;
    ZarcObject *zarc;

    for (i = 0; i < 8; i++)
        RelResource_Release(&db->slots[i]);
    zarc = db->wpneqprm_zarc;
    if (zarc) {
        if (zarc)
            zarc->vtable[1](zarc);
    }
}
