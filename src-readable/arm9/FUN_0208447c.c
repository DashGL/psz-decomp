// FUN_0208447c - readable. matched: src/arm9/FUN_0208447c.c
/* Release per-player equipped weapon parameter slots (4..7) and delete
 * item/wpneqprm.zarc if open. */
#include <psz_item.h>

#ifdef __cplusplus
struct ZarcDestructible {
    virtual void v0();
    virtual void v1();
};
#endif

#define g_ItemSystem D_0211a500
extern "C" ItemSystemState D_0211a500;

extern "C" void ItemParamDB_ReleasePlayerEquip(void)
{
    int i;
    ZarcDestructible *zarc;
    ItemParamDB *db = g_ItemSystem.param_db;

    if (db) {
        for (i = 0; i < 4; i++)
            RelResource_Release(&db->slots[i + 4]);
        zarc = (ZarcDestructible *)db->wpneqprm_zarc;
        if (zarc) {
            if (zarc)
                zarc->v1();
            db->wpneqprm_zarc = 0;
        }
    }
}
