// FUN_02083810 - readable. matched: src/arm9/FUN_02083810.c
/* Construct an AreaLightObj and populate its scalar and three default vectors. */
#include <psz_save.h>

extern VecFx32 g_AreaDefaultVec;
extern fx32 g_AreaDefaultScalar;

AreaLightObj *AreaLight_Ctor(AreaLightObj *light)
{
    AreaLight_InitBase(light, AREA_LIGHT_TYPE_DEFAULT, AREA_LIGHT_LAYER_DEFAULT, AREA_LIGHT_FLAGS_DEFAULT, 0, 0);
    light->intensity = g_AreaDefaultScalar;
    light->vec_a = g_AreaDefaultVec;
    light->vec_b = g_AreaDefaultVec;
    light->vec_c = g_AreaDefaultVec;
    return light;
}
