// FUN_02049958 - readable. matched: src/arm9/FUN_02049958.c
/* Tick a laser beam effect: bind draw callback and texture, update its collision box, and dispatch hit queries. */
#define FB_SELF_02049958
#include "psz_arm9_final_b.h"

int EffectLaser_Update(char *laser)
{
    int status = FbFxBase_Tick(laser);

    if (!status && FbFxBase_IsActive(laser) && FbFxBase_IsVisible(laser)) {
        FbLaserTexKey tex_key;
        FbVec3U32 probe_pos;
        u32 hit_req[13], center[2];
        char *node_or_owner;

        if (!FB_LP_U32(laser, 260) && FB_LP_PTR(laser, 48)) {
            node_or_owner = FB_VOL_CHAR_PTR_AT(laser, 48);
            FbFxNode_SetDrawCb(node_or_owner, FB_FN_PTR(FbLaser_DrawCallback));
            FbFxNode_SetUserData(node_or_owner, laser);
            FB_LP_U32(laser, 260) = 1;
            tex_key = g_FbLaserTexKey;
            FbTexRes_LookupHandle(FB_ADD_BYTES(laser, 264), FB_ADD_BYTES(laser, 268), 20, &tex_key, 1);
        }

        if (FB_INT(FB_LP_U32(laser, 292)) < 15)
            FB_LP_U32(laser, 292) += 1;

        if (FB_LP_U32(laser, 400) != ~0u) {
            center[0] = FB_LP_U32(laser, 304) + FB_LP_U32(laser, 92);
            center[1] = FB_LP_U32(laser, 308) + FB_LP_U32(laser, 100);
            FbColShape_InitBox(FB_ADD_BYTES(laser, 312), center, FB_INT(FB_LP_U32(laser, 280) * FB_U32(FB_S16_AT(laser, 278))), FB_LP_U32(laser, 284), FB_LP_U16(laser, 272));
            FbColSys_UpdateShape(FbColSys_Get(), FB_LP_U32(laser, 400), 0, FB_ADD_BYTES(laser, 312));

            if (FB_LP_U32(laser, 228) & 0x400000u) {
                int off_x = FB_S32_AT(laser, 304), off_z = FB_S32_AT(laser, 308);
                int abs_x = off_x, abs_z, scale_fac;

                if (abs_x < 0)
                    abs_x = -abs_x;
                abs_z = off_z;
                if (abs_z < 0)
                    abs_z = -abs_z;
                scale_fac = FbMath_DivSigned(20480, abs_x + abs_z);
                probe_pos.x = center[0] + FB_U32(off_x) * FB_U32(scale_fac);
                probe_pos.y = 0;
                probe_pos.z = center[1] + FB_U32(off_z) * FB_U32(scale_fac);
                if (!FbField_QueryTile(&probe_pos, 256)) {
                    if (FB_LP_U32(laser, 228) & 0x400000u)
                        FB_LP_U32(laser, 404) = 1;
                } else if ((FB_LP_U32(laser, 228) & 0x400000u) && FB_LP_U32(laser, 404))
                    FB_LP_U32(laser, 408) = 1;
            }

            if (FB_LP_U32(laser, 152) != ~0u)
                FB_LP_U32(laser, 408) = 0;
            node_or_owner = FbEntity_LookupById(FB_LP_U32(laser, 232));
            if (node_or_owner)
                FB_LP_U8(node_or_owner, 329) = FB_LP_U32(laser, 408);

            FbHitReq_Init(hit_req);
            hit_req[0] = FB_LP_U32(laser, 232);
            hit_req[1] = FB_LP_U32(laser, 400);
            hit_req[2] = FB_LP_U32(laser, 96);
            hit_req[3] = FB_LP_U32(laser, 256);
            if (FB_S32_AT(laser, 284) <= 0)
                hit_req[12] = 1;
            FbHitReq_Dispatch(hit_req);
            if (node_or_owner)
                FB_LP_U8(node_or_owner, 329) = 0;
        }
    }
    return status;
}
