// FUN_0204f560 - readable. matched: src/arm9/FUN_0204f560.c
/* Validate an incoming Mag equip packet and apply the Mag equipment or spawn its equip visual effect. */
#define FB_SELF_0204F560
#include "psz_arm9_final_b.h"

void NetPacket_HandleMagEquip(char *packet)
{
    int sender_ok;
    int stats_valid = 0;
    int local_slot = FbPartyMgr_GetLocalSlot(FbPartyMgr_Get());

    if (FB_S32_AT(packet, 20) == local_slot) {
        sender_ok = 1;
        if (local_slot != FB_S8_AT(packet, 1))
            sender_ok = 0;
    } else
        sender_ok = 1;

    if (FbMagKey_HasType(packet + 4, 0) && FbMagKey_HasCategory(packet + 4, 17)) {
        int mag_id = FB_LP_U8(packet, 7);
        int mag_cat = FB_LP_U8(packet, 6);
        int word_a = FB_S32_AT(packet, 8);
        int stat_a = (word_a & (0xfe << 10)) >> 11;
        int stat_b = (word_a & (0xfe << 17)) >> 18;
        int stat_c = (word_a & 0x7f0) >> 4;
        int word_b = FB_S32_AT(packet, 12);
        int stat_d = (word_b & (0xfe << 23)) >> 24;
        int stat_sum = stat_d + (stat_c + (stat_b + stat_a));
        int synchro = ((word_a & FB_INT(0xfeu << 24)) >> 25) & 0x7f;
        int nature_0 = word_a & 0xf;
        int nature_1 = (word_b & 0x00f00000) >> 20;
        int nature_2 = (word_b & 0x000f0000) >> 16;
        int nature_3 = (word_b & 0x0000f000) >> 12;
        int nature_4 = (word_b & 0x00000f00) >> 8;
        int nature_5 = (word_b & 0x0000001c) >> 2;

        if (mag_id >= 0 && mag_id < 33 &&
            mag_cat >= 0 && mag_cat < 5 &&
            stat_sum >= 0 && stat_sum <= 100 &&
            synchro >= 0 && synchro <= 100 &&
            stat_b >= 0 && stat_b <= 100 &&
            stat_a >= 0 && stat_a <= 100 &&
            stat_c >= 0 && stat_c <= 100 &&
            stat_d >= 0 && stat_d <= 100 &&
            nature_0 >= 0 && nature_0 < 10 &&
            nature_1 >= 0 && nature_1 < 10 &&
            nature_2 >= 0 && nature_2 < 10 &&
            nature_3 >= 0 && nature_3 < 10 &&
            nature_4 >= 0 && nature_4 < 12 &&
            nature_5 >= 0 && nature_5 < 5)
            stats_valid = 1;
    }

    if (sender_ok && stats_valid) {
        u8 *actor = FbEntity_IsLocalPlayer(FB_S32_AT(packet, 20));

        if (actor) {
            if (FbPlayer_IsLocalEntity(FB_PTR(FB_S32_AT(packet, 20)))) {
                char *mag_holder = FB_LP_PTR(actor, 436);

                if (mag_holder) {
                    char *mag_fx = FB_LP_PTR(mag_holder, 20);

                    if (mag_fx) {
                        u32 fx_desc[25];
                        FbVec3U32 scale_v;

                        FbFxDesc_Init(fx_desc);
                        FB_FX_DESC_VEC3(fx_desc) = FB_FX_VEC3_OFF(mag_fx, 92);
                        FB_FX_DESC_ANGLE(fx_desc) = FB_LP_U16(actor, 192);
                        fx_desc[21] = 9;
                        scale_v.x = 2048;
                        scale_v.y = 2048;
                        scale_v.z = 2048;
                        FB_FX_VEC3_OFF(fx_desc, 44) = scale_v;
                        fx_desc[18] = 23;
                        fx_desc[19] = ~0u;
                        fx_desc[17] = 0;
                        FbEffect_Spawn(fx_desc, 0, 0);
                    }
                }
            }
            FbPlayer_EquipShield(actor, packet + 4, 0);
        } else
            FbPlayerCache_StoreMag(FB_S32_AT(packet, 20), packet + 4);
    }
}
