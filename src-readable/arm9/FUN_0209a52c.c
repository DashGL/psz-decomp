// FUN_0209a52c - readable. matched: src/arm9/FUN_0209a52c.c
/* Populate a stage hazard attack or heal descriptor according to the hazard action category (1..24). */
#include <psz_ui_v7.h>

void StageHazard_FillAttackDesc(StageHazardSource *src, StageHazardAttackDesc *out_desc, u32 category)
{
    if (category - 9 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        out_desc->power = src->base_power;
        return;
    }
    if (category - 11 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        out_desc->power = src->base_power;
        return;
    }
    if (category - 17 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        if (category == 17)
            out_desc->power = src->base_power;
        else
            out_desc->power = UIV7_FX32_MUL_ROUND(src->base_power, STAGE_HAZARD_SCALE_LOW);
        return;
    }
    if (category - 13 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        if (category == 13)
            out_desc->power = src->base_power;
        else
            out_desc->power = STAGE_HAZARD_FIXED_DMG_A;
        return;
    }
    if (category - 15 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        if (category == 15)
            out_desc->power = src->base_power;
        else
            out_desc->power = STAGE_HAZARD_FIXED_DMG_B;
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        out_desc->status_level = StageHazard_ResolveStatusLevel(src);
        out_desc->apply_status = 1;
        return;
    }
    if (category - 21 <= 1) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        if (category == 21)
            out_desc->power = src->base_power;
        else
            out_desc->power = UIV7_FX32_MUL_ROUND(src->base_power, STAGE_HAZARD_SCALE_HIGH);
        return;
    }
    if (category == 19) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        out_desc->power = src->base_power;
        return;
    }
    if (category == 20) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        out_desc->power = src->base_power;
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        out_desc->status_level = StageHazard_ResolveStatusLevel(src);
        out_desc->apply_status = 1;
        return;
    }
    if (category == 23) {
        UIV7_SET_HAZARD_DAMAGE(out_desc);
        out_desc->damage_flags |= 4;
        out_desc->power = src->base_power;
        return;
    }
    if (category == 24) {
        UIV7_SET_HAZARD_BASE(out_desc);
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        out_desc->status_level = STAGE_HAZARD_STATUS_ALT;
        out_desc->apply_status = 1;
        return;
    }
    if (category - 1 <= 1) {
        out_desc->mode = 1;
        out_desc->heal_flags_b |= 2;
        out_desc->heal_amount = STAGE_HAZARD_HEAL_AMOUNT;
        out_desc->heal_flags_a |= 1;
        return;
    }
    if (category - 3 <= 1) {
        UIV7_SET_HAZARD_BASE(out_desc);
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        if (category == 3)
            out_desc->status_level = StageHazard_ResolveStatusLevel(src);
        else
            out_desc->status_level = STAGE_HAZARD_STATUS_DEFAULT;
        out_desc->apply_status = 1;
        return;
    }
    if (category - 5 <= 1) {
        UIV7_SET_HAZARD_BASE(out_desc);
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        if (category == 5)
            out_desc->status_level = StageHazard_ResolveStatusLevel(src);
        else
            out_desc->status_level = STAGE_HAZARD_STATUS_DEFAULT;
        out_desc->apply_status = 1;
        return;
    }
    if (category - 7 <= 1) {
        UIV7_SET_HAZARD_BASE(out_desc);
        out_desc->status_kind = StageHazard_ResolveStatusKind(src, src->status_param);
        if (category == 7)
            out_desc->status_level = StageHazard_ResolveStatusLevel(src);
        else
            out_desc->status_level = STAGE_HAZARD_STATUS_DEFAULT;
        out_desc->apply_status = 1;
    }
}
