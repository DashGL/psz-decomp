// FUN_0204972c - readable. matched: src/arm9/FUN_0204972c.c
/* Initialize a sweeping laser beam effect, orient it to its owner, and register its collision box. */
#include "psz_arm9_final_b.h"

void EffectLaser_Init(char *laser, char *desc_in, u32 color_kind)
{
    char *owner;
    FbVec3U32 team_groups, owner_pos, zero_vel;
    u32 stage_desc[5], binding[2];
    int reach_total;

    FbFxBase_Init(laser, desc_in, 0);
    FB_LP_U32(laser, 260) = 0;
    FB_LP_U32(laser, 264) = 0;
    FB_LP_U32(laser, 268) = 0;
    FB_LP_U16(laser, 272) = 0;
    FB_LP_U16(laser, 274) = 0;
    FB_LP_U16(laser, 276) = 0;

    owner = FbEntity_LookupById(FB_LP_U32(laser, 232));
    if (owner) {
        FB_LP_U16(laser, 272) = FB_LP_U16(owner, 192);
        FB_LP_U16(laser, 274) = g_FbSinCosTable[2 * (FB_LP_U16(laser, 272) >> 4)];
        FB_LP_U16(laser, 276) = g_FbSinCosTable[2 * (FB_LP_U16(laser, 272) >> 4) + 1];
    }

    FB_LP_U16(laser, 278) = 8;
    FB_LP_U32(laser, 280) = 0;
    FB_LP_U32(laser, 284) = 0;
    FB_LP_U32(laser, 292) = 0;
    FB_LP_U32(laser, 296) = 8;
    reach_total = (FB_S32_AT(laser, 72) / FB_S32_AT(laser, 76)) * FB_S32_AT(desc_in, 92);
    FB_LP_U32(laser, 288) = reach_total / FB_S16_AT(laser, 278);
    FB_LP_U32(laser, 72) = (FB_LP_U32(laser, 296) + 30) * FB_LP_U32(laser, 76);
    FB_LP_U32(laser, 172) = 2;
    zero_vel.x = 0;
    zero_vel.y = 0;
    zero_vel.z = 0;
    FB_FX_VEC3_OFF(laser, 80) = zero_vel;

    team_groups = g_FbLaserGroupDefaults;
    if (FbEntity_IsValidPlayer(FB_LP_U32(laser, 232))) {
        team_groups.x = 1;
        team_groups.y = 6;
        FbStage_ReadInfo(stage_desc, g_FbStageCfgPtr);
        if (!FbStageInfo_IsSafeZone(stage_desc))
            FB_LP_U32(laser, 228) |= 0x400000u;
        owner = FbEntity_LookupById(FB_LP_U32(laser, 232));
        if (owner) {
            owner_pos = FB_FX_VEC3_OFF(owner, 156);
            FB_LP_U32(laser, 304) = owner_pos.x;
            FB_LP_U32(laser, 308) = owner_pos.z;
        }
    }
    if (FbEntity_IsValidAttacker(FB_LP_U32(laser, 232))) {
        team_groups.x = 2;
        team_groups.y = 1;
    }

    FbMem_ZeroBytes(binding, 8);
    binding[1] = FB_LP_U32(laser, 232);
    FbColShape_InitBox(FB_ADD_BYTES(laser, 312), FB_ADD_BYTES(laser, 304), 0, 0, 0);
    FbColDesc_Init(FB_ADD_BYTES(laser, 348));
    FbColShape_Copy(FB_ADD_BYTES(laser, 360), FB_ADD_BYTES(laser, 312));
    FB_LP_U32(laser, 356) = 4096;
    FbColDesc_SetType(FB_ADD_BYTES(laser, 348), 2);
    FB_LP_U32(laser, 304) = 0;
    FB_LP_U32(laser, 308) = 0;
    FB_LP_U32(laser, 400) = ~0u;

    if (FbEntity_IsLocalOwner(FB_INT(FB_LP_U32(laser, 232))) || FbEntity_IsPartyOwner(FB_INT(FB_LP_U32(laser, 232)))) {
        FB_LP_U32(laser, 400) = FbColSys_Register(FbColSys_Get(), FB_ADD_BYTES(laser, 348), 1, &team_groups, binding);
        FbColSys_SetEnabled(FbColSys_Get(), FB_LP_U32(laser, 400), 0);
    }
    FbFx_SetColorPreset(FB_ADD_BYTES(laser, 300), color_kind);
}
