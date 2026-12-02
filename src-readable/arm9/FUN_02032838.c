// FUN_02032838 - readable. matched: src/arm9/FUN_02032838.c
/* Copy all four signed coordinate bytes of an AreaCoord record. */
#include <psz_scene.h>

void AreaCoord_Copy(s8 *dest, const s8 *source)
{
    dest[0] = source[0];
    dest[1] = source[1];
    dest[2] = source[2];
    dest[3] = source[3];
}
