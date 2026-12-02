// FUN_020847c8 - readable. matched: src/arm9/FUN_020847c8.c
/* Lazily open "item/wpneqprm.zarc" and load the weapon equip parameter table
 * for player_slot's weapon category into slots[player_slot + 4]. */
#include <psz_item.h>

#define g_ItemSystem       DAT_0211a500
#define kWpnEqPrmZarcPath  DAT_020fa950
extern ItemSystemState DAT_0211a500;
extern int DAT_0211a51c;
extern const char DAT_020fa950[];
extern int FUN_02078188(int);
extern int FUN_02084bf8(int *);
extern int FUN_02084cc0(int *);

void ItemParamDB_LoadPlayerWeaponEquip(int player_slot, const ItemDesc *desc)
{
    ItemParamDB *db;

    if (g_ItemSystem.param_db && FUN_02078188(player_slot)) {
        if (!FUN_02084bf8(&DAT_0211a51c) || player_slot == FUN_02084cc0(&DAT_0211a51c)) {
            db = g_ItemSystem.param_db;
            if (!db->wpneqprm_zarc) {
                void *zarc = psz_new(88);
                if (zarc)
                    zarc = ZARC_Open(zarc, kWpnEqPrmZarcPath);
                db->wpneqprm_zarc = zarc;
            }
            if (db->wpneqprm_zarc)
                RelResource_LoadFromZarc(&db->slots[player_slot + 4], db->wpneqprm_zarc, desc->category);
        }
    }
}
