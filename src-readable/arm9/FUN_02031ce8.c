// FUN_02031ce8 - readable. matched: src/arm9/FUN_02031ce8.c
/* Build the active area settings struct from global defaults, applying base config and current area descriptor overrides. */
#include "psz_game_v9.h"

G9AreaSettings AreaSettings_Resolve(G9AreaSettingsMgr *mgr)
{
    G9AreaSettings resolved = g_G9DefaultAreaSettings;
    G9AreaSettings *base_cfg = mgr->base_cfg;
    G9AreaOverrideDesc *area_desc;
    s32 sub_idx;
    if (base_cfg) {
        resolved.param_00 = base_cfg->param_00;
        resolved.param_01 = base_cfg->param_01;
        resolved.param_02 = base_cfg->param_02;
        resolved.param_03 = base_cfg->param_03;
        resolved.param_04 = base_cfg->param_04;
        resolved.param_05 = base_cfg->param_05;
        resolved.param_06 = base_cfg->param_06;
        resolved.param_07 = base_cfg->param_07;
        resolved.param_08 = base_cfg->param_08;
        resolved.param_09 = base_cfg->param_09;
        resolved.param_0a = base_cfg->param_0a;
        resolved.flags_0c = base_cfg->flags_0c;
        resolved.sub_0e = base_cfg->sub_0e;
        resolved.sub_16 = base_cfg->sub_16;
    }
    area_desc = G9_AS_AREA_OVERRIDE(G9AreaEventMgr_GetActive(mgr));
    if (area_desc) {
        s8 *ov = area_desc->overrides;
        G9AreaSettings *dst = &resolved;
        if (ov[0] >= 0) dst->param_00 = ov[0];
        if (ov[1] >= 0) dst->param_01 = ov[1];
        if (ov[2] >= 0) dst->param_02 = ov[2];
        if (ov[3] >= 0) dst->param_03 = ov[3];
        if (ov[4] >= 0) dst->param_04 = ov[4];
        if (ov[5] >= 0) dst->param_05 = ov[5];
        if (ov[6] >= 0) dst->param_06 = ov[6];
        if (ov[7] >= 0) dst->param_07 = ov[7];
        if (ov[8] >= 0) dst->param_08 = ov[8];
        if (ov[9] != G9_AREA_OVERRIDE_KEEP) dst->param_09 = ov[9];
        if (ov[10] >= 0) dst->param_0a = ov[10];
        for (sub_idx = 0; sub_idx < G9_AREA_SUB8_COUNT; sub_idx++)
            if (ov[11 + sub_idx] != G9_AREA_OVERRIDE_KEEP)
                dst->sub_0e.vals[sub_idx] = ov[11 + sub_idx];
    }
    return resolved;
}
