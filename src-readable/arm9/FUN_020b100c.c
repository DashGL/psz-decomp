// FUN_020b100c - readable. matched: src/arm9/FUN_020b100c.c
/* Construct a Photon Blast actor, register it with the PB manager, reset audio, and start kind-specific playback. */
#include "psz_game_v10.h"

G10PhotonBlast *PhotonBlast_InitActor(G10PhotonBlast *pb, int owner_id, int slot, int kind, s16 power_val)
{
    void *pb_mgr, *owner_actor;
    int idx;

    G10_PbBaseCtor(pb, G10_PbMgrUnk);
    pb->vtable = G10_PbVtable;
    pb->model = 0;
    pb->reserved_24 = 0;
    pb->slot_id_a = 65535;
    pb->slot_id_b = 65535;
    pb->party_slot = 255;
    pb->sub_flag = 0;
    crt_clear(pb->pad_32, 2);
    pb->yaw = 0;
    pb->pitch = 0;
    pb->blast_kind = kind;
    pb->power_val = power_val;
    pb->move_speed = 2048;
    pb->scale_x = G10_PB_SCALE_ONE;
    pb->scale_y = G10_PB_SCALE_ONE;
    pb->frame_timer = 0;
    pb->active_delay = 15;
    pb->phase_aux = 0;
    pb->max_lifetime = 0;
    crt_clear(G10_AS_U8_PTR(&pb->vfx_0), 12);
    pb->reserved_90 = 0;
    pb->reserved_94 = 0;
    pb->active_target = -1;
    crt_clear(G10_AS_U8_PTR(pb->target_ids), 32);
    pb->tail_114 = 0;
    pb->tail_118 = 0;
    pb->type_tag = G10_PbTypeTag;
    pb_mgr = G10_PbMgrUnk;
    pb->owner_id = owner_id;
    pb->model = 0;
    pb->pos.x = 0;
    pb->prev_pos.x = 0;
    pb->joint_pos.x = 0;
    pb->pos.y = 0;
    pb->prev_pos.y = 0;
    pb->joint_pos.y = 0;
    pb->pos.z = 0;
    pb->prev_pos.z = 0;
    pb->joint_pos.z = 0;
    for (idx = 0; idx < 3; idx++)
        G10_PB_VFX_SLOT(pb, idx) = 0;
    for (idx = 0; idx < 8; idx++)
        pb->target_ids[idx] = -1;
    if (slot >= 0 && slot < 4)
        pb->party_slot = slot;
    G10_PbConfigureKind(pb, kind);
    if (pb_mgr) {
        G10_PbMgrRegister(pb_mgr, pb->party_slot, kind);
        pb->pb_state = 1;
    } else
        pb->pb_state = 0;
    G10_PbAudioReset(0, pb->owner_id);
    switch (kind) {
    case 1:
        G10_PbAudioPlay(58, pb->owner_id);
        break;
    case 2:
        G10_PbAudioPlay(59, pb->owner_id);
        pb->max_lifetime = 128;
        break;
    case 3:
        G10_PbAudioPlay(60, pb->owner_id);
        pb->max_lifetime = 140;
        break;
    case 4:
        owner_actor = G10_ActorFindPlayerById(pb->owner_id);
        if (owner_actor && G10_ActorGetRaceClass(owner_actor) != 4) {
            G10_PbAudioPlay(61, pb->owner_id);
            pb->max_lifetime = 186;
        } else {
            G10_PbAudioPlay(62, pb->owner_id);
            pb->max_lifetime = 181;
        }
        pb->active_delay = 0;
        break;
    }
    return pb;
}
