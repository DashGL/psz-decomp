/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * NetSync packet dispatch/send, StageDoor/StageSwitch/StagePortal sync,
 * NetAreaMesh/PartyScore/SessionSlotTable, and ItemInfoWin helpers
 * (0x02088c7c..0x0208efd4).
 */
#ifndef PSZ_NET_H
#define PSZ_NET_H

#include <psz_core.h>

/* ---- Codegen-neutral boolean/math helpers (keeps .c bodies E1/E4-free) ---- */
typedef enum NetBoolEnum {
    NET_BOOL_FALSE = 0,
    NET_BOOL_TRUE = 1
} NetBoolEnum;

#define NET_FLAG_ENUM(val, mask)    (((val) & (mask)) ? NET_BOOL_TRUE : NET_BOOL_FALSE)
#define NET_FLAG_BIT(val, mask)     (((val) & (mask)) ? 1 : 0)
#define NET_FLAG_BIT_U32(val, mask) (((val) & (mask)) ? 1u : 0u)
#define NET_FX_MUL_ROUND(a, b)      ((s32)(((s64)(a) * (b) + 0x800) >> 12))
#define NET_ANGLE_HALF_TURN(ang)    ((u16)((ang) + 0x8000))
#define NET_TO_S16(v)               ((s16)(v))
#define NET_TO_S8(v)                ((s8)(v))
#define NET_TO_U16(v)               ((u16)(v))
#define NET_ICON_ZERO(icon_ptr)     vec16_zero((VecFx16 *)(icon_ptr))

/* ---- Protocol & domain constants ---- */
#define NET_PKT_GROUP_GAME          2
#define NET_CMD_PLAYER_POS          1
#define NET_CMD_TWO_HALFWORDS       2
#define NET_CMD_ACTION_POS          3
#define NET_CMD_PLAYER_WARP         4
#define NET_CMD_PLAYER_PARAM        5
#define NET_CMD_EQUIP_ITEM          7
#define NET_CMD_USE_ITEM            8
#define NET_CMD_BYTE_PARAM          10
#define NET_CMD_ENTITY_MOVE         12
#define NET_CMD_SPECIAL_WAIT        16
#define NET_CMD_DOOR_EVENT          17
#define NET_CMD_PLAYER_EMOTE        23
#define NET_CMD_COMPACT_STATE       26
#define NET_CMD_TRIGGER_EVENT       28
#define NET_CMD_PLAYER_TURN         29

#define NET_SIMPLE_ACTION_VCALL27   6
#define NET_SIMPLE_ACTION_RESOURCE  7
#define NET_SIMPLE_ACTION_GUARD_ON  8
#define NET_SIMPLE_ACTION_GUARD_OFF 9

#define NET_PARTY_MAX_SLOTS         4
#define NET_STATUS_PRIMARY_COUNT    6
#define NET_STATUS_BUFF_CHANNELS    2
#define NET_STATUS_SYNC_DURATION    1000
#define NET_HUD_STATE_REMOTE        2
#define NET_PB_GAUGE_FULL           10000
#define NET_ACTOR_FLAG_SYNC_ACTIVE  0x01000000
#define NET_ACTOR_FLAG_MOVE_BIT0    1
#define NET_ACTOR_FLAG_MOVE_BIT1    2
#define NET_ACTION_KIND_MAX         3
#define NET_ACTION_MODE_PRIMARY     1
#define NET_ACTION_MODE_SECONDARY   2
#define NET_CHARGE_PERCENT_MAX      100
#define NET_SENTINEL_NONE           (-1)
#define NET_ENTITY_ID_NONE          (~0u)

#define NET_SWITCH_PKT_TYPE_INIT    1
#define NET_SWITCH_PKT_TYPE_READY   4
#define NET_SWITCH_CMD_GROUP        5
#define NET_SWITCH_CMD_ID           5
#define NET_SWITCH_MASK_BIT0        1u
#define NET_SWITCH_MASK_BIT1        2u
#define NET_SWITCH_KILL_LIMIT       2u
#define NET_SWITCH_TAG_COUNT        2

#define STAGE_PORTAL_COUNT          2
#define STAGE_PORTAL_MODEL_OFFSET   0x28f
#define STAGE_PORTAL_OBJ_TYPE       12
#define STAGE_SWITCH_OBJ_TYPE       13
#define STAGE_FLAG_ACTIVE           1u
#define STAGE_FLAG_OPENING          2u
#define STAGE_DOOR_OPEN_TICKS       15
#define STAGE_DOOR_OFFSET_Z         8806
#define STAGE_PORTAL_ICON_X         (-0x1000)
#define STAGE_PORTAL_ICON_Y         0xc3000

#define NET_MESH_CHILD_SIZE         8u
#define STAGE_DOOR_OBJ_SIZE         88u
#define STAGE_SWITCH_OBJ_SIZE       56u
#define STAGE_PORTAL_OBJ_SIZE       92u
#define ITEM_INFO_WIN_SIZE          96u
#define SESSION_SLOT_COUNT          17
#define SESSION_SLOT_LAST_IDX       17
#define SESSION_SLOT_REC_SIZE       12u
#define SESSION_SLOT_ERR_DUP        (-10)

#define ITEM_ATTR_MASK_7BIT         0x7f
#define ITEM_ATTR_SHIFT_NATIVE      18
#define ITEM_ATTR_SHIFT_ABEAST      11
#define ITEM_ATTR_SHIFT_MACHINE     4
#define ITEM_ATTR_SHIFT_DARK        25
#define ITEM_ATTR_SHIFT_HIT         18
#define ITEM_ATTR_RAW_MASK_HI       0x7f000000
#define ITEM_ATTR_RAW_SHIFT_HI      24
#define ITEM_ATTR_RAW_MASK_NATIVE   0x01fc0000
#define ITEM_ATTR_RAW_MASK_ABEAST   0x0003f800
#define ITEM_ATTR_RAW_MASK_MACHINE  0x000007f0

#ifdef __cplusplus
struct NetSyncActorCpp {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual int kind();
};

#define NET_ACTOR_IS_NOT_LOCAL_KIND(actor_ptr) \
    (((((NetSyncActorCpp *)(actor_ptr))->kind() == 1) ? NET_BOOL_TRUE : NET_BOOL_FALSE) == 0)
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Actor & HUD structs ---- */
typedef void (*NetActorVcall27Fn)(void *actor);
typedef void (*NetActorVcall53Fn)(void *actor, s32 sync_val, s32 flag_a, s32 flag_b);

typedef struct NetActorVtable {
    void *_slots00[27];
    NetActorVcall27Fn on_action_vcall27;    /* [27] +0x6c */
    void *_slots28[25];
    NetActorVcall53Fn on_sync_vcall53;      /* [53] +0xd4 */
} NetActorVtable;

typedef struct NetPlayerHpSub {
    u16 cur_hp;                             /* +0x00 (actor +0x14e) */
    u16 _pad02[2];                          /* +0x02..+0x05 */
    s16 pb_gauge;                           /* +0x06 (actor +0x154) */
} NetPlayerHpSub;

typedef struct NetActor {
    NetActorVtable *vtable;                 /* +0x00 */
    u8 _pad04[0xb0];                        /* +0x04..+0xb3 */
    s32 pos[3];                             /* +0xb4..+0xbf */
    u16 yaw;                                /* +0xc0 */
    u8 _padc2[0x36];                        /* +0xc2..+0xf7 */
    s32 state_flags;                        /* +0xf8 */
    s32 player_id;                          /* +0xfc */
    u8 _pad100[0x4e];                       /* +0x100..+0x14d */
    NetPlayerHpSub hp_sub;                  /* +0x14e..+0x155 */
} NetActor;

typedef struct NetPlayerHudRec {
    u8 _pad00[0x38];                        /* +0x00..+0x37 */
    u16 max_hp;                             /* +0x38 */
} NetPlayerHudRec;

/* ---- NetSync packet layouts ---- */
typedef struct NetKey4 {
    s8 bytes[4];                            /* +0x00..+0x03 */
} NetKey4;

typedef struct NetItemUsePkt {
    s32 header;                             /* +0x00 */
    s32 item_words[4];                      /* +0x04..+0x13 */
    s16 item_arg;                           /* +0x14 */
    s16 slot_idx;                           /* +0x16 */
} NetItemUsePkt;                            /* 0x18 (24) bytes */

typedef struct NetStatusEffectPkt {
    s32 header;                             /* +0x00 */
    s32 target_id;                          /* +0x04 */
    s8 effect_id;                           /* +0x08 */
    s8 level;                               /* +0x09 */
    u16 _pad0a;                             /* +0x0a */
    s32 duration;                           /* +0x0c */
} NetStatusEffectPkt;                       /* 0x10 (16) bytes */

typedef struct NetVcall53Pkt {
    s32 header;                             /* +0x00 */
    s32 target_id;                          /* +0x04 */
    s32 sync_val;                           /* +0x08 */
} NetVcall53Pkt;

typedef struct NetShiftaPkt {
    s32 header;                             /* +0x00 */
    s8 target_slots[NET_PARTY_MAX_SLOTS];   /* +0x04..+0x07 */
    u16 power;                              /* +0x08 */
    s16 duration;                           /* +0x0a */
} NetShiftaPkt;

typedef struct NetBuffPairPkt {
    s32 header;                             /* +0x00 */
    s8 target_slots[NET_PARTY_MAX_SLOTS];   /* +0x04..+0x07 */
    u32 arg_a;                              /* +0x08 */
    u32 arg_b;                              /* +0x0c */
} NetBuffPairPkt;

typedef struct NetJellenPkt {
    s32 header;                             /* +0x00 */
    s8 target_slots[NET_PARTY_MAX_SLOTS];   /* +0x04..+0x07 */
    u32 arg_a;                              /* +0x08 */
} NetJellenPkt;

typedef struct NetHpUpdatePkt {
    s32 header;                             /* +0x00 */
    s8 slot_idx;                            /* +0x04 */
    u8 _pad05;                              /* +0x05 */
    u16 cur_hp;                             /* +0x06 */
    u16 max_hp;                             /* +0x08 */
    s16 pb_gauge;                           /* +0x0a */
} NetHpUpdatePkt;

typedef struct NetPlayerAnimPkt {
    s32 header;                             /* +0x00 */
    s8 slot_idx;                            /* +0x04 */
    s8 _pad05;                              /* +0x05 */
    s8 anim_id;                             /* +0x06 */
    u8 anim_flags;                          /* +0x07 */
} NetPlayerAnimPkt;

typedef struct NetStatusSyncPkt {
    s8 group_id;                            /* +0x00 */
    s8 slot_idx;                            /* +0x01 */
    s8 cmd_id;                              /* +0x02 */
    s8 pkt_size;                            /* +0x03 */
    s8 primary_status;                      /* +0x04 */
    s8 buff_levels[NET_STATUS_BUFF_CHANNELS]; /* +0x05..+0x06 */
} NetStatusSyncPkt;

typedef struct NetPlayerPosPkt {
    s32 header;                             /* +0x00 */
    s32 pos_x;                              /* +0x04 */
    s32 pos_z;                              /* +0x08 */
    s8 slot_idx;                            /* +0x0c */
    u8 pb_ready;                            /* +0x0d */
    u16 yaw;                                /* +0x0e */
} NetPlayerPosPkt;                          /* 0x10 (16) bytes */

typedef struct NetTwoHalfwordPkt {
    u32 header;                             /* +0x00 */
    u16 val_b;                              /* +0x04 */
    s16 val_a;                              /* +0x06 */
} NetTwoHalfwordPkt;                        /* 0x08 (8) bytes */

typedef struct NetActionPosPkt {
    u32 header;                             /* +0x00 */
    s32 pos_x;                              /* +0x04 */
    s32 pos_z;                              /* +0x08 */
    u16 arg_a;                              /* +0x0c */
    u16 arg_b;                              /* +0x0e */
    u16 action_kind;                        /* +0x10 */
    u16 mode_id;                            /* +0x12 */
    s32 actor_id;                           /* +0x14 */
} NetActionPosPkt;                          /* 0x18 (24) bytes */

typedef struct NetPlayerWarpPkt {
    s32 header;                             /* +0x00 */
    s32 pos_x;                              /* +0x04 */
    s32 pos_z;                              /* +0x08 */
    s16 warp_val;                           /* +0x0c */
    u8 warp_flag;                           /* +0x0e */
    s8 slot_idx;                            /* +0x0f */
} NetPlayerWarpPkt;                         /* 0x10 (16) bytes */

typedef struct NetPlayerParamPkt {
    s32 header;                             /* +0x00 */
    s16 param_val;                          /* +0x04 */
    u8 param_flag;                          /* +0x06 */
    s8 slot_idx;                            /* +0x07 */
    s32 primary_id;                         /* +0x08 */
    s32 secondary_id;                       /* +0x0c */
} NetPlayerParamPkt;                        /* 0x10 (16) bytes */

typedef struct NetEquipItemPkt {
    u32 header;                             /* +0x00 */
    u32 item_words[4];                      /* +0x04..+0x13 */
    u32 actor_id;                           /* +0x14 */
} NetEquipItemPkt;                          /* 0x18 (24) bytes */

typedef struct NetEntityMovePkt {
    u32 header;                             /* +0x00 */
    u32 pos_x;                              /* +0x04 */
    u32 pos_y;                              /* +0x08 */
    u32 pos_z;                              /* +0x0c */
    u16 yaw;                                /* +0x10 */
    u8 mode;                                /* +0x12 */
    u8 kind;                                /* +0x13 */
    u32 entity_id;                          /* +0x14 */
} NetEntityMovePkt;                         /* 0x18 (24) bytes */

typedef struct NetSimpleActionPkt {
    u16 hdr_lo;                             /* +0x00 */
    u16 hdr_hi;                             /* +0x02 */
    s16 amount;                             /* +0x04 */
    u16 extra;                              /* +0x06 */
    u16 action_id;                          /* +0x08 */
    u16 actor_id;                           /* +0x0a */
} NetSimpleActionPkt;                       /* 0x0c (12) bytes */

typedef struct NetByteParamPkt {
    u32 header;                             /* +0x00 */
    u32 actor_id;                           /* +0x04 */
    u8 payload[4];                          /* +0x08..+0x0b */
} NetByteParamPkt;                          /* 0x0c (12) bytes */

typedef struct NetSpecialWaitPkt {
    s32 header;                             /* +0x00 */
    s32 source_id;                          /* +0x04 */
    s32 target_id;                          /* +0x08 */
    u8 active_flag;                         /* +0x0c */
    u8 charge_pct;                          /* +0x0d */
    u16 reserved;                           /* +0x0e */
} NetSpecialWaitPkt;                        /* 0x10 (16) bytes */

typedef struct NetDoorEventPkt {
    s32 header;                             /* +0x00 */
    NetKey4 key_a;                          /* +0x04..+0x07 */
    u8 key_b[4];                            /* +0x08..+0x0b */
    s32 arg_x;                              /* +0x0c */
    s32 arg_y;                              /* +0x10 */
} NetDoorEventPkt;                          /* 0x14 (20) bytes */

typedef struct NetTriggerEventPkt {
    s32 header;                             /* +0x00 */
    NetKey4 desc;                           /* +0x04..+0x07 */
    s16 arg_a;                              /* +0x08 */
    s16 arg_b;                              /* +0x0a */
} NetTriggerEventPkt;                       /* 0x0c (12) bytes */

typedef struct NetEmotePkt {
    s32 header;                             /* +0x00 */
    s8 slot_idx;                            /* +0x04 */
    s8 emote_id;                            /* +0x05 */
    u16 emote_val;                          /* +0x06 */
} NetEmotePkt;                              /* 0x08 (8) bytes */

typedef struct NetCompactStatePkt {
    u32 header;                             /* +0x00 */
    s8 slot_idx;                            /* +0x04 */
    s8 reserved;                            /* +0x05 */
    s8 param_a;                             /* +0x06 */
    s8 param_b;                             /* +0x07 */
} NetCompactStatePkt;                       /* 0x08 (8) bytes */

typedef struct NetPlayerTurnPkt {
    s32 header;                             /* +0x00 */
    s32 pos_x;                              /* +0x04 */
    s32 pos_z;                              /* +0x08 */
    s8 slot_idx;                            /* +0x0c */
    u8 reserved;                            /* +0x0d */
    s16 turn_val;                           /* +0x0e */
} NetPlayerTurnPkt;                         /* 0x10 (16) bytes */

typedef struct NetSwitchSyncPkt {
    u8 pkt_type;                            /* +0x00 */
    u8 reserved01;                          /* +0x01 */
    u8 cmd_group;                           /* +0x02 */
    u8 cmd_id;                              /* +0x03 */
    u8 desc_key[4];                         /* +0x04..+0x07 */
    u8 mode;                                /* +0x08 */
    s8 room_arg;                            /* +0x09 */
    u8 mask_flags;                          /* +0x0a */
    u8 linked_tag;                          /* +0x0b */
    s8 diff_id;                             /* +0x0c */
    u8 pad0d[3];                            /* +0x0d..+0x0f */
} NetSwitchSyncPkt;                         /* 0x10 (16) bytes */

/* ---- NetAreaMesh / PartyScore / ListCursor structs ---- */
typedef struct NetObjVtableHost {
    void *vtable;                           /* +0x00 */
} NetObjVtableHost;

typedef struct NetMeshObj {
    void *child_list;                       /* +0x00 */
    u32 mesh_data;                          /* +0x04 */
    u32 mesh_meta;                          /* +0x08 */
    void *buf_a;                            /* +0x0c */
    void *buf_b;                            /* +0x10 */
} NetMeshObj;

typedef struct NetAreaLinkTable {
    u8 _pad00[0x18];                        /* +0x00..+0x17 */
    s8 links[NET_PARTY_MAX_SLOTS];          /* +0x18..+0x1b */
} NetAreaLinkTable;

typedef struct FxVec2 {
    fx32 x;                                 /* +0x00 */
    fx32 y;                                 /* +0x04 */
} FxVec2;

typedef struct PartyScoreTracker {
    u16 totals[NET_PARTY_MAX_SLOTS];        /* +0x00..+0x07 */
    u8 counts[NET_PARTY_MAX_SLOTS];         /* +0x08..+0x0b */
} PartyScoreTracker;

typedef struct ListCursor {
    s32 _unk00;                             /* +0x00 */
    s32 cur_idx;                            /* +0x04 */
    s32 count;                              /* +0x08 */
    s32 wrap_enabled;                       /* +0x0c */
} ListCursor;

/* ---- StageDoor / StageSwitch / StagePortal / SessionSlotTable structs ---- */
typedef struct StageObjInitRec {
    void *desc_ptr;                         /* +0x00 */
    u32 pos_x;                              /* +0x04 */
    u32 pos_y;                              /* +0x08 */
    u32 pos_z;                              /* +0x0c */
    u16 yaw;                                /* +0x10 */
    u8 _pad12[4];                           /* +0x12..+0x15 */
    u8 room_tag;                            /* +0x16 */
} StageObjInitRec;

typedef struct StageDoorDesc {
    s8 kind_id;                             /* +0x00 */
    s8 variant;                             /* +0x01 */
    s8 resource_id;                         /* +0x02 */
    s8 visual_id;                           /* +0x03 */
} StageDoorDesc;

typedef struct StageDoor {
    void *vtable;                           /* +0x00 */
    StageObjInitRec *init_rec;              /* +0x04 */
    u8 _pad08[0x24];                        /* +0x08..+0x2b */
    u16 yaw_extra;                          /* +0x2c */
    u16 _pad2e;                             /* +0x2e */
    void *sub_vtable;                       /* +0x30 */
    u8 _pad34[0x10];                        /* +0x34..+0x43 */
    void *door_vtable;                      /* +0x44 */
    StageDoorDesc *desc;                    /* +0x48 */
    u8 *state_ptr;                          /* +0x4c */
    s32 collider_handle;                    /* +0x50 */
    s32 open_timer;                         /* +0x54 */
} StageDoor;                                /* 0x58 (88) bytes */

typedef struct StageDoorColliderSrc {
    u8 _pad00[0x0c];                        /* +0x00..+0x0b */
    u8 shape_data[4];                       /* +0x0c */
} StageDoorColliderSrc;

typedef struct StageSwitch {
    void *vtable;                           /* +0x00 */
    StageObjInitRec *init_rec;              /* +0x04 */
    u8 _pad08[0x28];                        /* +0x08..+0x2f */
    s8 *kind_ptr;                           /* +0x30 */
    u8 *state_ptr;                          /* +0x34 */
} StageSwitch;                              /* 0x38 (56) bytes */

typedef struct StagePortalIcon {
    s16 icon_id;                            /* +0x00 */
    s16 _pad02;                             /* +0x02 */
    s32 _unk04;                             /* +0x04 */
    s32 pos_x;                              /* +0x08 */
    s32 pos_y;                              /* +0x0c */
} StagePortalIcon;

typedef struct StagePortalPair {
    s32 ids[STAGE_PORTAL_COUNT];            /* +0x00..+0x07 */
} StagePortalPair;

typedef struct StagePortalTable {
    s32 header;                             /* +0x00 */
    StagePortalPair pairs;                  /* +0x04..+0x0b */
} StagePortalTable;

typedef struct StagePortal {
    void *vtable;                           /* +0x00 */
    StageObjInitRec *init_rec;              /* +0x04 */
    u8 _pad08[0x24];                        /* +0x08..+0x2b */
    u16 model_id;                           /* +0x2c */
    u8 sub_state;                           /* +0x2e */
    u8 _pad2f;                              /* +0x2f */
    void *sub_vtable;                       /* +0x30 */
    u8 _pad34[0x0c];                        /* +0x34..+0x3f */
    u16 anim_a;                             /* +0x40 */
    u16 anim_b;                             /* +0x42 */
    s32 portal_idx;                         /* +0x44 */
    s32 flags;                              /* +0x48 */
    void *desc_ptr;                         /* +0x4c */
    u8 *state_ptr;                          /* +0x50 */
    u8 child_obj[8];                        /* +0x54..+0x5b */
} StagePortal;                              /* 0x5c (92) bytes */

typedef struct StageZoneMgr {
    u8 _pad00[0x16];                        /* +0x00..+0x15 */
    s8 active_room;                         /* +0x16 */
} StageZoneMgr;

typedef struct StageRoomRec {
    u8 _pad00[0x20];                        /* +0x00..+0x1f */
    s8 portal_refs[STAGE_PORTAL_COUNT];     /* +0x20..+0x21 */
} StageRoomRec;

typedef struct SessionSlotRec {
    s32 state;                              /* +0x00 */
    s32 slot_idx;                           /* +0x04 */
    s32 key;                                /* +0x08 */
} SessionSlotRec;

typedef struct SessionSlotPayload {
    void *buf;                              /* +0x00 */
} SessionSlotPayload;

/* ---- ItemInfoWin / ItemAttr structs ---- */
typedef struct ItemInfoWin {
    u8 category;                            /* +0x00 */
    u8 _pad01[0x23];                        /* +0x01..+0x23 */
    u32 page_idx;                           /* +0x24 */
    u8 _pad28[0x08];                        /* +0x28..+0x2f */
    void *primary_label;                    /* +0x30 */
    void *secondary_label;                  /* +0x34 */
    u32 label_loaded;                       /* +0x38 */
    s32 cached_ids[NET_PARTY_MAX_SLOTS];    /* +0x3c..+0x4b */
    u8 _pad4c[0x14];                        /* +0x4c..+0x5f */
} ItemInfoWin;                              /* 0x60 (96) bytes */

typedef struct ItemAttrWords {
    s32 header;                             /* +0x00 */
    s32 attr_lo;                            /* +0x04 */
    s32 attr_hi;                            /* +0x08 */
} ItemAttrWords;

typedef struct ItemDescHeader {
    u8 category;                            /* +0x00 */
    u8 sub_kind;                            /* +0x01 */
    u8 slot_vals[2];                        /* +0x02..+0x03 */
} ItemDescHeader;

/* ---- Global data symbol bridges (exact twin symbol names) ---- */
#define g_StagePortalTable          DAT_020f422c
#define g_NetObjVtable              DAT_020faaa0
#define g_StageDoorVtable0          DAT_020faae4
#define g_StageDoorVtable1          DAT_020fab0c
#define g_StageDoorVtable2          DAT_020fab24
#define g_StageSwitchVtable         DAT_020fab40
#define g_StageSubMgr               DAT_02108c54
#define g_GameConfig                DAT_0211a51c
#define g_ItemInfoWin               DAT_0211a568
#define g_StageZoneMgr              D_02108c64
#define g_StagePortalSeq            D_0211a570
#define g_StageSwitchTagTable       G_020FAB30
#define g_StagePortalVtable0        UNK_020faa64
#define g_StagePortalVtable1        UNK_020faa88

/* ---- Batch 6A function symbol bridges (100 functions) ---- */
/* Subsystem 1: NetSync Packet Receive & Send (37) */
#define NetSync_OnRecvItemUse       FUN_0208ca04
#define NetSync_OnRecvStatusEffect  FUN_0208cd04
#define NetSync_OnRecvBuffEffect    FUN_0208cd48
#define NetSync_OnRecvPlayerVcall53 FUN_0208cd94
#define NetSync_OnRecvShifta        FUN_0208d02c
#define NetSync_OnRecvSlow          FUN_0208d060
#define NetSync_OnRecvDeband        FUN_0208d090
#define NetSync_OnRecvJellen        FUN_0208d0c0
#define NetSync_OnRecvHpUpdate      FUN_0208d284
#define NetSync_OnRecvPlayerAnim    FUN_0208d380
#define NetSync_OnRecvStatusSync    FUN_0208d39c
#define NetSync_OnRecvPlayerPos     FUN_0208d400
#define NetSync_SendPlayerPos       FUN_0208d4f0
#define NetSync_SendTwoHalfwords    FUN_0208d560
#define NetSync_SendActionPos1      FUN_0208d594
#define NetSync_InitActionPosPacket FUN_0208d5d0
#define NetSync_SendActionPos2      FUN_0208d5fc
#define NetSync_SendPlayerWarp      FUN_0208d638
#define NetSync_SendPlayerParam     FUN_0208d688
#define NetSync_SendEquipItem       FUN_0208d748
#define NetSync_SendUseItem         FUN_0208d784
#define NetSync_InitEntityMovePkt   FUN_0208d98c
#define NetSync_SendResourceDelta   FUN_0208d9b8
#define NetSync_SendEnterGuard      FUN_0208d9f4
#define NetSync_SendExitGuard       FUN_0208da28
#define NetSync_SendByteParam       FUN_0208da5c
#define NetSync_SendActionVcall27   FUN_0208da98
#define NetSync_SendSpecialWait     FUN_0208dc58
#define NetSync_InitSpecialPacket   FUN_0208dcc4
#define NetSync_SendSpecialCancel   FUN_0208dcec
#define NetSync_SendDoorEvent       FUN_0208dd10
#define NetSync_SendTriggerEvent    FUN_0208dd7c
#define NetSync_SendPlayerEmote     FUN_0208ddcc
#define NetSync_SendCompactState    FUN_0208de20
#define NetSync_SendPlayerTurn      FUN_0208de5c
#define NetSync_BuildSwitchPacket   FUN_0208eb54
#define NetSync_SendSwitchPacket    FUN_0208ebb4

/* Subsystem 2: NetAreaMesh / NetWallMesh / PartyScore / ListCursor (21) */
#define NetObj_SetVtableA           FUN_0208dea8
#define NetObj_SetVtableB           FUN_0208deb4
#define NetObj_NoOpA                FUN_0208dec0
#define NetObj_FreeSelf             FUN_0208dec4
#define NetObj_NoOpB                FUN_0208ded0
#define NetAreaMesh_Init            FUN_0208ded4
#define NetAreaMesh_Dtor            FUN_0208dee4
#define NetAreaMesh_Update          FUN_0208df20
#define NetAreaMesh_HasLink         FUN_0208e1d4
#define FxVec2_Scale                FUN_0208e25c
#define NetAreaMesh_Build           FUN_0208e2a4
#define NetWallMesh_Init            FUN_0208e2d0
#define NetWallMesh_Dtor            FUN_0208e2e8
#define NetWallMesh_Update          FUN_0208e324
#define NetWallMesh_Build           FUN_0208e63c
#define PartyScore_Clear            FUN_0208e668
#define PartyScore_Reset            FUN_0208e67c
#define PartyScore_Add              FUN_0208e684
#define PartyScore_GetValue         FUN_0208e6a0
#define ListCursor_StepDefault      FUN_0208e6b4
#define ListCursor_Move             FUN_0208e6c4

/* Subsystem 3: StageDoor / StageSwitch / SessionSlotTable (23) */
#define StageDoor_FreeSelf          FUN_0208e764
#define StageDoor_NoOp              FUN_0208e770
#define StageDoor_Create            FUN_0208e774
#define Vec3_CopyFromPtrs           FUN_0208e78c
#define StageDoor_Dtor              FUN_0208e860
#define StageDoor_Delete            FUN_0208e8a8
#define StageDoor_Update            FUN_0208e8f4
#define StageDoor_IsOpenComplete    FUN_0208e9d8
#define StageDoor_SetCollision      FUN_0208ea20
#define StageDoor_IsActivated       FUN_0208ecec
#define StageDoor_ResolveLinkedState FUN_0208ed04
#define StageTrigger_FreeSelf       FUN_0208ed3c
#define StageTrigger_NoOp           FUN_0208ed48
#define StageSwitch_GetMappedTag    FUN_0208ee0c
#define StageSwitch_Create          FUN_0208ee28
#define StageSwitch_Ctor            FUN_0208ee40
#define StageSwitch_Dtor            FUN_0208ee80
#define StageSwitch_Delete          FUN_0208ee8c
#define StageSwitch_IsPressed       FUN_0208eea0
#define StageSwitch_EmitEffect      FUN_0208eebc
#define SessionSlotTable_Clear      FUN_0208eeec
#define SessionSlotTable_ReleaseSlot FUN_0208efd4

/* Subsystem 4: StagePortal / EventObj (8) */
#define StagePortal_DrawIcon        FUN_0208c00c
#define StagePortal_CreateIfReferenced FUN_0208c048
#define StagePortal_Ctor            FUN_0208c098
#define StagePortal_Dtor            FUN_0208c0fc
#define StagePortal_Delete          FUN_0208c118
#define StagePortal_Update          FUN_0208c13c
#define StagePortal_QueryState      FUN_0208c1cc
#define StagePortal_NoOp            FUN_0208c204

/* Subsystem 5: ItemInfoWin / ItemAttr Helpers (12) */
#define ItemInfoWin_GetInstance     FUN_02088c7c
#define ItemInfoWin_Create          FUN_02088c88
#define ItemInfoWin_Destroy         FUN_02088cac
#define ItemInfoWin_SetPage         FUN_02088e58
#define ItemInfoWin_HideLabels      FUN_02088ee8
#define UiVec2_Copy                 FUN_0208971c
#define ItemAttr_GetPercent         FUN_02089928
#define ItemAttr_GetTotalPercent    FUN_0208a094
#define ItemDesc_FindActiveSlot     FUN_0208b09c
#define ItemInfoWin_ResetView       FUN_0208b4e8
#define ItemInfoWin_GetPageCount    FUN_0208b514
#define ItemDesc_GetEquipGroup      FUN_0208bb6c

/* ---- External callee symbol bridges ---- */
#define StageObjBase_Ctor           FUN_0203020c
#define StageObjBase_GetPos         FUN_020302e8
#define StageObjBase_Dtor           FUN_020303bc
#define QuestPortal_BaseClose       FUN_0203041c
#define StageObjBase_GetColliderSrc FUN_02030540
#define StageObjBase_SetModelId     FUN_0203067c
#define StageObjBase_GetOwner       FUN_0203068c
#define StageObjChild_Init          FUN_020306e4
#define StageObjChild_Dtor          FUN_020306fc
#define QuestPortalTarget_IsReady   FUN_02030700
#define StageSubMgr_FindState       FUN_02030a98
#define NetMeshList_Ctor            FUN_02030ae4
#define NetMeshList_Dtor            FUN_02030aec
#define NetMeshList_Update          FUN_02030b2c
#define NetMeshList_Bind            FUN_02030b6c
#define StageKey_Copy               FUN_02030d5c
#define StageObj_GetKey             FUN_02030da8
#define StageObj_ResolveStatePtr    FUN_02030dd0
#define QuestManager_GetInstance    FUN_02031a74
#define QuestManager_GetKillTotal   FUN_020323fc
#define AreaManager_GetRoomRecord   FUN_02032ca0
#define StageFx_EmitPos             FUN_02033658
#define StageFx_IsSuppressed        FUN_02033704
#define ColliderMgr_GetInstance     FUN_02034b78
#define ColliderMgr_Register        FUN_020350d0
#define ColliderMgr_Unregister      FUN_02035144
#define NetPacket_InitHeader        FUN_02036094
#define NetPacket_SetMeta           FUN_020360a4
#define PlayerBase_TeleportVec      FUN_02037ff0
#define PlayerEquipItem_Copy        FUN_02039534
#define PlayerEquipItem_Clear       FUN_0203955c
#define PlayerActor_IsDeadScene     FUN_0203ae60
#define PlayerActor_IsBusyCombat    FUN_0203b41c
#define PlayerActor_ApplyStatus     FUN_0203b958
#define PlayerActor_ApplyBuff       FUN_0203b9b0
#define PlayerActor_ApplyShifta     FUN_0203bb14
#define PlayerActor_ApplySlow       FUN_0203bb38
#define PlayerActor_ApplyDeband     FUN_0203bb88
#define PlayerActor_ApplyJellen     FUN_0203bbac
#define PlayerActor_ClearPBGauge    FUN_0203bca0
#define PlayerActor_SetNetAnim      FUN_0203bf20
#define ColliderShape_BuildTemp     FUN_02044c84
#define EnemyMgr_ApplyBuff          FUN_0204e1c0
#define EnemyMgr_ApplyStatus        FUN_0204e254
#define PlayerAction_ApplyResource  FUN_0206fb84
#define PlayerAction_EnterGuard     FUN_0206fd10
#define PlayerAction_ExitGuard      FUN_0206fd64
#define PlayerAction_EnterSpecialWait FUN_0206ff8c
#define PlayerAction_UseItem        FUN_02070110
#define PlayerAction_ApplyEmote     FUN_02070980
#define PlayerBase_SetSyncTargetPos FUN_02075124
#define PlayerActor_SetMaxHp        FUN_02075ee0
#define StageSubObj_Ctor            FUN_02076574
#define StageSubObj_Dtor            FUN_020765f8
#define QuestSpriteCache_GetInstance FUN_02077f3c
#define QuestSpriteCache_GetBattleHandle FUN_02078038
#define ItemSlot_IsValid            FUN_02078188
#define EntityId_IsObject           FUN_02078198
#define GameConfig_IsLocalHost      FUN_02084ce8
#define NetPacket_InitSimpleAction  FUN_02085380
#define PartyMgr_GetMemberActor     FUN_0208555c
#define PartyMgr_GetSlotHudState    FUN_020855bc
#define PartyMgr_GetLocalActor      FUN_02085640
#define PartyMgr_GetSlotActor       FUN_02085684
#define PartyMgr_GetSlotByPlayerId  FUN_02085880
#define PartyMgr_GetSlotHudRec      FUN_02086150
#define PartyMgr_GetSlotHpPtr       FUN_02086558
#define ItemInfoWin_Ctor            FUN_02088bd0
#define ItemInfoWin_Dtor            FUN_02088c34
#define NetAreaMesh_Prepare         FUN_0208df30
#define NetWallMesh_Prepare         FUN_0208e334
#define StageDoor_Ctor              FUN_0208e79c
#define StageDoorFx_UpdateVisual    FUN_020b800c
#define StageDoorFx_ReleaseKind     FUN_020b80c0
#define NetWallMesh_ResetGlobal     FUN_020b80d8
#define psz_delete_buf              FUN_020ba8b4
#define Math_RotateVecY             FUN_020bbfbc
#define NetSession_SendPacket       FUN_020bce3c
#define NetSession_SendPacketFast   FUN_020bce50
#define Sprite_DrawIcon             FUN_020c32b4
#define TextLayer_SetVisible        FUN_020c38f0
#define PortalMenu_GetController    FUN_02129ed4
#define PortalMenu_NotifyClose      FUN_0212a3cc
#define PortalMenu_NotifyActive     FUN_0212a980

/* ---- External prototypes ---- */
extern void FUN_0203020c(void *obj, void *init_rec, s32 obj_type);
extern void FUN_020302e8(void *out_pos, void *obj);
extern void FUN_020303bc(void *obj);
extern void FUN_0203041c(void *obj);
extern StageDoorColliderSrc *FUN_02030540(void *obj);
extern void FUN_0203067c(void *obj, u16 model_id);
extern s32 FUN_0203068c(void *obj);
extern void FUN_020306e4(void *child, void *desc, s32 arg_a, s32 arg_b);
extern void FUN_020306fc(void *child);
extern s32 FUN_02030700(void *child);
extern u8 *FUN_02030a98(void *sub_mgr, void *key);
extern void *FUN_02030ae4(void *list_obj);
extern void FUN_02030aec(void *list_obj);
extern void FUN_02030b2c(void *list_obj);
extern void FUN_02030b6c(void *list_obj, void *mesh_data, s32 arg_a, s32 arg_b);
extern void FUN_02030d5c(void *dst, void *src);
extern void FUN_02030da8(void *out_key, void *obj);
extern u8 *FUN_02030dd0(void *obj);
extern void *FUN_02031a74(void);
extern u32 FUN_020323fc(void *quest_mgr);
extern StageRoomRec *FUN_02032ca0(void *zone_mgr, s32 room_idx);
extern void FUN_02033658(s32 fx_group, s32 fx_id, void *pos);
extern s32 FUN_02033704(void);
extern void *FUN_02034b78(void);
extern s32 FUN_020350d0(void *collider_mgr, void *shape_desc);
extern void FUN_02035144(void *collider_mgr, s32 handle);
extern void FUN_02036094(void *pkt);
extern void FUN_020360a4(void *pkt, s32 group, s32 cmd, s32 size);
extern void FUN_02037ff0(void *actor, void *pos);
extern void FUN_02039534(void *dst, void *src);
extern void FUN_0203955c(void *item);
extern s32 FUN_0203ae60(void *actor);
extern s32 FUN_0203b41c(void *actor);
extern void FUN_0203b958(void *actor, s32 status_id, s32 level, s32 duration);
extern void FUN_0203b9b0(void *actor, s32 buff_id, s32 level, s32 duration);
extern void FUN_0203bb14(void *actor, u32 power, s32 duration);
extern void FUN_0203bb38(void *actor, u32 arg_a, u32 arg_b);
extern void FUN_0203bb88(void *actor, u32 arg_a, u32 arg_b);
extern void FUN_0203bbac(void *actor, u32 arg_a);
extern void FUN_0203bca0(void *actor);
extern void FUN_0203bf20(void *actor, s32 anim_id, u32 anim_flags);
extern s32 FUN_02044c84(void *out_desc, void *shape_src, void *pos, u16 yaw);
extern void FUN_0204e1c0(s32 entity_id, s32 buff_id, s32 level, s32 duration);
extern void FUN_0204e254(s32 entity_id, s32 status_id, s32 level, s32 duration);
extern void FUN_0206fb84(void *actor, s32 delta);
extern void FUN_0206fd10(void *actor);
extern void FUN_0206fd64(void *actor);
extern void FUN_0206ff8c(void *actor, void *pos, u16 yaw, s32 active_flag);
extern void FUN_02070110(void *actor, void *item, s32 item_arg);
extern void FUN_02070980(void *actor, s32 emote_id, u16 emote_val);
extern void FUN_02075124(void *actor, void *pos);
extern void FUN_02075ee0(void *actor, u16 max_hp);
extern void FUN_02076574(void *sub_obj, s32 owner, s32 sub_type);
extern void FUN_020765f8(void *sub_obj);
extern s32 FUN_02077f3c(void);
extern s32 FUN_02078038(s32 cache);
extern s32 FUN_02078188(s32 entity_id);
extern s32 FUN_02078198(s32 entity_id);
extern s32 FUN_02084ce8(s32 *game_cfg);
extern void FUN_02085380(void *pkt);
extern NetActor *FUN_0208555c(s32 slot_idx);
extern s32 FUN_020855bc(s32 slot_idx);
extern NetActor *FUN_02085640(void);
extern NetActor *FUN_02085684(s32 slot_idx);
extern s32 FUN_02085880(s32 player_id);
extern NetPlayerHudRec *FUN_02086150(s32 slot_idx);
extern u16 *FUN_02086558(s32 slot_idx);
extern ItemInfoWin *FUN_02088bd0(void *win);
extern void FUN_02088c34(void *win);
extern void FUN_0208b4e8(ItemInfoWin *win);
extern StagePortal *FUN_0208c098(StagePortal *portal, void *owner, s32 portal_idx);
extern void *FUN_0208d5d0(NetActionPosPkt *pkt);
extern void *FUN_0208dcc4(NetSpecialWaitPkt *pkt);
extern s32 FUN_0208df30(void *mesh);
extern s32 FUN_0208e334(void *mesh);
extern PartyScoreTracker *FUN_0208e668(PartyScoreTracker *tracker);
extern s32 FUN_0208e6c4(ListCursor *cursor, s32 direction, s32 allow_wrap, s32 page_step);
extern StageDoor *FUN_0208e79c(void *door, void *init_rec);
extern void *FUN_0208eb54(NetSwitchSyncPkt *pkt, void *desc_key, s32 mode, s32 room_arg, u8 mask_flags, u8 linked_tag, s32 diff_id);
extern u8 *FUN_0208ed04(StageDoor *door);
extern s32 FUN_0208ee0c(s32 kind);
extern StageSwitch *FUN_0208ee40(StageSwitch *sw, void *init_rec);
extern void FUN_020b800c(s32 kind, s32 state, s32 visual_id, void *pos, s32 yaw);
extern void FUN_020b80c0(s32 resource_id);
extern void FUN_020b80d8(void);
extern void FUN_020ba8b4(void *ptr);
extern void FUN_020bbfbc(void *vec, u16 angle);
extern void FUN_020bce3c(void *pkt);
extern void FUN_020bce50(void *pkt);
extern void FUN_020c32b4(void *icon, s32 handle);
extern void FUN_020c38f0(void *layer, s32 visible);
extern void *FUN_02129ed4(void);
extern void FUN_0212a3cc(void *ctrl, s32 x, s32 z, s32 portal_id, s32 arg);
extern void FUN_0212a980(void *ctrl, s32 portal_id);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_NET_H */
