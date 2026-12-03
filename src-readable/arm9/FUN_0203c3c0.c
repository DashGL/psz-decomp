// FUN_0203c3c0 - readable. matched: src/arm9/FUN_0203c3c0.c
/* Construct a local player entity, bind vtables/input controller, initialize action slots, and attach world data. */
#define FB_SELF_0203C3C0
#include "psz_arm9_final_b.h"

char *LocalPlayer_Init(char *player, int source_cfg, int entity_id, void *weapon_key, int alt_key)
{
    int slot_idx, row_idx, col_idx;
    char *cursor;

    FbPlayerObj_Construct(player, source_cfg, entity_id, weapon_key, alt_key);
    FbInputCtrl_Init(FB_ADD_BYTES(player, 0x24c));
    FB_LP_PTR(player, 0) = g_FbLocalPlrVtblMain;
    FB_LP_PTR(player, 0x20) = g_FbLocalPlrVtblSub;
    FB_LP_PTR(player, 0xf0) = g_FbLocalPlrVtblIface;
    FB_LP_PTR(player, 0x24c) = g_FbLocalPlrVtblCtrl;
    FB_LP_U32(player, 0x250) = 0;
    FB_LP_U16(player, 0x254) = 0;
    FB_LP_U16(player, 0x256) = 0;
    FB_LP_U8(player, 0x258) = 0;
    FB_LP_U8(player, 0x259) = 0;
    FB_LP_U8(player, 0x25a) = 0;
    FB_LP_U8(player, 0x25b) = 0;
    FB_LP_U32(player, 0x25c) = 0;
    FB_LP_U32(player, 0x264) = 0;
    FB_LP_U32(player, 0x268) = 0;
    FB_LP_U32(player, 0x26c) = 0;
    FB_LP_U16(player, 0x27c) = 0;
    FB_LP_U32(player, 0x28c) = 0;
    FB_LP_U16(player, 0x290) = 0;
    FB_LP_U8(player, 0x292) = 0;
    FB_LP_U8(player, 0x293) = 0;
    FB_LP_U32(player, 0x294) = 0;

    FbMem_ZeroBytes(FB_ADD_BYTES(player, 0x7f8), 28);
    cursor = FB_ADD_BYTES(player, 0x814);
    do {
        FbFxDesc_Init(cursor);
        cursor += 100;
    } while (cursor < FB_CHAR_PTR(FB_ADD_BYTES(player, 0xad0)));
    FbMem_ZeroBytes(FB_ADD_BYTES(player, 0xad0), 7);

    FB_LP_U32(player, 0xafc) = ~0u;
    FB_LP_U32(player, 0xb00) = 0;
    FB_LP_U32(player, 0xb50) = 0;
    FB_LP_U32(player, 0xbac) = ~0u;
    FB_LP_U16(player, 0xd8c) = 0;
    FB_LP_U8(player, 0xd8e) = 0;
    FB_LP_U8(player, 0xd8f) = 0;
    FB_LP_U32(player, 0xd90) = 0;
    FB_LP_U32(player, 0xe18) = ~0u;
    FB_LP_U8(player, 0xe1c) = 0;
    FB_LP_U8(player, 0xe1d) = 0;
    FB_LP_U16(player, 0xe1e) = 0;
    FB_LP_U32(player, 0xe20) = 0;
    FB_LP_U32(player, 0xe24) = 0;
    FB_LP_U32(player, 0xe28) = 0;
    FB_LP_U32(player, 0xe2c) = 0;
    FB_LP_U32(player, 0x100) = 0;

    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        FB_LP_ARRAY4_U32(player, slot_idx) = 0;
    for (row_idx = 0; row_idx < 2; row_idx++) {
        for (col_idx = 0; col_idx < 3; col_idx++) {
            FB_LP_GRID_U32(player, row_idx, col_idx) = col_idx;
            FB_LP_GRID_U16(player, row_idx, col_idx) = 0;
        }
    }

    FB_LP_U32(player, 0x280) = 0;
    FB_LP_U32(player, 0x284) = 0;
    FB_LP_U32(player, 0x288) = 0;
    FB_LP_U32(player, 0xaf0) = 0;
    FB_LP_U32(player, 0xaf4) = 0;
    FB_LP_U32(player, 0xaf8) = 0;
    FbEquipKey_Clear(FB_ADD_BYTES(player, 0x2a8));
    for (row_idx = 0; row_idx < 80; row_idx++)
        FbEquipKey_Clear(FB_LP_INV_SLOT(player, row_idx));

    FB_LP_U32(player, 0x250) |= 4;
    FB_LP_U32(player, 0xf8) |= 1;
    FB_LP_U32(player, 0xf8) |= 0x08000000u;
    FbLocalPlr_InitPalette(player);
    if (g_FbLocalPlrFlag)
        FbLocalPlr_NotifyCreated(source_cfg);
    cursor = g_FbPlayerWorldPtr;
    if (cursor) {
        void *world_src = FB_LP_WORLD_SRC(cursor);

        if (world_src)
            FbLocalPlr_BindWorldSrc(FB_ADD_BYTES(player, 0xd94), world_src);
    }
    return player;
}
