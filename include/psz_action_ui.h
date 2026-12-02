/* Clean-room structs, constants, inline helpers, and symbol bridges for
 * Phantasy Star Zero player action/actor helpers, follow-camera controller,
 * damage popup HUD, collider/action pools, QuestSceneFlow dispatch,
 * NetSession/party lobby & ZoneCard sync, handle registry, and stage sub-objects
 * (0x0207005c..0x02076e2c).
 */
#ifndef PSZ_ACTION_UI_H
#define PSZ_ACTION_UI_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Domain constants ---- */
#define ACTION_LOCK_FLAG_BIT          0x00000010u
#define ACTION_SYNC_TELEPORT_BIT      0x01000000u
#define ACTION_SYNC_FLAG_BIT0         0x00000001u
#define ACTION_SYNC_FLAG_BIT1         0x00000002u
#define ACTION_KNOCKBACK_FLAG_BIT     0x00000080u
#define ACTION_PENDING_SLOT_NONE      (-1)
#define ACTION_QUERY_MODE_DEFAULT     1
#define ACTION_ANIM_KNOCKBACK_ID      14
#define ACTION_ANIM_KNOCKBACK_BLEND   9
#define ACTION_SFX_KNOCKBACK_ID       123
#define ACTION_STATE_KNOCKBACK        9
#define REMOTE_PLAYER_ACTOR_KIND      2
#define FULL_TURN_ANGLE_UNITS         0x10000u
#define HALF_TURN_ANGLE_UNITS         0x8000u
#define QUADRANT_EAST_ANGLE           16384u
#define QUADRANT_SOUTH_ANGLE          32768u
#define QUADRANT_WEST_ANGLE           49152u
#define QUADRANT_BOUND_NE             8192u
#define QUADRANT_BOUND_SE             24576u
#define QUADRANT_BOUND_SW             40960u
#define QUADRANT_BOUND_NW             57344u

#define CAMERA_FLAG_ACTIVE_BIT        1u
#define CAMERA_LOCK_MODE_OFF          0u
#define CAMERA_LOCK_MODE_BEHIND       1u
#define CAMERA_TRANSITION_FLAG_BIT    4u
#define CAMERA_VTABLE_RESET_SLOT      30

#define DAMAGE_POPUP_SLOT_COUNT       20
#define DAMAGE_POPUP_KIND_EMPTY       (-1)
#define DAMAGE_POPUP_LIFE_MAX         30
#define DAMAGE_POPUP_INIT_Y_VEL       25
#define DAMAGE_POPUP_DIGIT_COUNT      4
#define DAMAGE_POPUP_DIGIT_BLANK      (-1)
#define DAMAGE_POPUP_MISS_GLYPH       54
#define DAMAGE_POPUP_MISS_X_BIAS      10u
#define DAMAGE_POPUP_MAX_SCREEN_Y     491520
#define DAMAGE_GLYPH_BASE_NORMAL      33
#define DAMAGE_GLYPH_BASE_CRIT        23
#define DAMAGE_GLYPH_BASE_HEAL        13
#define DAMAGE_GLYPH_BASE_TECH        43
#define DAMAGE_GLYPH_BASE_SPECIAL     55

#define COLLIDER_HANDLE_NONE          (-1)
#define COLLIDER_DEFAULT_LAYER_MASK   2
#define COLLIDER_FLAG_ACTIVE          0x01
#define COLLIDER_FLAG_DIRTY           0x02
#define COLLIDER_PARAM_COUNT          5

#define ACTION_ENTRY_FLAG_LOCKED      0x0001
#define QUEST_SCENE_MAX_COUNT         19
#define LOBBY_SLOT_COUNT              4
#define LOBBY_RECORD_BYTES            340u
#define LOBBY_SLOT_ID_INVALID         (~0u)

#define NET_MODE_SOLO                 1
#define NET_MODE_LOCAL_WIRELESS       2
#define NET_MODE_WIFI                 3
#define NET_WIFI_STATE_READY          5
#define NET_WIFI_STATE_SOLO           6
#define NET_WIFI_STATE_ERR_SOFT       8
#define NET_WIFI_STATE_ERR_HARD       9
#define NET_PEER_SLOT_CONNECTED       1
#define NET_PARTY_MAX_SLOTS           4
#define NET_GAME_STATE_ONLINE_A       4
#define NET_GAME_STATE_ONLINE_B       5
#define ZONECARD_SYNC_MODE_NONE       0
#define ZONECARD_SYNC_MODE_LOCAL      1
#define ZONECARD_SYNC_MODE_FULL       2
#define ZONECARD_PKT_GROUP            6
#define ZONECARD_PKT_SUBTYPE          3
#define ZONECARD_PKT_SIZE             0x144
#define ZONECARD_COOLDOWN_FRAMES      30
#define FRIEND_SLOT_BYTES             60u
#define FRIEND_INVITE_IDLE            1
#define FRIEND_INVITE_SENT            2
#define FRIEND_INVITE_PENDING         3
#define BITMASK_WIDTH_BITS            32

#define HANDLE_INVALID                (-1)
#define HANDLE_SLOT_OCCUPIED          0x0001
#define HANDLE_SLOT_AUTO_RELEASE      0x0002
#define HANDLE_GEN_SHIFT              16

#define STAGE_PORTAL_FLAG_VISIBLE     0x02u
#define STAGE_PORTAL_SUB_OBJ_SIZE     76
#define STAGE_PORTAL_DESC_OFFSET      20
#define STAGE_PORTAL_KIND_COMPACT     4
#define STAGE_PORTAL_RADIUS_COMPACT   0x0ccdu
#define STAGE_PORTAL_RADIUS_DEFAULT   0x159au
#define STAGE_MARKER_KIND_DEFAULT     2
#define STAGE_MARKER_DEFAULT_Y        40960u
#define STAGE_SFX_PRIORITY_CHANNEL    4
#define STAGE_SFX_DEFAULT_CHANNEL     (-1)

/* ---- Enum boolean helper for MWCCARM branch-matching ---- */
typedef enum ActionUiBool {
    ACTION_UI_FALSE = 0,
    ACTION_UI_TRUE  = 1
} ActionUiBool;

static inline ActionUiBool ActionUi_TestBitEnum(u32 bits, u32 mask)
{
    return (bits & mask) ? ACTION_UI_TRUE : ACTION_UI_FALSE;
}

#define ACTION_UI_SUB_ADD_S16_SH12(base, bias, offset) (((base) - (bias) + (u32)(offset)) << FX32_SHIFT)

static inline u32 ActionUi_AsU32(s32 value)
{
    return (u32)value;
}

static inline s32 ActionUi_AsS32(u32 value)
{
    return (s32)value;
}

static inline u32 ActionUi_Hi32(u64 value)
{
    return (u32)(value >> 32);
}

static inline void *ActionUi_PtrOf(void *ptr)
{
    return ptr;
}

static inline u64 ActionUi_ReadUnalignedU64(const void *base, int slot_index)
{
    return *(const u64 *)((const char *)base + slot_index * 0x3c + 0x74);
}

static inline void *ActionUi_FnPtr(void (*fn)(void))
{
    return (void *)fn;
}

/* ---- Core structs ---- */

typedef struct Vec2Fx32 {
    fx32 x;                         /* +0x00 */
    fx32 z;                         /* +0x04 */
} Vec2Fx32;

static inline void Vec2Fx32_Set(Vec2Fx32 *dst, fx32 x, fx32 z)
{
    dst->x = x;
    dst->z = z;
}

typedef struct PlayerActionActor {
    u8 _pad00[0x5c];
    u16 max_hp;                     /* +0x5c */
    u8 _pad5e[0x3e];
    VecFx32 position;               /* +0x9c */
    VecFx32 prev_position;          /* +0xa8 */
    VecFx32 sync_position;          /* +0xb4 */
    u16 facing_yaw;                 /* +0xc0 */
    u8 _padc2[0x12];
    s32 anim_bank_id;               /* +0xd4 */
    u8 _padd8[0x20];
    u32 action_flags;               /* +0xf8 */
    s32 player_id;                  /* +0xfc */
    u8 _pad100[0x41];
    s8 action_sub_flag;             /* +0x141 */
    u8 _pad142[0xbd];
    s8 pending_slot;                /* +0x1ff */
    u8 _pad200[0x40];
    s32 action_state;               /* +0x240 */
    u8 _pad244[0x08];
    VecFx32 sync_target_pos;        /* +0x24c */
    u16 synced_stat;                /* +0x258 */
    u8 _pad25a;
    s8 teleport_dirty;              /* +0x25b */
} PlayerActionActor;

typedef void (*FollowCameraVFunc)(void *);

typedef struct FollowCamera {
    FollowCameraVFunc *vtable;      /* +0x00 */
    u8 _pad04[0x14];
    VecFx32 origin_pos;             /* +0x18 */
    u8 _pad24[0x48];
    VecFx32 target_pos;             /* +0x6c */
    u32 active_flags;               /* +0x78 */
    fx32 current_dist;              /* +0x7c */
    u16 _unk80;                     /* +0x80 */
    u16 curr_yaw;                   /* +0x82 */
    u16 _unk84;                     /* +0x84 */
    u16 base_yaw;                   /* +0x86 */
    u32 lock_mode;                  /* +0x88 */
    u32 _unk8c;                     /* +0x8c */
    u16 target_yaw;                 /* +0x90 */
    u16 yaw_offset;                 /* +0x92 */
    union {
        fx32 step_dist;
        u32 flags;
    } transition;                   /* +0x94 */
    u32 _unk98;                     /* +0x98 */
    fx32 max_dist;                  /* +0x9c */
    u32 track_param_a;              /* +0xa0 */
    u32 track_param_b;              /* +0xa4 */
} FollowCamera;

typedef struct DamagePopupSlot {
    s32 kind;                       /* +0x00 */
    u32 world_data[4];              /* +0x04 */
    s32 life_frames;                /* +0x14 */
    s16 x_offset;                   /* +0x18 */
    s16 y_offset;                   /* +0x1a */
    s16 y_vel;                      /* +0x1c */
    u16 _pad1e;                     /* +0x1e */
} DamagePopupSlot;                  /* 0x20 (32) bytes */

typedef struct DamagePopupMgr {
    DamagePopupSlot slots[DAMAGE_POPUP_SLOT_COUNT]; /* +0x000..+0x27f */
    u32 sprite_layer;                               /* +0x280 */
} DamagePopupMgr;

typedef struct DamagePopupDrawReq {
    VecFx16 header;                 /* +0x00: header.x = glyph_id */
    u16 _pad06;                     /* +0x06 */
    u32 screen_x;                   /* +0x08 */
    u32 screen_y;                   /* +0x0c */
} DamagePopupDrawReq;

typedef struct ColliderSlot {
    s32 collider_handle;            /* +0x00 */
    s32 owner_id;                   /* +0x04 */
    fx32 pos_x;                     /* +0x08 */
    fx32 pos_z;                     /* +0x0c */
    u16 yaw;                        /* +0x10 */
    s8 flags;                       /* +0x12 */
    s8 state_byte;                  /* +0x13 */
    s8 sub_flag;                    /* +0x14 */
    s8 _pad15;                      /* +0x15 */
    s16 kind_id;                    /* +0x16 */
    s16 params[COLLIDER_PARAM_COUNT]; /* +0x18..+0x21 */
    s16 _pad22;                     /* +0x22 */
    s32 layer_mask;                 /* +0x24 */
    fx32 radius_scale;              /* +0x28 */
    u32 _pad2c[2];                  /* +0x2c..+0x33 */
} ColliderSlot;                     /* 0x34 (52) bytes */

typedef struct ColliderPool {
    u8 _pad00[0xa8];
    ColliderSlot *slots;            /* +0xa8 */
    s32 slot_count;                 /* +0xac */
} ColliderPool;

typedef struct ActionEntry {
    s32 category;                   /* +0x00 */
    u32 entry_key;                  /* +0x04 */
    s16 entry_flags;                /* +0x08 */
    u8 _pad0a[0x42];                /* +0x0a..+0x4b */
} ActionEntry;                      /* 0x4c (76) bytes */

typedef struct ActionEntryPool {
    s32 capacity;                   /* +0x00 */
    ActionEntry *entries;           /* +0x04 */
} ActionEntryPool;

typedef void (*QuestSceneCallback)(void);

typedef struct UiFlagTuple4 {
    s8 flag_a;                      /* +0x00 */
    s8 flag_b;                      /* +0x01 */
    s8 flag_c;                      /* +0x02 */
    s8 flag_d;                      /* +0x03 */
} UiFlagTuple4;

typedef struct UiPanelCounter {
    u32 state_word;                 /* +0x00 */
    u32 count_a;                    /* +0x04 */
    u32 count_b;                    /* +0x08 */
} UiPanelCounter;

typedef struct UiSyncHeader16 {
    s8 byte_0;                      /* +0x00 */
    s8 byte_1;                      /* +0x01 */
    s8 byte_2;                      /* +0x02 */
    s8 byte_3;                      /* +0x03 */
    s32 word_4;                     /* +0x04 */
    s32 word_8;                     /* +0x08 */
    s16 half_c;                     /* +0x0c */
    s8 byte_e;                      /* +0x0e */
    s8 byte_f;                      /* +0x0f */
} UiSyncHeader16;

typedef struct LobbyRecord {
    u32 header;                     /* +0x00 */
    u32 slot_ids[LOBBY_SLOT_COUNT]; /* +0x04..+0x13 */
    u8 body[320];                   /* +0x14..+0x153 */
} LobbyRecord;                      /* 340 bytes */

typedef struct PeerSlotTable {
    u8 _pad00[0x0c];
    s8 slot_connected[NET_PARTY_MAX_SLOTS]; /* +0x0c..+0x0f */
    u8 _pad10[0xf09];
    s8 remote_peer_slot;                    /* +0xf19 */
    s8 local_peer_slot;                     /* +0xf1a */
} PeerSlotTable;

typedef struct LocalWirelessSession {
    u8 _pad00[0x24];
    PeerSlotTable *peer_table;      /* +0x24 */
} LocalWirelessSession;

typedef struct PartyFriendSlot {
    s8 invite_state;                /* +0x00 */
    s8 pending_flag;                /* +0x01 */
    u8 _pad02[0x0a];                /* +0x02..+0x0b */
    u8 card_id_data[0x30];          /* +0x0c..+0x3b */
} PartyFriendSlot;                  /* 0x3c (60) bytes */

typedef struct WifiSession {
    u8 _pad00[0x2c];
    PeerSlotTable *peer_table;      /* +0x2c */
    s32 session_state;              /* +0x30 */
    u8 _pad34[0x3c];
    PartyFriendSlot friend_slots[NET_PARTY_MAX_SLOTS]; /* +0x70..+0x15f */
    u8 friend_modes[NET_PARTY_MAX_SLOTS];              /* +0x160..+0x163 */
} WifiSession;

typedef struct NetSessionGlobal {
    u32 _unk00;                     /* +0x00 */
    s8 mode;                        /* +0x04 */
    s8 sub_mode;                    /* +0x05 */
    u8 _pad06[2];                   /* +0x06 */
    s32 last_error_code;            /* +0x08 */
    s32 last_error_mode;            /* +0x0c */
    s8 slot_idx_a;                  /* +0x10 */
    s8 slot_idx_b;                  /* +0x11 */
    u8 _pad12[0x12];
    LocalWirelessSession *local_session; /* +0x24 */
    WifiSession *wifi_session;           /* +0x28 */
} NetSessionGlobal;

typedef struct ZoneCardEntry {
    u16 header_a;                   /* +0x00 */
    u8 _pad02[0x10];
    u16 header_b;                   /* +0x12 */
    u8 name_str[0x10];              /* +0x14 */
    u8 note_str[0x2c];              /* +0x24..+0x4f */
} ZoneCardEntry;                    /* 0x50 (80) bytes */

typedef struct ZoneCardSyncState {
    u8 _pad00[0x0c];
    s8 sync_mode;                   /* +0x0c */
    u8 broadcast_cooldown;          /* +0x0d */
} ZoneCardSyncState;

typedef struct ZoneCardPacket {
    s32 header;                     /* +0x00 */
    ZoneCardEntry cards[NET_PARTY_MAX_SLOTS]; /* +0x04..+0x143 */
} ZoneCardPacket;                   /* 0x144 (324) bytes */

typedef struct FriendInvitePacket {
    s32 header;                     /* +0x00 */
    s32 sender_slot;                /* +0x04 */
    s32 target_slot;                /* +0x08 */
} FriendInvitePacket;

typedef struct ChildActiveHandle {
    u8 _pad00[0x4c];
    u32 is_active;                  /* +0x4c */
} ChildActiveHandle;

typedef struct ChildActiveOwner {
    u8 _pad00[0x24];
    ChildActiveHandle *child;       /* +0x24 */
    s8 pending_event;               /* +0x28 */
} ChildActiveOwner;

typedef struct HandleSlot {
    void *object;                   /* +0x00 */
    s16 flags;                      /* +0x04 */
    u16 generation;                 /* +0x06 */
} HandleSlot;                       /* 8 bytes */

typedef struct HandleTable {
    u8 _pad00[0xb0];
    HandleSlot *slots;              /* +0xb0 */
    s32 capacity;                   /* +0xb4 */
} HandleTable;

typedef struct StageBitmaskObj {
    u8 _pad00[0xe4];
    u32 mask_bits;                  /* +0xe4 */
} StageBitmaskObj;

typedef struct StageSoundEmitter {
    u8 _pad00[0x38];
    VecFx32 position;               /* +0x38 */
} StageSoundEmitter;

typedef struct StageSoundCueDesc {
    s32 group_id;                   /* +0x00 */
    s32 sound_id;                   /* +0x04 */
    s8 is_priority;                 /* +0x08 */
    s8 is_spatial;                  /* +0x09 */
    s8 spatial_flags;               /* +0x0a */
} StageSoundCueDesc;

typedef struct StageSoundCueHolder {
    u8 _pad00[0x0c];
    StageSoundCueDesc *desc;        /* +0x0c */
} StageSoundCueHolder;

typedef struct StagePosSubObj {
    u8 _pad00[0x10];
    u16 param_a;                    /* +0x10 */
    u16 param_b;                    /* +0x12 */
    u8 _pad14[0x08];
    VecFx32 position;               /* +0x1c */
} StagePosSubObj;

typedef struct StageKindDesc {
    u8 _pad00[0x04];
    s8 kind_id;                     /* +0x04 */
} StageKindDesc;

typedef struct StagePortalMagEntry {
    u8 _pad00[0x14];
    void *model_ptr;                /* +0x14 */
    u8 _pad18[0x04];
    s32 hidden_flag;                /* +0x1c */
} StagePortalMagEntry;

typedef struct StagePortalObj {
    u8 _pad00[0x30];
    u8 sub_obj[0x14];               /* +0x30 */
    StageKindDesc *kind_desc;       /* +0x44 */
    u8 *flag_ptr;                   /* +0x48 */
    u8 slot_index;                  /* +0x4c */
    u8 _pad4d[0x1f];
    u8 trigger_state[0x10];         /* +0x6c */
} StagePortalObj;

typedef struct StageMarkerObj {
    void *vtable;                   /* +0x00 */
    u32 *init_data;                 /* +0x04 */
    u8 _pad08[0x28];
    u32 marker_id;                  /* +0x30 */
} StageMarkerObj;

typedef struct StagePosTuple {
    u32 x;                          /* +0x00 */
    u32 y;                          /* +0x04 */
    u32 z;                          /* +0x08 */
} StagePosTuple;

/* ---- Global data symbol bridges (exact twin symbol names) ---- */
#define g_QuestSceneEnterTable        DAT_020f2610
#define g_QuestSceneUpdateTable       DAT_020f2614
#define g_QuestSceneExitTable         DAT_020f2618
#define g_StageMarkerVtable           DAT_020fa148
#define g_StagePortalDescTable        DAT_02108c64
#define g_ActionUiCounter             DAT_0211a1f8
#define g_DamagePopupMgr              DAT_0211a1fc
#define g_QuestSceneFlowSlots         data_0211a200
#define g_NetSession                  DAT_0211a210
#define g_NetSessionSub               D_0211a210
#define g_NetSessionErr               UNK_0211a210
#define g_NetSessionErrRead           G_0211A210
#define g_ZoneCardSync                DAT_0211a230
#define g_ZoneCardSyncMode1           G_0211A230
#define g_ZoneCardSyncMode2           D_0211a230
#define g_ZoneCardSyncReset           data_0211a230
#define g_ZoneCardTable               DAT_0211a250
#define g_ZoneCardTableReset          data_0211a250
#define g_GameLinkConfig              DAT_0211a51c
#define g_GameLinkConfigAlt           D_0211a51c
#define g_BitSelectRngState           DAT_0211c844

extern QuestSceneCallback DAT_020f2610[][4];
extern QuestSceneCallback DAT_020f2614[][4];
extern QuestSceneCallback DAT_020f2618[][4];
extern char DAT_020fa148[];
extern char *DAT_02108c64;
extern int DAT_0211a1f8[];
extern DamagePopupMgr *DAT_0211a1fc;
extern void *data_0211a200[];
extern NetSessionGlobal DAT_0211a210[];
extern NetSessionGlobal D_0211a210[];
extern NetSessionGlobal UNK_0211a210[];
extern NetSessionGlobal G_0211A210[];
extern ZoneCardSyncState DAT_0211a230[];
extern ZoneCardSyncState G_0211A230[];
extern ZoneCardSyncState D_0211a230[];
extern ZoneCardSyncState data_0211a230[];
extern ZoneCardEntry DAT_0211a250[];
extern ZoneCardEntry data_0211a250[];
extern u8 DAT_0211a51c[];
extern int D_0211a51c;
extern u64 DAT_0211c844[3];

/* ---- External helper bridges ---- */
#define StageObjBase_Ctor             FUN_0203020c
#define StageObjBase_Dtor             FUN_020303bc
#define StagePortal_BaseClose         FUN_0203041c
#define StageObjBase_SetPos           FUN_020304b8
#define StageTrigger_IsActive         FUN_02030700
#define StageDesc_InitFromTable       FUN_020316e8
#define VecFx32_Assign                FUN_02034680
#define NetPacket_InitHeader          FUN_02036094
#define NetPacket_SetMeta             FUN_020360a4
#define PlayerActor_TeleportVec       FUN_02037ff0
#define PlayerActor_SetHitCallback    FUN_02039038
#define PlayerActor_TryPlayBlendAnim  FUN_02039108
#define PlayerActorBase_Dtor          FUN_0203970c
#define ActionActor_QueryWithMode     FUN_0203a850
#define PlayerActor_PlayActionSound   FUN_0203b8ec
#define AreaCamera_ReleaseBase        FUN_02040a34
#define HandleObj_BindDestroyCb       FUN_0204b3ac
#define MagMgr_GetInstance            FUN_0204f3b8
#define MagMgr_FindEntry              FUN_0204f4c0
#define FX_AcosIdx                    FUN_0205cc08
#define PlayerActor_OnKnockbackEnd    FUN_0206f054
#define DamagePopupMgr_Create         FUN_020718f8
#define ColliderPool_SetSlotXZ        FUN_02072760
#define ActionEntryPool_ReleaseEntry  FUN_02072910
#define QuestSceneFlow_Create         FUN_02072a98
#define UiPanel_ResetInner            FUN_02072f3c
#define ZoneCard_CopyEntry            FUN_0207355c
#define WifiSession_GetLocalSlot      FUN_02073fd8
#define FriendInvitePacket_Init       FUN_02074984
#define HandleTable_FindSlot          FUN_0207501c
#define HandleTable_OnObjDestroyed    FUN_020750c0
#define StageSubObj_Dtor              FUN_020765f8
#define StagePortal_Ctor              FUN_02076c60
#define GameConfig_GetLinkState       FUN_02084be4
#define PartyMgr_GetSlotByPlayerId    FUN_02085880
#define QuestScene_PreEnterHook       FUN_02088668
#define QuestScene_PostEnterHook      FUN_0208866c
#define QuestScene_PostExitHook       FUN_0208867c
#define QuestScene_PreUpdateHook      FUN_02088680
#define SubHud_GetGlobalContext       FUN_02090c20
#define SubHud_CalcSpatialAudio       FUN_02090f74
#define ZoneCard_ClearHeaders         FUN_020b3bc0
#define ZoneCard_IsEmpty              FUN_020b3bc8
#define WorldPos_ProjectToScreen      FUN_020b8118
#define psz_free_secondary            FUN_020ba940
#define Vec2Fx32_Mag                  FUN_020bc674
#define NetSession_SendPacket         FUN_020bce3c
#define NetSession_PollCore           FUN_020bce64
#define ColliderMgr_GetInstance       FUN_020be450
#define ColliderMgr_ReleaseHandle     FUN_020bed1c
#define FriendMgr_SetSlotMode         FUN_020c09bc
#define ZoneCard_LookupId             FUN_020c0f9c
#define StageAudio_PlayCue            FUN_020c193c
#define SubHudSprite_Submit           FUN_020c32b4
#define PSZ_Str16_Init                FUN_020c4434

extern void FUN_0203020c(void *obj, void *init_arg, int kind);
extern void FUN_020303bc(void *obj);
extern void FUN_0203041c(void *obj);
extern void FUN_020304b8(void *obj, const void *pos);
extern int FUN_02030700(void *trigger_state);
extern void FUN_020316e8(int *out_desc, const char *table_entry);
extern VecFx32 *FUN_02034680(VecFx32 *dst, const VecFx32 *src);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, int group, int subtype, int size);
extern void FUN_02037ff0(void *actor, const VecFx32 *pos);
extern void FUN_02039038(void *actor, int slot, void (*cb)(void *));
extern void FUN_02039108(void *actor, int anim_id, int bank_id, int blend);
extern void FUN_0203970c(void *actor);
extern int FUN_0203a850(void *actor, void *key, int mode);
extern void FUN_0203b8ec(void *actor, int sfx_id, int param);
extern void FUN_02040a34(void *cam);
extern void FUN_0204b3ac(void *obj, void *cb, HandleTable *table, int handle);
extern void *FUN_0204f3b8(void);
extern StagePortalMagEntry *FUN_0204f4c0(void *mgr, int *desc, u8 slot_index);
extern u16 FUN_0205cc08(fx32 cos_val);
extern void FUN_0206f054(void *actor);
extern void FUN_020718f8(void);
extern void FUN_02072760(ColliderPool *pool, int index, u32 x, u32 z);
extern void FUN_02072910(ActionEntryPool *pool, ActionEntry *entry);
extern void FUN_02072a98(void);
extern void FUN_02072f3c(UiPanelCounter *panel);
extern void FUN_0207355c(ZoneCardEntry *dst, ZoneCardEntry *src);
extern int FUN_02073fd8(WifiSession *session);
extern void FUN_02074984(FriendInvitePacket *pkt);
extern HandleSlot *FUN_0207501c(HandleTable *table, int handle);
extern void FUN_020750c0(void);
extern void FUN_020765f8(void *sub_obj);
extern void *FUN_02076c60(void *portal, void *init_arg);
extern int FUN_02084be4(void *config);
extern int FUN_02085880(int player_id);
extern void FUN_02088668(void);
extern void FUN_0208866c(void);
extern void FUN_0208867c(void);
extern void FUN_02088680(void);
extern int FUN_02090c20(void);
extern void FUN_02090f74(s16 *out_params, int hud_ctx, VecFx32 *pos, int flags);
extern void FUN_020b3bc0(ZoneCardEntry *card);
extern int FUN_020b3bc8(ZoneCardEntry *card);
extern int FUN_020b8118(u32 *world_data, u32 *out_x, u32 *out_y);
extern void FUN_020ba940(void *ptr);
extern fx32 FUN_020bc674(Vec2Fx32 *vec);
extern void FUN_020bce3c(void *pkt);
extern void FUN_020bce64(void *session);
extern void *FUN_020be450(void);
extern void FUN_020bed1c(void *mgr, u32 handle);
extern void FUN_020c09bc(int mode, u64 friend_key);
extern int FUN_020c0f9c(void *card_id_data);
extern void FUN_020c193c(int group, int sound_id, int pan_or_vol, int dist, int channel);
extern void FUN_020c32b4(DamagePopupDrawReq *req, u32 layer);
extern void FUN_020c4434(void *str16);

/* ---- Batch 8B readable function bridges (120 functions: 0x0207005c..0x02076e2c) ---- */

/* 1. Player Action & Actor Helpers (5) */
#define PlayerAction_SetLockFlag          FUN_0207005c
#define PlayerAction_ClearLockFlag        FUN_0207007c
#define PlayerAction_QueryDefault         FUN_02070804
#define PlayerAction_CalcYawToTarget      FUN_02070810
#define ActionUi_GetGlobalCounter         FUN_02070bfc

/* 2. Follow Camera & AreaCamera Controller (22) */
#define FollowCamera_UpdateYawOffset      FUN_02070fd0
#define FollowCamera_ResetYawOffset       FUN_02070fe4
#define FollowCamera_UpdateTargetPos      FUN_02070ff0
#define FollowCamera_SetYawUnlocked       FUN_02071058
#define FollowCamera_SetTargetYawReset    FUN_02071078
#define FollowCamera_SetTargetYaw         FUN_02071088
#define FollowCamera_SetMaxDist           FUN_02071090
#define FollowCamera_SetTrackParams       FUN_02071098
#define FollowCamera_LockYawBehind        FUN_02071354
#define FollowCamera_UnlockYaw            FUN_02071368
#define AreaCamera_Dtor                   FUN_02071850
#define AreaCamera_Delete                 FUN_0207185c
#define ShopCamera_Dtor                   FUN_02071870
#define FollowCamera_ClearTrackOverride   FUN_0207187c
#define FollowCamera_ClearActiveFlag      FUN_02071884
#define FollowCamera_SetActiveFlag        FUN_02071890
#define FollowCamera_ResetLockAndState    FUN_0207189c
#define FollowCamera_SetFocusPos          FUN_020720e4
#define FollowCamera_QuantizeCardinalYaw  FUN_020720f0
#define FollowCamera_DispatchReset        FUN_0207226c
#define FieldCamera_Dtor                  FUN_0207239c
#define FieldCamera_Delete                FUN_020723a8

/* 3. DamagePopupMgr & Combat HUD Numbers (7) */
#define DamagePopupMgr_GetInstance        FUN_020718e0
#define DamagePopupSlot_Reset             FUN_02071948
#define DamagePopupMgr_ResetAllSlots      FUN_020719c0
#define DamagePopupSlot_StepBounce        FUN_02071bcc
#define DamagePopup_SplitDigits           FUN_02071be4
#define DamagePopup_MapDigitGlyph         FUN_02071c64
#define DamagePopupMgr_DrawMissIcon       FUN_02071f6c

/* 4. Collider Pool, Action Entry Registry & QuestSceneFlow (21) */
#define ColliderSlot_Reset                FUN_02072400
#define ColliderPool_ReleaseSlot          FUN_02072724
#define ColliderPool_SetSlotPos           FUN_02072750
#define ColliderPool_SetSlotYaw           FUN_0207278c
#define ColliderPool_GetSlotState         FUN_0207281c
#define FollowCamera_MarkTransitionBit    FUN_02072848
#define ActionEntryPool_Dtor              FUN_020728c4
#define ActionEntryPool_GetEntry          FUN_020728d4
#define ActionEntryPool_ClearAll          FUN_020728ec
#define ActionEntryPool_RemoveByKey       FUN_02072930
#define ActionEntryPool_RemoveUnlocked    FUN_02072964
#define ActionEntryPool_CountByKey        FUN_02072a70
#define QuestSceneFlow_GetInstance        FUN_02072af0
#define QuestSceneFlow_InvokeEnter        FUN_02072ba4
#define QuestSceneFlow_InvokeExit         FUN_02072bd0
#define QuestSceneFlow_InvokeUpdate       FUN_02072bf8
#define UiFlagTuple_ClearPrimary          FUN_02072df8
#define UiFlagTuple_ClearSecondary        FUN_02072e04
#define UiPanelCounter_Reset              FUN_02072f2c
#define UiSyncHeader_Reset                FUN_02072f5c
#define LobbyRecord_Reset                 FUN_02072f74

/* 5. NetSession, Party Lobby & ZoneCard Sync (36) */
#define NetSession_IsPartySlotActive      FUN_02073218
#define NetSession_GetSubMode             FUN_02073310
#define ZoneCard_GetGlobalTable           FUN_020734f4
#define ZoneCard_ApplySyncPacket          FUN_020735e4
#define ZoneCard_ResetModeLocal           FUN_02073650
#define ZoneCard_ResetModeFull            FUN_02073664
#define ZoneCard_ResetAll                 FUN_02073678
#define NetSession_IsOnlineGameState      FUN_020736a0
#define ZoneCardEntry_Ctor                FUN_020737a0
#define ZoneCard_BroadcastTable           FUN_020737c0
#define NetSession_GetWifiSession         FUN_0207381c
#define NetSession_GetLocalPeerTable      FUN_02073834
#define NetSession_GetWifiPeerTable       FUN_02073850
#define NetSession_HasValidSlotPair       FUN_02073954
#define NetSession_RecordError            FUN_02073bbc
#define NetSession_GetLastErrorCode       FUN_02073bfc
#define NetSession_GetLastErrorMode       FUN_02073c08
#define ActionUi_PickRandomSetBit         FUN_02073c58
#define NetSession_Poll                   FUN_02073d9c
#define NetSession_HasWifiError           FUN_02073f2c
#define NetSession_GetWifiErrorState      FUN_02073f44
#define WifiSession_IsActiveState         FUN_02073f7c
#define WifiSession_CountActivePeers      FUN_02073fb0
#define PeerSlotTable_GetRemoteSlot       FUN_02073ff8
#define WifiSession_GetLocalPeerSlot      FUN_02074004
#define NetSession_HandleDisconnectError  FUN_02074520
#define WifiSession_ClearFriendSlots      FUN_02074568
#define WifiSession_SetFriendMode         FUN_0207472c
#define WifiSession_IsOnlineReady         FUN_020748ec
#define WifiSession_GetFriendInviteState  FUN_0207490c
#define WifiSession_SendFriendInvite      FUN_02074930
#define WifiSession_LookupFriendCardId    FUN_02074a08
#define ChildActiveOwner_IsChildActive    FUN_02074cf8
#define ZoneCard_CountOccupiedSlots       FUN_02074d08
#define ChildActiveOwner_ConsumeEvent     FUN_02074d50
#define FieldOverlay_DestroySlot          FUN_02074d9c

/* 6. Handle Table & Remote Player Actor (15) */
#define HandleTable_FindFreeSlot          FUN_02074f94
#define HandleTable_BindSlot              FUN_02074fc4
#define HandleTable_ResolveObject         FUN_02075040
#define HandleTable_IsHandleExpired       FUN_02075054
#define HandleSlot_ClearAndBumpGen        FUN_02075080
#define HandleTable_IsEmpty               FUN_02075090
#define PlayerActor_SetSyncTargetPos      FUN_02075124
#define RemotePlayerActor_Dtor            FUN_0207529c
#define RemotePlayerActor_Delete          FUN_020752a8
#define RemotePlayerActor_TeleportXZ      FUN_02075c68
#define RemotePlayerActor_StartKnockback  FUN_02075e5c
#define RemotePlayerActor_IsInParty       FUN_02075ec8
#define RemotePlayerActor_SetMaxHp        FUN_02075ee0
#define RemotePlayerActor_SetSyncedStat   FUN_02075ee8
#define RemotePlayerActor_GetKind         FUN_02075ef0

/* 7. StageSubObj, StageTrigger & StagePortal (14) */
#define StageBitmaskObj_SetBit            FUN_020763a4
#define StageSoundEmitter_PlayCue         FUN_02076504
#define StagePosSubObj_CopyPosition       FUN_020767dc
#define StagePortalObj_UpdateAndClose     FUN_02076b64
#define StagePortalObj_Create             FUN_02076c34
#define StagePosTuple_InitY               FUN_02076c4c
#define StagePosSubObj_SetParams          FUN_02076c58
#define StagePortalObj_Dtor               FUN_02076ce4
#define StagePortalObj_Delete             FUN_02076cf8
#define StagePortalObj_GetFlagPtr         FUN_02076d14
#define StagePortalObj_GetInteractRadius  FUN_02076d48
#define StageMarkerObj_Ctor               FUN_02076dec
#define StageMarkerObj_Dtor               FUN_02076e20
#define StageMarkerObj_Delete             FUN_02076e2c

/* ---- Forward declarations for inter-batch calls ---- */
extern void FUN_02071948(DamagePopupSlot *slot);
extern ColliderSlot *FUN_02072400(ColliderSlot *slot);
extern ActionEntry *FUN_020728d4(ActionEntryPool *pool, int index);
extern int FUN_02073218(int slot_index);
extern ZoneCardEntry *FUN_020734f4(void);
extern void FUN_02073678(void);
extern ZoneCardEntry *FUN_020737a0(ZoneCardEntry *card);
extern WifiSession *FUN_0207381c(void);
extern PeerSlotTable *FUN_02073834(void);
extern PeerSlotTable *FUN_02073850(void);
extern void FUN_02073bbc(int err_code, u32 err_mode);
extern int FUN_02073f44(void);
extern int FUN_020748ec(WifiSession *session);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ACTION_UI_H */
