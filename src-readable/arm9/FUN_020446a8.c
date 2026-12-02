// FUN_020446a8 - readable. matched: src/arm9/FUN_020446a8.c
/* Set the owner collider-enabled flag bit. */
#include <psz_model3d.h>

void ColliderList_EnableAll(ModelPartOwner *owner)
{
    owner->vis_flags |= MODEL_OWNER_FLAG_COLLIDERS_ON;
}
