// FUN_020a9cf4 - readable. matched: src/arm9/FUN_020a9cf4.c
/* Dispatch actor attack/effect parameter initialization across combat modes 0..40. */
#include <psz_ui_v6.h>

void ActorHitInfo_DispatchByMode(void *actor, ActorHitParamOut *hit_out, s32 hit_mode)
{
    if (!hit_out)
        return;
    switch (hit_mode) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        UiV6_ActorHitFillStandard(actor, hit_out, hit_mode);
        break;
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
        UiV6_ActorHitFillTech(actor, hit_out, hit_mode);
        break;
    case 35:
    case 36:
    case 37:
        UiV6_ActorHitFillSpecial(actor, hit_out, hit_mode);
        break;
    case 38:
        UiV6_ActorHitFillMode38(actor, hit_out);
        break;
    case 33:
        UiV6_ActorHitFillBaseStats(actor, hit_out);
        break;
    case 34:
        UiV6_ActorHitFillHalfPower(actor, hit_out);
        break;
    case 39:
        UiV6_ActorHitFillMode39(actor, hit_out);
        break;
    case 40:
        hit_out->active_kind = 1;
        hit_out->flags |= 1u;
        break;
    default:
        UiV6_ActorHitFillStandard(actor, hit_out, hit_mode);
        break;
    }
}
