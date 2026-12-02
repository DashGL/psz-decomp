// FUN_020467e8 - readable. matched: src/arm9/FUN_020467e8.c
/* Look up weapon animation entry and assign its variant classification. */
#include <psz_stage_v3.h>

s32 WeaponAnim_ClassifyType(WeaponAnimSpec *spec, void *src_a, void *src_b)
{
    s32 matched = WeaponAnim_LookupTableV3(spec, src_a, src_b, 0);
    if (matched) {
        if (spec->weapon_type == WEAPON_ANIM_TYPE_RIFLE)
            spec->variant_id = WEAPON_ANIM_VARIANT_DEFAULT;
        else if (spec->weapon_type == WEAPON_ANIM_TYPE_HANDGUN)
            spec->variant_id = WEAPON_ANIM_VARIANT_HANDGUN;
        else if (spec->weapon_type == WEAPON_ANIM_TYPE_SPECIAL_A)
            spec->variant_id = WEAPON_ANIM_TYPE_SPECIAL_A;
        else if (spec->weapon_type == WEAPON_ANIM_TYPE_SPECIAL_B)
            spec->variant_id = WEAPON_ANIM_TYPE_SPECIAL_B;
        else
            spec->variant_id = WEAPON_ANIM_VARIANT_DEFAULT;
    }
    return matched;
}
