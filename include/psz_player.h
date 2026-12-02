/* Clean-room structs and symbol bridges for the Phantasy Star Zero Player
 * Resource & Animation Manager (player/player_model.zarc, player/%s_tex.zarc,
 * player/99_always.narc, player/pb_*.narc, player/*_pa*.narc).
 */
#ifndef PSZ_PLAYER_H
#define PSZ_PLAYER_H

#include <psz_core.h>

#ifdef __cplusplus
struct PlayerVirtualArchive {
    virtual ~PlayerVirtualArchive();
};
typedef PlayerVirtualArchive PlayerZarcSlot;
typedef PlayerVirtualArchive PlayerNarcSlot;
#else
typedef ZARCArchive PlayerZarcSlot;
typedef NARCArchive PlayerNarcSlot;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define PLAYER_SLOT_COUNT        4
#define PLAYER_ANIM_COUNT        22
#define PLAYER_ALWAYS_ANIM_COUNT 2
#define PLAYER_CLASS_COUNT       14
#define PLAYER_NPC_CLASS_MIN     14
#define PLAYER_NPC_CLASS_MAX     18
#define PLAYER_MODEL_COUNT       61
#define PLAYER_TEX_VARIANT_COUNT 45
#define PLAYER_WEAPON_PA_COUNT   54
#define PLAYER_ANIM_SET_LIMIT    56
#define PLAYER_PB_KIND_MIN       1
#define PLAYER_PB_KIND_LIMIT     5
#define PLAYER_HANDLE_NONE       0xffff
#define PLAYER_SLOT_INVALID      0xff
#define PLAYER_MDL_DEFAULT_CAP   0x2200
#define PLAYER_TEX_DEFAULT_CAP   0x2900
#define PLAYER_ANIM_MAX_BYTES    0x19000
#define PLAYER_PB_MAX_BYTES      0x10000
#define PLAYER_TICK_PERIOD       40
#define PLAYER_TICK_STRIDE       10u
#define PLAYER_PATH_BUF_SIZE     0x40
#define PLAYER_WIFI_HEAP_ID      7
#define PLAYER_BUF_ALIGN         16

#ifdef __cplusplus
struct PlayerAppHeaderBlock { u16 words[18]; };
struct PlayerAppColorBlock  { u8 bytes[8]; };
struct PlayerAppEquipBlock  { u32 words[14]; };

struct PlayerAppearance {
    PlayerAppHeaderBlock header;
    PlayerAppColorBlock colors;
    PlayerAppEquipBlock equip;
    inline PlayerAppearance &operator=(const PlayerAppearance &o) {
        header = o.header;
        colors = o.colors;
        equip = o.equip;
        return *this;
    }
};
#else
typedef struct PlayerAppearance {
    u8 name_str[16];          /* +0x00..+0x0f: player name string */
    u8 sub_str[16];           /* +0x10..+0x1f: secondary string */
    s8 race_body_flag;        /* +0x20: 0 with body_type==2 -> short body */
    s8 gender;                /* +0x21: 0 = male, non-zero = female */
    s8 body_type;             /* +0x22: 2 = short body candidate */
    s8 _pad23;                /* +0x23 */
    u8 class_id;              /* +0x24: 0..13 playable, 14..18 NPC */
    u8 head_variant;          /* +0x25: 0..3 */
    u8 costume_color;         /* +0x26 */
    u8 hair_color;            /* +0x27 */
    u8 skin_tone;             /* +0x28 */
    u8 _pad29[3];             /* +0x29..+0x2b */
    u32 _unk2c[3];            /* +0x2c..+0x37 */
    u16 max_hp;               /* +0x38 (+0x5c in PlayerActor) */
    u16 max_pp;               /* +0x3a (+0x5e in PlayerActor) */
    u32 _unk3c[10];           /* +0x3c..+0x63 */
} PlayerAppearance;           /* 100 (0x64) bytes */

typedef struct PlayerAppHeaderBlock { u16 words[18]; } PlayerAppHeaderBlock;
typedef struct PlayerAppColorBlock  { u8 bytes[8]; } PlayerAppColorBlock;
typedef struct PlayerAppEquipBlock  { u32 words[14]; } PlayerAppEquipBlock;

typedef struct PlayerAppearanceBlocks {
    PlayerAppHeaderBlock header;
    PlayerAppColorBlock colors;
    PlayerAppEquipBlock equip;
} PlayerAppearanceBlocks;
#endif

typedef struct PlayerAssetBuffers {
    void *mdl_buf;                          /* +0x00 (+0x1b8) */
    void *tex_buf;                          /* +0x04 (+0x1bc) */
    void *anim_bufs[PLAYER_ANIM_COUNT];     /* +0x08 (+0x1c0) */
    void *pa_table_raw;                     /* +0x60 (+0x218) */
    s32 mdl_size;                           /* +0x64 (+0x21c) */
    s32 tex_size;                           /* +0x68 (+0x220) */
} PlayerAssetBuffers;                       /* 108 (0x6c) bytes */

typedef struct PlayerResHandles {
    u16 mdl_id;                             /* +0x00 (+0x368) */
    u16 tex_id;                             /* +0x02 (+0x36a) */
    u16 anim_ids[PLAYER_ANIM_COUNT];        /* +0x04 (+0x36c) */
} PlayerResHandles;                         /* 48 (0x30) bytes */

typedef struct PlayerPAAnimParam {
    u8 data[0x98];                          /* 152 (0x98) bytes per PA/anim entry */
} PlayerPAAnimParam;

typedef struct PlayerPBAssetBufs {
    void *mdl_buf;                          /* +0x00 */
    void *anim1_buf;                        /* +0x04 */
    void *anim2_buf;                        /* +0x08 */
} PlayerPBAssetBufs;                        /* 12 (0x0c) bytes */

typedef struct PlayerPBHandles {
    u16 mdl_id;                             /* +0x00 */
    u16 anim1_id;                           /* +0x02 */
    u16 anim2_id;                           /* +0x04 */
} PlayerPBHandles;                          /* 6 bytes */

typedef struct PlayerManager {
    void *vtable;                                       /* +0x00 (0x020f8640) */
    u32 _task_base[2];                                  /* +0x04..+0x0b */
    u32 task_name;                                      /* +0x0c */
    u32 _pad10[4];                                      /* +0x10..+0x1f */
    s16 anim_loading_flag;                              /* +0x20 */
    s16 wifi_mode;                                      /* +0x22 */
    s32 frame_counter;                                  /* +0x24 */
    PlayerAppearance appearances[PLAYER_SLOT_COUNT];    /* +0x28..+0x1b7 */
    PlayerAssetBuffers slot_bufs[PLAYER_SLOT_COUNT];    /* +0x1b8..+0x367 */
    PlayerResHandles slot_handles[PLAYER_SLOT_COUNT];   /* +0x368..+0x427 */
    PlayerZarcSlot *player_model_zarc;                  /* +0x428 */
    PlayerZarcSlot *tex_zarc_slots[PLAYER_SLOT_COUNT];  /* +0x42c..+0x43b */
    PlayerNarcSlot *anim_narc_slots[PLAYER_SLOT_COUNT]; /* +0x43c..+0x44b */
    PlayerNarcSlot *always_narc;                        /* +0x44c */
    PlayerPAAnimParam *pa_tables[PLAYER_SLOT_COUNT];    /* +0x450..+0x45f */
    PlayerNarcSlot *pb_narc_slots[PLAYER_SLOT_COUNT];   /* +0x460..+0x46f */
    PlayerPBAssetBufs pb_bufs[PLAYER_SLOT_COUNT];       /* +0x470..+0x49f */
    u8 pb_kinds[PLAYER_SLOT_COUNT];                     /* +0x4a0..+0x4a3 */
    void *pb_param_raw;                                 /* +0x4a4 */
    PlayerPBHandles pb_handles[PLAYER_SLOT_COUNT];      /* +0x4a8..+0x4bf */
    void *pb_param_table;                               /* +0x4c0 */
    void *always_anim_bufs[PLAYER_ALWAYS_ANIM_COUNT];   /* +0x4c4..+0x4cb */
    u16 always_anim_handles[PLAYER_ALWAYS_ANIM_COUNT];  /* +0x4cc..+0x4cf */
    u32 slot_anim_loaded[PLAYER_SLOT_COUNT];            /* +0x4d0..+0x4df */
    u32 slot_pb_loaded[PLAYER_SLOT_COUNT];              /* +0x4e0..+0x4ef */
    u32 mdl_heap_flag[PLAYER_SLOT_COUNT];               /* +0x4f0..+0x4ff */
    u32 tex_heap_flag[PLAYER_SLOT_COUNT];               /* +0x500..+0x50f */
} PlayerManager;                                        /* 0x510 (1296) bytes */

/* PlayerManager function bridges */
#define PlayerManager_Create            FUN_0203e6d8
#define PlayerManager_Destroy           FUN_0203e70c
#define PlayerManager_LoadCharacterModel FUN_0203e72c
#define PlayerManager_GetSlotHandles    FUN_0203e910
#define PlayerManager_RegisterModelTex  FUN_0203e934
#define PlayerManager_UnregisterModelTex FUN_0203e9b0
#define PlayerManager_UnregisterAllSlots FUN_0203e9fc
#define PlayerAppearance_GetModelIndex  FUN_0203ea90
#define PlayerAppearance_GetTexIndex    FUN_0203eac4
#define PlayerAppearance_IsNPC          FUN_0203eb00
#define PlayerManager_IsSlotTickFrame   FUN_0203eb14
#define PlayerManager_GetAlwaysAnimHandle FUN_0203eb3c
#define PlayerManager_LoadAnimSync      FUN_0203eb5c
#define PlayerManager_LoadAnimAsync     FUN_0203ec54
#define PlayerManager_MountAnimAssets   FUN_0203ed5c
#define PlayerManager_FormatWeaponPAPath FUN_0203ee1c
#define PlayerManager_UnloadAnimSlot    FUN_0203eee4
#define PlayerManager_IsAnimSlotMounted FUN_0203ef54
#define PlayerManager_IsAnyAnimLoading  FUN_0203ef7c
#define PlayerManager_GetPAEntry        FUN_0203efb4
#define PlayerManager_LoadPhotonBlast   FUN_0203efe0
#define PlayerManager_UnloadPhotonBlast FUN_0203f078
#define PlayerManager_MountPhotonBlast  FUN_0203f108
#define PlayerManager_IsPBMounted       FUN_0203f1cc
#define PlayerManager_GetPBHandles      FUN_0203f1f0
#define PlayerManager_Ctor              FUN_0203f214
#define PlayerManager_Dtor              FUN_0203f564
#define PlayerManager_Delete            FUN_0203f69c
#define PlayerManager_Update            FUN_0203f7d8

extern PlayerManager *FUN_0203e6d8(int enable_wifi_heap);
extern void FUN_0203e70c(void);
extern int FUN_0203e72c(PlayerManager *mgr, PlayerAppearance *app, int slot);
extern PlayerResHandles *FUN_0203e910(PlayerManager *mgr, u32 slot);
extern void FUN_0203e934(PlayerManager *mgr, int slot);
extern void FUN_0203e9b0(PlayerManager *mgr, int slot);
extern void FUN_0203e9fc(PlayerManager *mgr);
extern int FUN_0203ea90(PlayerAppearance *app);
extern int FUN_0203eac4(PlayerAppearance *app);
extern int FUN_0203eb00(PlayerAppearance *app);
extern int FUN_0203eb14(u32 slot);
extern u32 FUN_0203eb3c(PlayerManager *mgr, int index);
extern void FUN_0203eb5c(PlayerManager *mgr, PlayerAppearance *app, int slot, int anim_set);
extern void FUN_0203ec54(PlayerManager *mgr, PlayerAppearance *app, int slot, int anim_set);
extern void FUN_0203ed5c(PlayerManager *mgr, int slot);
extern char *FUN_0203ee1c(void *unused, PlayerAppearance *app, int weapon_pa_idx);
extern void FUN_0203eee4(PlayerManager *mgr, int slot);
extern int FUN_0203ef54(PlayerManager *mgr, int slot);
extern int FUN_0203ef7c(PlayerManager *mgr);
extern PlayerPAAnimParam *FUN_0203efb4(PlayerManager *mgr, int slot, int anim_idx);
extern void FUN_0203efe0(PlayerManager *mgr, int slot, int pb_kind);
extern void FUN_0203f078(PlayerManager *mgr, int slot);
extern void FUN_0203f108(PlayerManager *mgr, int slot);
extern int FUN_0203f1cc(PlayerManager *mgr, int slot);
extern PlayerPBHandles *FUN_0203f1f0(PlayerManager *mgr, u32 slot);
extern PlayerManager *FUN_0203f214(PlayerManager *mgr, int enable_wifi_heap);
extern PlayerManager *FUN_0203f564(PlayerManager *mgr);
extern PlayerManager *FUN_0203f69c(PlayerManager *mgr);
extern void FUN_0203f7d8(PlayerManager *mgr);

/* PlayerActor / PlayerBase / LocalPlayer structs and animation bridges */
#define PLAYER_ANIM_LOAD_LOADING   2u
#define PLAYER_ANIM_LOAD_HIDDEN    3u
#define PLAYER_ANIM_LOAD_READY     4u
#define PLAYER_ANIM_LOAD_HOLDING   5u

#define PLAYER_STATE_IDLE          0u
#define PLAYER_STATE_EMOTE         7u
#define PLAYER_STATE_CAN_ACT_MAX   9u
#define PLAYER_STATE_TECH_CAST     19u
#define PLAYER_STATE_DAMAGE_MIN    20u
#define PLAYER_STATE_ANIM_WAIT     23u
#define PLAYER_STATE_ANIM_INIT     24u
#define PLAYER_STATE_EQUIP_REFRESH 25u
#define PLAYER_STATE_BLEND_COUNT   30u

#define PLAYER_TASK_FLAG_ACTIVE    0x00000001u

#define PLAYER_FLAG_LOCK_MOVE      0x00000001u
#define PLAYER_FLAG_LOCK_INPUT     0x00000002u
#define PLAYER_FLAG_INVINCIBLE     0x00000004u
#define PLAYER_FLAG_ACTION_LOCK    0x00000100u
#define PLAYER_FLAG_STATUS_EMOTE   0x00008000u
#define PLAYER_FLAG_STATUS_SHIFTA  0x00010000u
#define PLAYER_FLAG_STATUS_SLOW    0x00020000u
#define PLAYER_FLAG_STATUS_DEBAND  0x00040000u
#define PLAYER_FLAG_STATUS_JELLEN  0x00080000u
#define PLAYER_FLAG_FREEZE_INPUT   0x00800000u
#define PLAYER_FLAG_STATUS_FREEZE  0x02000000u
#define PLAYER_FLAG_SPAWN_LOCK     0x08000000u
#define PLAYER_FLAG_PENDING_IDLE   0x10000000u

#define PLAYER_LOCAL_FLAG_CAM_LOCK 0x00000001u
#define PLAYER_LOCAL_FLAG_MENU     0x00000008u

#define PLAYER_HIT_HISTORY_LEN     8u
#define PLAYER_STATUS_SLOT_COUNT   4
#define PLAYER_STATUS_EMPTY        (-1)
#define PLAYER_EQUIP_WORD_COUNT    3
#define PLAYER_EQUIP_TAG_EMPTY     0xffu
#define PLAYER_EQUIP_TAG_EMPTY_U32 0xffffffffu
#define PLAYER_WEAPON_CAT_MASK     0x0fu
#define PLAYER_ANIM_GROUP_COUNT    18
#define PLAYER_ANIM_GROUP_DEFAULT  3u
#define PLAYER_EVENT_HEAL_SYNC     38
#define PLAYER_CALLBACK_KIND_STD   1
#define PLAYER_YAW_LUT_SHIFT       4
#define PLAYER_SPEED_BOOST_SCALE   1.2
#define PLAYER_ACTION_SLOT_NONE    (~0u)

#define MODEL_DRAW_VISIBLE         1u
#define ANIM_CTRL_BLEND_ENABLE     0x20u
#define ANIM_CTRL_WEIGHT_MASK      0x0fffu
#define ANIM_CTRL_FRAMES_SHIFT     24
#define SHADOW_GROUND_OFFSET_Y     205

typedef struct Vec2Fx32 {
    fx32 x;
    fx32 y;
} Vec2Fx32;

typedef struct PlayerEquipTag {
    u8 bytes[4];
} PlayerEquipTag;

typedef struct PlayerEquipWords {
    u32 words[PLAYER_EQUIP_WORD_COUNT];
} PlayerEquipWords;

typedef struct PlayerEquipItem {
    PlayerEquipTag tag;         /* +0x00..+0x03 (0xff*4 = empty) */
    PlayerEquipWords data;      /* +0x04..+0x0f */
} PlayerEquipItem;              /* 16 (0x10) bytes */

typedef struct PlayerAnimSlotCtrl {
    u32 _unk00;                 /* +0x00 */
    u32 flags;                  /* +0x04: bit 5 = blend enable */
    u32 _unk08[8];              /* +0x08..+0x27 */
    u32 blend_word;             /* +0x28: low 12 bits weight, bits 24..31 frames */
} PlayerAnimSlotCtrl;

typedef struct PlayerModel3D {
    u32 _unk00[6];              /* +0x00..+0x17 */
    u32 draw_flags;             /* +0x18: bit 0 = visible */
    void *nns_render_obj;       /* +0x1c */
    u32 _unk20[19];             /* +0x20..+0x6b */
    VecFx32 pos;                /* +0x6c..+0x77 */
    u32 _unk78[6];              /* +0x78..+0x8f */
    MtxFx33 rot_mtx;            /* +0x90..+0xb3 */
    u16 yaw;                    /* +0xb4 */
    u16 _padb6;                 /* +0xb6 */
    u32 _unkb8[17];             /* +0xb8..+0xfb */
    u32 use_render_pos;         /* +0xfc: non-zero -> shadow follows render_pos */
} PlayerModel3D;

typedef struct PlayerEquipPart {
    u8 _pad00[0x30];            /* +0x00..+0x2f */
    PlayerModel3D *model;       /* +0x30 */
} PlayerEquipPart;

typedef struct PlayerEquipRender {
    u8 _pad00[0x14];            /* +0x00..+0x13 */
    PlayerEquipPart *left_part; /* +0x14 */
    PlayerEquipPart *right_part;/* +0x18 */
} PlayerEquipRender;

typedef struct PlayerShadowFx {
    u8 _pad00[0x5c];            /* +0x00..+0x5b */
    VecFx32 pos;                /* +0x5c..+0x67 */
} PlayerShadowFx;

typedef struct PlayerAnimBlendTable {
    u8 frames[PLAYER_STATE_BLEND_COUNT];
} PlayerAnimBlendTable;

struct PlayerActor;
typedef void (*PlayerActorFn)(struct PlayerActor *);
typedef int (*PlayerActorPredFn)(struct PlayerActor *);
typedef u32 (*PlayerActorQueryFn)(struct PlayerActor *);

typedef struct PlayerActorVtable {
    PlayerActorFn _slot0;              /* +0x00 (0) */
    PlayerActorFn destroy;             /* +0x04 (1) */
    PlayerActorFn _slots2_22[21];      /* +0x08..+0x5b (2..22) */
    PlayerActorFn clear_cam_lock;      /* +0x5c (23) */
    PlayerActorFn _slots24_38[15];     /* +0x60..+0x9b (24..38) */
    PlayerActorPredFn can_interact;    /* +0x9c (39) */
    PlayerActorFn _slots40_51[12];     /* +0xa0..+0xcf (40..51) */
    PlayerActorQueryFn get_action_slot;/* +0xd0 (52) */
} PlayerActorVtable;

typedef struct PlayerActor {
    PlayerActorVtable *vtable;  /* +0x000 */
    u32 task_flags;             /* +0x004 */
    u8 _pad008[0x1c];           /* +0x008..+0x023 */
    PlayerAppearance appearance;/* +0x024..+0x087 (100 bytes) */
    u32 _pad088;                /* +0x088 */
    PlayerModel3D *model;       /* +0x08c */
    PlayerResHandles *res_handles; /* +0x090 */
    u16 mdl_handle;             /* +0x094 */
    u16 tex_handle;             /* +0x096 */
    u8 slot_index;              /* +0x098 */
    u8 _pad099[3];              /* +0x099..+0x09b */
    VecFx32 pos;                /* +0x09c..+0x0a7 */
    VecFx32 prev_pos;           /* +0x0a8..+0x0b3 */
    VecFx32 render_pos;         /* +0x0b4..+0x0bf */
    u16 yaw;                    /* +0x0c0 */
    u16 move_yaw;               /* +0x0c2 */
    s32 weapon_kind;            /* +0x0c4 */
    s32 pa_slot;                /* +0x0c8 */
    s32 anim_bank_id;           /* +0x0cc */
    s32 anim_index;             /* +0x0d0 */
    s32 anim_speed;             /* +0x0d4 */
    s32 _unk0d8;                /* +0x0d8 */
    s32 model_scale_y;          /* +0x0dc */
    PlayerShadowFx *shadow_fx;  /* +0x0e0 */
    s32 anim_hold_timer;        /* +0x0e4 */
    u32 anim_load_state;        /* +0x0e8 */
    u16 always_anim_handle;     /* +0x0ec */
    u16 _pad0ee;                /* +0x0ee */
    void *sub_vtable;           /* +0x0f0 */
    u32 _unk0f4;                /* +0x0f4 */
    u32 actor_flags;            /* +0x0f8 */
    s32 player_id;              /* +0x0fc */
    u32 move_speed;             /* +0x100 */
    u32 _unk104;                /* +0x104 */
    s32 base_move_speed;        /* +0x108 */
    u32 _unk10c;                /* +0x10c */
    VecFx32 knockback_vel;      /* +0x110..+0x11b */
    u8 _pad11c[0x1c];           /* +0x11c..+0x137 */
    s16 idle_timer;             /* +0x138 */
    u8 _pad13a[0x09];           /* +0x13a..+0x142 */
    u8 mag_equip_type;          /* +0x143 */
    u8 _pad144[0x08];           /* +0x144..+0x14b */
    u16 ground_zone_id;         /* +0x14c */
    u16 hp;                     /* +0x14e */
    u16 pp;                     /* +0x150 */
    u16 _unk152;                /* +0x152 */
    u16 pb_gauge;               /* +0x154 */
    u16 _unk156;                /* +0x156 */
    u8 status_timers[0x28];     /* +0x158..+0x17f */
    PlayerEquipItem weapon_item;/* +0x180..+0x18f */
    u8 _pad190[0x20];           /* +0x190..+0x1af */
    PlayerEquipRender *weapon_render; /* +0x1b0 */
    PlayerEquipRender *mag_render;    /* +0x1b4 */
    u8 _pad1b8[0x0c];           /* +0x1b8..+0x1c3 */
    void *aura_fx;              /* +0x1c4 */
    u8 _pad1c8[0x0c];           /* +0x1c8..+0x1d3 */
    s32 status_ids[PLAYER_STATUS_SLOT_COUNT]; /* +0x1d4..+0x1e3 */
    u8 status_levels[PLAYER_STATUS_SLOT_COUNT]; /* +0x1e4..+0x1e7 */
    u8 pending_emote[4];        /* +0x1e8..+0x1eb */
    u32 shifta_power;           /* +0x1ec */
    u32 deband_power;           /* +0x1f0 */
    u16 pending_heal_hp;        /* +0x1f4 */
    u16 pending_heal_pp;        /* +0x1f6 */
    u32 buff_duration;          /* +0x1f8 */
    u8 _pad1fc[0x10];           /* +0x1fc..+0x20b */
    s32 action_param_b;         /* +0x20c */
    s32 action_param_a;         /* +0x210 */
    s32 action_param_c;         /* +0x214 */
    u32 hit_history[PLAYER_HIT_HISTORY_LEN]; /* +0x218..+0x237 */
    u32 attack_callback;        /* +0x238 */
    u32 _unk23c;                /* +0x23c */
    u32 state;                  /* +0x240 */
    u8 hit_history_dirty;       /* +0x244 */
    u8 _pad245[2];              /* +0x245..+0x246 */
    u8 net_buff_dirty;          /* +0x247 */
    u32 _unk248[2];             /* +0x248..+0x24f */
    u32 local_flags;            /* +0x250 */
} PlayerActor;

#define PlayerBase_TeleportVec          FUN_02037ff0
#define PlayerBase_TeleportPos          FUN_02038000
#define PlayerBase_SetPos               FUN_0203807c
#define PlayerBase_SetYaw               FUN_02038084
#define PlayerModel_SetYaw              FUN_020380a8
#define PlayerBase_ReleaseModel         FUN_02038154
#define PlayerBase_ReleaseResHandles    FUN_0203819c
#define PlayerAppearance_Copy           FUN_020381f4
#define PlayerBase_StartAnimBankLoad    FUN_02038404
#define PlayerBase_GetPAAnimEntry       FUN_020384a4
#define PlayerBase_PlayBlendAnim        FUN_020384e4
#define PlayerBase_PlayBankAnim         FUN_020385b4
#define PlayerBase_SetAnimSpeed         FUN_0203865c
#define PlayerBase_SetAnimLoop          FUN_020386b4
#define PlayerBase_PlayAlwaysAnim       FUN_02038700
#define PlayerBase_IsAnimPlaying        FUN_02038774
#define PlayerBase_IsAnimBankLoading    FUN_020387ac
#define PlayerBase_UpdateAnimAndPos     FUN_02038e40
#define PlayerActor_MarkTaskActive      FUN_02038ff0
#define PlayerActor_GetDefaultZero      FUN_02038ffc
#define PlayerActor_SetHitHistory       FUN_02039038
#define PlayerActor_SetAttackCallback   FUN_02039050
#define PlayerActor_DestroyOptional     FUN_02039058
#define PlayerActor_SetInputFrozen      FUN_02039068
#define PlayerActor_IsInAnimLoadState   FUN_020390f4
#define PlayerActor_TryPlayBlendAnim    FUN_02039108
#define PlayerActor_TryPlayBankAnim     FUN_02039140
#define PlayerActor_TrySetAnimSpeed     FUN_020391a0
#define PlayerActor_TrySetAnimLoop      FUN_020391cc
#define PlayerActor_PlayAlwaysAnim      FUN_020391f8
#define PlayerActorSub_ResolveOwner     FUN_02039200
#define PlayerEquipItem_Copy            FUN_02039534
#define PlayerEquipItem_Clear           FUN_0203955c
#define Vec2Fx32_MagSq                  FUN_0203a1bc
#define PlayerEquipItem_IsEmpty         FUN_0203a1fc
#define PlayerActor_OnSlot50NoOp        FUN_0203a590
#define PlayerActor_UnequipMag          FUN_0203a9a4
#define PlayerActor_GetWeaponCategory   FUN_0203a9d4
#define PlayerActor_OnEquipNoOp         FUN_0203aa54
#define PlayerActor_SetGroundZone       FUN_0203ad60
#define PlayerActor_InitGroundZone      FUN_0203ae04
#define PlayerActor_IsDead              FUN_0203ae60
#define PlayerActor_IsControlLocked     FUN_0203ae60
#define PlayerActor_AddKnockbackVel     FUN_0203ae74
#define PlayerActor_IsInActiveState     FUN_0203aecc
#define PlayerActor_CreateCallback      FUN_0203b3b4
#define PlayerActor_IsInvincible        FUN_0203b3c8
#define PlayerActor_IsCastingTech       FUN_0203b3e4
#define PlayerActor_IsInDamageState     FUN_0203b3f8
#define PlayerActor_IsBusyCombatState   FUN_0203b41c
#define PlayerActor_OnUpdateNoOp        FUN_0203b56c
#define PlayerActor_CanReceiveJellen    FUN_0203b674
#define PlayerActor_CanMoveFree         FUN_0203b694
#define PlayerActor_IsInCityArea        FUN_0203b6c4
#define PlayerActor_CountActiveStatuses FUN_0203b820
#define PlayerActor_SumStatusLevels     FUN_0203b874
#define PlayerActor_ClearAuraFx         FUN_0203b92c
#define PlayerActor_ApplyPendingEmote   FUN_0203bad8
#define PlayerActor_ApplyShifta         FUN_0203bb14
#define PlayerActor_ApplySlow           FUN_0203bb38
#define PlayerActor_ApplyFreeze         FUN_0203bb68
#define PlayerActor_ApplyDeband         FUN_0203bb88
#define PlayerActor_ApplyJellen         FUN_0203bbac
#define PlayerActor_QueueHealSync       FUN_0203bbdc
#define PlayerActor_RestoreFullStats    FUN_0203bbfc
#define PlayerActor_RestoreAreaStats    FUN_0203bc28
#define PlayerActor_ClearPBGauge        FUN_0203bca0
#define PlayerActor_GetWeaponAnimGroup  FUN_0203bcac
#define PlayerActor_GetEffectiveSpeed   FUN_0203bee0
#define PlayerActor_QueryPartySlot      FUN_0203bf3c
#define PlayerActor_HasActionSlot       FUN_0203bf68
#define PlayerActor_SetActionParams     FUN_0203c15c
#define PlayerActor_IsEvenActionCode    FUN_0203c19c
#define PlayerActor_MapKindToIndex      FUN_0203c2c8
#define LocalPlayer_DestroyOptional     FUN_0203c824
#define LocalPlayer_CanAcceptAction     FUN_0203cfe0
#define LocalPlayer_ResetIdleIfActive   FUN_0203d010
#define LocalPlayer_CanInteract         FUN_0203d27c
#define LocalPlayer_UnlockControl       FUN_0203ddfc
#define LocalPlayer_ClearCameraLock     FUN_0203e3a8
#define LocalPlayer_GetActorType        FUN_0203e5a0
#define PlayerActor_EnterIdleState      FUN_0206f090
#define PlayerActor_StopAndIdle         FUN_020946a0

#define Model3D_GetAnimSlot             FUN_0204225c
#define Model3D_DetachAnim              FUN_02042358
#define Model3D_IsAnimFinished          FUN_02042418
#define Model3D_SetAnimSpeed            FUN_020424fc
#define Model3D_SetRotYFromSinCos       FUN_0205abac
#define ResMgr_DestroyModel             FUN_02033db0
#define ResMgr_AttachAnimByHandle       FUN_02033dec
#define ResMgr_ReleaseModelSlot         FUN_02033fcc
#define RenderObj_SetGroundZone         FUN_0201d37c
#define RenderObj_SetEquipGroundZone    FUN_0201d120
#define MagMgr_GetInstance              FUN_0204f3b8
#define MagMgr_ReleaseRender            FUN_0204f458
#define CallbackObj_Create              FUN_02050018
#define AuraFx_Stop                     FUN_0204b3ac
#define AuraFx_Destroy                  FUN_0204b4d4
#define PlayerEvent_Send                FUN_020437d8
#define StatusTimers_Reset              FUN_0207f4fc
#define RunSpeedMode_IsNormal           FUN_020513dc
#define PartyMgr_GetSlotByPlayerId      FUN_02085880
#define PlayerActor_IsSubHidden         FUN_020390d4
#define rt_i32_to_f64                   FUN_020088f4
#define rt_f64_mul                      FUN_02008970
#define rt_f64_to_i32                   FUN_0200881c
#define SceneCol_QueryFloor             FUN_02034b8c
#define VecFx32_Assign                  FUN_02034680
#define GroundZone_QueryCurrent         FUN_02041bb8
#define PartySync_UpdatePlayerList      FUN_020859a8
#define NetSync_SendPlayerState         FUN_0208d638
#define Task_Dtor                       FUN_020b9e28
#define psz_alloc_zero                  FUN_020ba918
#define psz_free_obj                    FUN_020ba940

#define g_GroundZoneMgr                 DAT_02108d64
#define g_SceneCollisionMgr             DAT_02108cf0
#define g_PlayerAnimBlendTable          DAT_020ed19c
#define g_NetPlayerSyncBuf              UNK_0211a5c4
#define g_SinCosTable                   D_020ed83c
#define g_ResMgrAlias                   D_02108c84
#define g_PlayerManagerAlias            D_02108d08
#define g_PlayerCallbackEntry           DAT_020703e1
#define g_QuestSessionState             DAT_0211a3c4
#define g_WeaponAnimGroupTable          G_020ED1BC
#define g_RunSpeedModeCtx               DAT_0210e24c

extern void FUN_02037ff0(PlayerActor *actor, const VecFx32 *pos);
extern void FUN_02038000(PlayerActor *actor, fx32 x, fx32 y, fx32 z);
extern void FUN_0203807c(PlayerModel3D *model, fx32 x, fx32 y, fx32 z);
extern void FUN_02038084(PlayerActor *actor, u16 angle);
extern void FUN_020380a8(PlayerModel3D *model, u32 angle);
extern void FUN_02038154(PlayerActor *actor);
extern void FUN_0203819c(PlayerActor *actor);
extern int FUN_02038404(PlayerActor *actor, int anim_set);
extern PlayerPAAnimParam *FUN_020384a4(PlayerActor *actor, u32 selector);
extern int FUN_020384e4(PlayerActor *actor, void *a, void *b, void *c, int mode);
extern int FUN_020385b4(PlayerActor *actor, int anim_idx, u32 speed, int blend_frames);
extern int FUN_0203865c(PlayerActor *actor, void *arg);
extern int FUN_020386b4(PlayerActor *actor, void *arg);
extern int FUN_02038700(PlayerActor *actor, int speed, int blend_frames);
extern int FUN_02038774(PlayerActor *actor);
extern int FUN_020387ac(PlayerActor *actor);
extern void FUN_02038e40(PlayerActor *actor);
extern void FUN_02038ff0(PlayerActor *actor);
extern int FUN_02038ffc(void);
extern void FUN_02039038(PlayerActor *actor, u32 slot, u32 value);
extern PlayerActor *FUN_02039050(PlayerActor *actor, u32 callback);
extern void FUN_02039058(PlayerActor *actor);
extern void FUN_02039068(PlayerActor *actor, int frozen);
extern int FUN_020390d4(void *actor);
extern int FUN_020390f4(PlayerActor *actor);
extern int FUN_02039108(PlayerActor *actor, void *a, void *b, void *c);
extern int FUN_02039140(PlayerActor *actor, int anim_idx, int speed, int blend_mode);
extern int FUN_020391a0(PlayerActor *actor, void *arg);
extern int FUN_020391cc(PlayerActor *actor, void *arg);
extern void FUN_020391f8(PlayerActor *actor, int speed, int blend_frames);
extern PlayerEquipItem *FUN_02039534(PlayerEquipItem *dst, const PlayerEquipItem *src);
extern PlayerEquipItem *FUN_0203955c(PlayerEquipItem *item);
extern u32 FUN_0203a1bc(const Vec2Fx32 *vec);
extern int FUN_0203a1fc(const PlayerEquipItem *item);
extern void FUN_0203a590(PlayerActor *actor);
extern void FUN_0203a9a4(PlayerActor *actor, int clear_pb);
extern u32 FUN_0203a9d4(const PlayerActor *actor);
extern void FUN_0203aa54(void);
extern void FUN_0203ad60(PlayerActor *actor, u32 zone_id);
extern void FUN_0203ae04(PlayerActor *actor);
extern int FUN_0203ae60(const PlayerActor *actor);
extern void FUN_0203ae74(PlayerActor *actor, VecFx32 *delta);
extern int FUN_0203aecc(const PlayerActor *actor);
extern void *FUN_0203b3b4(void *context);
extern int FUN_0203b3c8(const PlayerActor *actor);
extern int FUN_0203b3e4(const PlayerActor *actor);
extern int FUN_0203b3f8(const PlayerActor *actor);
extern int FUN_0203b41c(PlayerActor *actor);
extern void FUN_0203b56c(void);
extern int FUN_0203b674(const PlayerActor *actor);
extern int FUN_0203b694(const PlayerActor *actor);
extern int FUN_0203b6c4(PlayerActor *actor);
extern int FUN_0203b820(const PlayerActor *actor);
extern int FUN_0203b874(const PlayerActor *actor);
extern void FUN_0203b92c(PlayerActor *actor);
extern void FUN_0203bad8(PlayerActor *actor, const u8 *emote_bytes, u32 duration);
extern void FUN_0203bb14(PlayerActor *actor, u32 power, u32 duration);
extern void FUN_0203bb38(PlayerActor *actor, u32 multiplier, u32 duration);
extern void FUN_0203bb68(PlayerActor *actor, u32 duration);
extern void FUN_0203bb88(PlayerActor *actor, u32 power, u32 duration);
extern void FUN_0203bbdc(PlayerActor *actor, u32 heal_hp, u32 heal_pp);
extern void FUN_0203bbfc(PlayerActor *actor);
extern void FUN_0203bc28(PlayerActor *actor);
extern PlayerActor *FUN_0203bca0(PlayerActor *actor);
extern u32 FUN_0203bcac(PlayerActor *actor, int weapon_idx);
extern s32 FUN_0203bee0(const PlayerActor *actor);
extern int FUN_0203bf3c(const PlayerActor *actor);
extern int FUN_0203bf68(PlayerActor *actor);
extern void FUN_0203c15c(PlayerActor *actor, s32 param_a, s32 param_b);
extern int FUN_0203c19c(int action_code);
extern int FUN_0203c2c8(PlayerActor *actor, u32 weapon_kind);
extern void FUN_0203c824(PlayerActor *actor);
extern int FUN_0203cfe0(PlayerActor *actor);
extern void FUN_0203d010(PlayerActor *actor);
extern int FUN_0203d27c(PlayerActor *actor);
extern void FUN_0203ddfc(PlayerActor *actor);
extern void FUN_0203e3a8(PlayerActor *actor);
extern int FUN_0203e5a0(void);
extern void FUN_0206f090(PlayerActor *actor, u32 yaw);
extern void FUN_020946a0(PlayerActor *actor);

extern PlayerAnimSlotCtrl *FUN_0204225c(PlayerModel3D *model, int slot);
extern void FUN_02042358(PlayerModel3D *model, int slot);
extern int FUN_02042418(PlayerModel3D *model, int slot);
extern void FUN_020424fc(PlayerModel3D *model, int slot, u32 speed);
extern void FUN_0205abac(MtxFx33 *mtx, int sin_val, int cos_val);
extern void FUN_02033db0(void *res_mgr, PlayerModel3D *model);
extern void FUN_02033dec(void *res_mgr, PlayerModel3D *model, u32 anim_handle);
extern void FUN_02033fcc(void *res_mgr, u32 mdl_handle);
extern void FUN_0201d37c(void *render_obj, u32 zone_id);
extern void FUN_0201d120(void *render_obj, int slot, u32 zone_id);
extern void *FUN_0204f3b8(void);
extern void FUN_0204f458(void *mag_mgr, PlayerEquipRender *mag_render);
extern void *FUN_02050018(int kind, void *entry, void *context, int opt);
extern void FUN_0204b3ac(void *aura_fx, int a, int b, int c);
extern void FUN_0204b4d4(void *aura_fx);
extern void FUN_020437d8(u32 src_id, int event_id, u32 dst_id, int arg3, void *payload);
extern void FUN_0207f4fc(void *status_timers);
extern int FUN_020513dc(u32 ctx);
extern int FUN_02085880(s32 player_id);
extern double FUN_020088f4(s32 val);
extern double FUN_02008970(double a, double b);
extern s32 FUN_0200881c(double val);
extern void *FUN_02034b8c(VecFx32 *pos, int radius);
extern void FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern u16 FUN_02041bb8(void *ground_mgr);
extern void FUN_020859a8(void);
extern void FUN_0208d638(void *sync_buf, s32 player_id, VecFx32 *pos, u32 yaw, int mode);
extern void FUN_020b9e28(void *task);
extern void *FUN_020ba918(u32 size);
extern void FUN_020ba940(void *ptr);

/* Shared 3D Resource Manager, allocator, and filesystem bridges */
#define ResMgr_RegisterModel      FUN_02037adc
#define ResMgr_UnregisterModel    FUN_02037b88
#define ResMgr_RegisterTex        FUN_02037bd0
#define ResMgr_UnregisterTex      FUN_02037c5c
#define ResMgr_RegisterAnim       FUN_02037c88
#define ResMgr_UnregisterAnim     FUN_02037d20
#define AreaState_GetCurrent      FUN_02032dfc
#define AreaState_IsCity          FUN_0206d36c
#define GameConfig_IsWifiEnabled  FUN_02084c1c
#define Task_Ctor                 FUN_020b9cb0
#define File_WaitAsync            FUN_020ba0bc
#define File_GetSize              FUN_020ba288
#define File_ReadToBuf            FUN_020ba2d4
#define Rel_ResolveTable          FUN_020ba440
#define psz_alloc_array_aligned   FUN_020ba8bc
#define WifiHeap_Alloc            FUN_020bd2d4
#define WifiHeap_Free             FUN_020bd2fc
#define PSZ_Str16_Init            FUN_020c4434
#define rt_sdiv_rem               FUN_0200a5ac

extern u32 FUN_02037adc(void *res_mgr, void *mdl_buf, int flags);
extern void FUN_02037b88(void *res_mgr, u32 handle);
extern u32 FUN_02037bd0(void *res_mgr, void *tex_buf);
extern void FUN_02037c5c(void *res_mgr, u32 handle);
extern u32 FUN_02037c88(void *res_mgr, void *anim_buf, int arg2, int arg3);
extern void FUN_02037d20(void *res_mgr, u32 handle);
extern void FUN_02032dfc(void *out_desc, void *area_mgr);
extern int FUN_0206d36c(void *desc, int arg);
extern int FUN_02084c1c(void *config);
extern void FUN_020b9cb0(void *task, void *parent);
extern int FUN_020ba0bc(void);
extern u32 FUN_020ba288(const char *path);
extern void FUN_020ba2d4(const char *path, void *dst_buf);
extern void *FUN_020ba440(void *raw_buf);
extern void *FUN_020ba8bc(s32 size, int align);
extern void *FUN_020bd2d4(int heap_id, u32 size, int align);
extern void FUN_020bd2fc(int heap_id, void *ptr, int size);
extern void *FUN_020c4434(void *str16);
extern u64 FUN_0200a5ac(s32 num, s32 denom);

#define PSZ_SNPrintf              crt_snprintf

static inline void PSZ_ZeroMem(void *dst, int size) {
    crt_clear((u8 *)dst, size);
}

/* Proven global symbol bridges */
#define g_PlayerManager           DAT_02108d08
#define g_ResMgr                  DAT_02108c84
#define g_AreaManager             DAT_02108c64
#define g_PlayerAnimWorkBufs      DAT_02108d0c
#define g_PlayerPathScratch       DAT_02108d1c
#define g_PlayerManagerVtable     DAT_020f8640
#define g_PlayerManagerTaskName   DAT_020f71fc
#define g_TaskRootParent          DAT_02101dd4
#define g_GameConfig              DAT_0211a51c

#define g_PlayerModelNames        DAT_020f89b4
#define g_PlayerTexSuffix         DAT_020f8aa8
#define g_PlayerTexPathFmt        DAT_020f8ab4
#define g_PlayerAlwaysNarcPath    DAT_020ed3e8
#define g_PlayerModelZarcPath     DAT_020ed400
#define g_PlayerPBParamRelPath    DAT_020ed41c
#define g_PlayerCityAnimPaths     DAT_020f7200
#define g_PlayerShortCityPaths    DAT_020f7208
#define g_PlayerPBMountNames      DAT_020f7210
#define g_PlayerPBNarcPaths       DAT_020f7220
#define g_PlayerAnimMountNames    DAT_020f7230

#define g_PlayerAnimNamesMale      DAT_020f8654
#define g_PlayerAnimNamesShortMale DAT_020f872c
#define g_PlayerAnimNamesFemale    DAT_020f8804
#define g_PlayerAnimNamesShortFem  DAT_020f88dc

#define AnimCtrl_SetBlendFrames(ctrl, blend_frames) do { \
    if ((blend_frames) > 0) { \
        (ctrl)->flags |= ANIM_CTRL_BLEND_ENABLE; \
        (ctrl)->blend_word = ((ctrl)->blend_word & ANIM_CTRL_WEIGHT_MASK) | ((u32)(blend_frames) << ANIM_CTRL_FRAMES_SHIFT); \
    } else \
        (ctrl)->flags &= ~ANIM_CTRL_BLEND_ENABLE; \
} while (0)

static inline int PlayerActor_TestFlagBool(const PlayerActor *actor, u32 flag) {
    enum { FLAG_OFF = 0, FLAG_ON = 1 };
    return (actor->actor_flags & flag) ? FLAG_ON : FLAG_OFF;
}

static inline int PlayerActor_TestFlagClearBool(const PlayerActor *actor, u32 flag) {
    return ((actor->actor_flags & flag) == 0) ? 1 : 0;
}

static inline int PlayerFlags_HasBitBool(u32 flags, u32 bit) {
    enum { FLAG_OFF = 0, FLAG_ON = 1 };
    return (flags & bit) ? FLAG_ON : FLAG_OFF;
}

static inline u32 Fx32_SqRound(s64 v) {
    return (u32)((v * v + FX32_HALF) >> FX32_SHIFT);
}

static inline s32 Fx32_ScaleSigned(s32 val, u32 multiplier) {
    return ((s32)((u32)val * multiplier)) >> FX32_SHIFT;
}

#define PlayerEquipTag_PackU32(tag) \
    (((u32)(tag).bytes[0] << 24) | \
     ((u32)(tag).bytes[1] << 16) | \
     ((u32)(tag).bytes[2] << 8)  | \
     (tag).bytes[3])

enum { PLAYER_EQUIP_NONEMPTY = 0, PLAYER_EQUIP_EMPTY = 1 };

#define PlayerEquipTag_IsEmpty(tag) \
    ((PlayerEquipTag_PackU32(tag) == PLAYER_EQUIP_TAG_EMPTY_U32) \
         ? PLAYER_EQUIP_EMPTY : PLAYER_EQUIP_NONEMPTY)

static inline int QuestSession_IsActive(const s32 *session_state) {
    enum { SESSION_INACTIVE = 0, SESSION_ACTIVE = 1 };
    return (session_state[2] >= 0) ? SESSION_ACTIVE : SESSION_INACTIVE;
}

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#define PlayerZarc_Alloc()            ((PlayerZarcSlot *)psz_new(sizeof(ZARCArchive)))
#define PlayerZarc_Open(zarc, path)   ((PlayerZarcSlot *)ZARC_Open((zarc), (path)))
#define PlayerZarc_ReadSync(z, i, b)  ZARC_ReadEntrySync((ZARCArchive *)(z), (i), (u8 *)(b))

struct PlayerActorBase1 {
    u8 _pad[0xf0];
};

struct PlayerActorSub {
    s32 sub_id;
    u32 actor_flags;
};

struct PlayerActorDerived : PlayerActorBase1, PlayerActorSub {};

static inline int PlayerActorSub_HasFlag(const PlayerActorSub *sub, u32 flag) {
    enum { FLAG_OFF = 0, FLAG_ON = 1 };
    return (sub->actor_flags & flag) ? FLAG_ON : FLAG_OFF;
}

static inline PlayerActorDerived *PlayerActorSub_ToOwner(PlayerActorSub *sub) {
    return (PlayerActorDerived *)sub;
}

struct PlayerActorVtableCpp {
    virtual void v0();   virtual void v1();   virtual void v2();   virtual void v3();
    virtual void v4();   virtual void v5();   virtual void v6();   virtual void v7();
    virtual void v8();   virtual void v9();   virtual void v10();  virtual void v11();
    virtual void v12();  virtual void v13();  virtual void v14();  virtual void v15();
    virtual void v16();  virtual void v17();  virtual void v18();  virtual void v19();
    virtual void v20();  virtual void v21();  virtual void v22();  virtual void v23();
    virtual void v24();  virtual void v25();  virtual void v26();  virtual void v27();
    virtual void v28();  virtual void v29();  virtual void v30();  virtual void v31();
    virtual void v32();  virtual void v33();  virtual void v34();  virtual void v35();
    virtual void v36();  virtual void v37();  virtual void v38();  virtual void v39();
    virtual void v40();  virtual void v41();  virtual void v42();  virtual void v43();
    virtual void v44();  virtual void v45();  virtual void v46();  virtual void v47();
    virtual void v48();  virtual void v49();  virtual void v50();  virtual void v51();
    virtual void v52();
    virtual int set_status_fx(int value, int enabled, int mode);
    u8 _pad004[0xf4];           /* +0x004..+0x0f7 */
    u32 actor_flags;            /* +0x0f8 */
    u8 _pad0fc[0xfc];           /* +0x0fc..+0x1f7 */
    u32 buff_duration;          /* +0x1f8 */
    u8 _pad1fc[0x4b];           /* +0x1fc..+0x246 */
    u8 net_buff_dirty;          /* +0x247 */
};
#endif

#endif /* PSZ_PLAYER_H */
