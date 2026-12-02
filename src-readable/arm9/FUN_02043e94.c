// FUN_02043e94 - readable. matched: src/arm9/FUN_02043e94.c
/* Copy src_pos into the owner anchor position vector. */
#include <psz_model3d.h>

void ModelOwner_SetAnchorPos(ModelPartOwner *owner, const VecFx32 *src_pos)
{
    owner->anchor_pos.x = src_pos->x;
    owner->anchor_pos.y = src_pos->y;
    owner->anchor_pos.z = src_pos->z;
}
