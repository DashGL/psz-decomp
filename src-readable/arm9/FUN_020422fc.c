// FUN_020422fc - readable. matched: src/arm9/FUN_020422fc.c
/* Attach resource to slot_idx, switching in place when blend-ready or recreating the slot. */
#include <psz_model3d.h>

s32 Model3D_AttachAnim(Model3D *model, s32 slot_idx, void *resource)
{
    if (resource) {
        AnimSlotCtrlBits *ctrl = MODEL3D_AS_BITS_CTRL(Model3D_GetAnimSlot(model, slot_idx));

        if (ctrl) {
            s32 can_switch = 0;
            s32 phase_ready = 0;

            if ((ctrl->flags & ANIM_SLOT_FLAG_READY) && !ctrl->phase_bits)
                phase_ready = 1;
            if (phase_ready && (ctrl->flags & ANIM_SLOT_FLAG_BLEND))
                can_switch = 1;
            if (can_switch)
                return AnimSlotCtrl_SwitchResource(MODEL3D_AS_ANIM_CTRL(ctrl), resource);
            Model3D_DetachAnim(model, slot_idx);
        }
        Model3D_CreateAnimSlot(model, resource, slot_idx);
        return 1;
    }
    return 0;
}
