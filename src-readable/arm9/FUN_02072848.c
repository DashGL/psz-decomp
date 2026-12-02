// FUN_02072848 - readable. matched: src/arm9/FUN_02072848.c
/* Set transition flag bit 2 on a follow camera controller. */
#include <psz_action_ui.h>

void FollowCamera_MarkTransitionBit(FollowCamera *cam)
{
    cam->transition.flags |= CAMERA_TRANSITION_FLAG_BIT;
}
