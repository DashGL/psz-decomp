// FUN_020bf390 - readable. matched: src/arm9/FUN_020bf390.c
/* Return any allocated shape array to the global ColPool and clear both storage pair fields. */
#include <psz_engine_ext.h>

void ColStorage_Release(ColStoragePair *pair)
{
    ColShape *shapes = pair->shapes;

    if (shapes)
        ColPool_FreeShapes(ColPool_GetInstance(), shapes);
    pair->shapes = 0;
    pair->shape_count = 0;
}
