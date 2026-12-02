// FUN_02094eb8 - readable. matched: src/arm9/FUN_02094eb8.c
/* Stop the player actor sound controller and destroy any optional sub-object. */
#include <psz_msg_ui.h>

void UiPlayer_ReleaseSubObjects(UiPlayerActor *actor)
{
    void *sub_obj;

    UiActorSound_Stop(&actor->sound_ctrl);
    sub_obj = actor->optional_sub;
    if (sub_obj) {
        LocalPlayer_DestroyOptional(sub_obj);
        actor->optional_sub = 0;
    }
}
