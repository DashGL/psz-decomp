// FUN_02071870 - readable. matched: src/arm9/FUN_02071870.c
/* Non-deleting destructor for the shop camera controller. */
#include <psz_action_ui.h>

FollowCamera *ShopCamera_Dtor(FollowCamera *cam)
{
    AreaCamera_ReleaseBase(cam);
    return cam;
}
