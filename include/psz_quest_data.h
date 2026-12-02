/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * quest data, story flags, quest portal triggers, quest tracker, party quest
 * sync flags, and quest HUD/transition state (0x02077114..0x02079f10).
 */
#ifndef PSZ_QUEST_DATA_H
#define PSZ_QUEST_DATA_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Domain constants */
#define QUEST_PARTY_MAX             4
#define QUEST_PARTY_FLAG_BIT_MAX    6
#define QUEST_PARTY_FLAG_BUSY_BIT   0x00000002u
#define QUEST_PARTY_SLOT_ACTIVE_MIN 1u
#define QUEST_PARTY_SLOT_ACTIVE_MAX 2u
#define QUEST_STORY_FLAG_COUNT      256
#define QUEST_ID_MULTI_DIVISOR      100000
#define QUEST_ID_DIGIT_BASE         10
#define QUEST_ID_MULTI_DIGIT        1
#define QUEST_DIGIT_COUNT           10
#define QUEST_DIGIT_MAX_VALUE       0x540be3ff
#define QUEST_DIGIT_BLANK           (-1)
#define QUEST_BANNER_ACTIVE_MODE    4
#define QUEST_BANNER_TIMEOUT_FRAMES 300
#define QUEST_BANNER_VISIBLE_BIT    0x00000001u
#define QUEST_PORTAL_TARGET_BIT     0x00000001u
#define QUEST_OBJ_STATE_MASK        0x00000018u
#define QUEST_OBJ_STATE_DONE        1u
#define QUEST_STORY_EVENT_QUEUED    0x0001u
#define QUEST_SAVE_UNLOCK_BIT       0x00100000u
#define QUEST_SPRITE_HANDLE_NONE    (-1)
#define QUEST_TRANSITION_NONE       (-1)
#define QUEST_TRANSITION_STATE_NONE 0
#define QUEST_TRANSITION_STATE_NEXT 12
#define QUEST_SCENE_FLOW_CALLBACK   0x0f
#define QUEST_PARTY_HUD_ENABLED_BIT 0x00000004u

/* Entity ID classification ranges (FUN_02078188..FUN_020781c8) */
#define ITEM_SLOT_MIN               0
#define ITEM_SLOT_MAX               3
#define ENTITY_OBJECT_ID_FIRST      4
#define ENTITY_OBJECT_ID_LAST       515
#define ENTITY_CLASS_ID_FIRST       0x204
#define ENTITY_CLASS_ID_LAST        0x283
#define ENTITY_ID_COUNT             645

/* Quest session start validation error codes (FUN_020788c0) */
#define QUEST_START_OK              0
#define QUEST_START_ERR_CONFIG      1
#define QUEST_START_ERR_ACTIVE      2
#define QUEST_START_ERR_PARTY       3
#define QUEST_START_ERR_FLAGS       4

/* Quest portal kind classification (FUN_0207725c) */
#define QUEST_PORTAL_KIND_WARP      0
#define QUEST_PORTAL_KIND_DIRECT    1
#define QUEST_PORTAL_KIND_AREA      2
#define QUEST_PORTAL_KIND_AREA_DEMO 3

/* Quest packet header constants (FUN_02079c14) */
#define QUEST_PACKET_TYPE_INIT      1
#define QUEST_PACKET_TYPE_READY     3
#define QUEST_PACKET_SUBTYPE        5
#define QUEST_PACKET_VERSION        2

/* Struct definitions */
typedef void (*QuestFinishCallback)(void);

typedef struct QuestAreaKeyBuf {
    u8 bytes[0x14];             /* +0x00..+0x13: AreaKey buffer */
} QuestAreaKeyBuf;

typedef struct QuestPortalDesc {
    u32 _unk00;                 /* +0x00 */
    s32 menu_param_a;           /* +0x04 */
    u32 _unk08;                 /* +0x08 */
    s32 menu_param_b;           /* +0x0c */
    u16 _unk10;                 /* +0x10 */
    s8 kind;                    /* +0x12 */
    u8 _pad13;                  /* +0x13 */
} QuestPortalDesc;

typedef struct QuestPortalTarget {
    u8 _pad00[0xe4];            /* +0x00..+0xe3 */
    u32 flags;                  /* +0xe4: bit 0 = portal target flag */
} QuestPortalTarget;

typedef struct QuestPortal {
    u32 _unk00;                 /* +0x00 */
    QuestPortalDesc *desc;      /* +0x04 */
    u8 _pad08[0x26];            /* +0x08..+0x2d */
    u8 active_flag;             /* +0x2e */
    u8 _pad2f[0x19];            /* +0x2f..+0x47 */
    QuestPortalTarget *target;  /* +0x48 */
} QuestPortal;

typedef struct QuestObjectiveEntry {
    union {
        u32 flags;              /* +0x00: full flag word (bits 3..4 = state) */
        struct {
            u32 _low_bits : 3;
            u32 state : 2;
            u32 _high_bits : 27;
        } bits;
    } attr;                     /* +0x00 */
    u32 key;                    /* +0x04 */
    u8 _rest[0x24];             /* +0x08..+0x2b */
} QuestObjectiveEntry;          /* 0x2c (44) bytes */

typedef struct QuestBankSlot {
    u32 valid;                  /* +0x00 */
    u32 value;                  /* +0x04 */
} QuestBankSlot;                /* 8 bytes */

typedef struct QuestTracker {
    u8 _pad00[0x2c];                  /* +0x00..+0x2b */
    QuestObjectiveEntry objectives[2];/* +0x2c..+0x83 */
    u8 _pad84[0x24];                  /* +0x84..+0xa7 */
    s32 objective_count;              /* +0xa8 */
    u8 _padac[0x28];                  /* +0xac..+0xd3 */
    u32 status;                       /* +0xd4 */
    QuestBankSlot banks[2][3];        /* +0xd8..+0x107 */
    u8 _pad108[0x08];                 /* +0x108..+0x10f */
    u32 dirty_flag;                   /* +0x110 */
    u32 active_id;                    /* +0x114 */
    u32 sub_state;                    /* +0x118 */
    u32 cb_pending;                   /* +0x11c */
    QuestFinishCallback finish_cb;    /* +0x120 */
    u32 event_pending;                /* +0x124 */
    u32 signal_a;                     /* +0x128 */
    u32 signal_b;                     /* +0x12c */
    u32 signal_c;                     /* +0x130 */
    u32 abort_flag;                   /* +0x134 */
    u32 lock_flag;                    /* +0x138 */
} QuestTracker;

typedef struct QuestSceneFlow {
    s32 _unk00;                 /* +0x00 */
    s32 prev_state;             /* +0x04 */
    s32 curr_state;             /* +0x08 */
} QuestSceneFlow;

typedef struct QuestSpriteCache {
    s32 menu_handle;            /* +0x00 */
    s32 battle_handle;          /* +0x04 */
    s32 map_handle;             /* +0x08 */
} QuestSpriteCache;

typedef struct QuestRng {
    u64 *state;                 /* +0x00 */
} QuestRng;

typedef struct StoryFlagsState {
    u16 pending_a_flags;          /* +0x00: bit 0 = event A queued */
    volatile u16 pending_b_flags; /* +0x02: bit 0 = event B queued */
    volatile s32 session_seq;     /* +0x04 */
    u8 _pad08[0x0c];              /* +0x08..+0x13 */
    s32 active_quest_id;          /* +0x14: >= 0 when quest active */
    s8 abort_allowed;             /* +0x18 */
    u8 _pad19[0x43];              /* +0x19..+0x5b */
    u32 event_b_extra;            /* +0x5c */
} StoryFlagsState;

typedef struct QuestPendingSlotIds {
    volatile s32 slot_a;        /* +0x00 */
    volatile s32 slot_b;        /* +0x04 */
} QuestPendingSlotIds;

typedef struct QuestModeState {
    u16 flags;                  /* +0x00 */
    u8 _pad02[0x06];            /* +0x02..+0x07 */
    s32 quest_id;               /* +0x08 */
    s8 stage_slot;              /* +0x0c */
    s8 area_slot;               /* +0x0d */
    u8 _pad0e[0x02];            /* +0x0e..+0x0f */
} QuestModeState;

typedef struct QuestEventRecord {
    u8 body[0x18];              /* +0x00..+0x17 */
    u32 extra_word;             /* +0x18 */
} QuestEventRecord;

typedef struct QuestSaveData {
    u8 _pad000[0xd28];          /* +0x000..+0xd27 */
    QuestModeState quest_mode;  /* +0xd28..+0xd37 */
    u32 _pad_d38;               /* +0xd38 */
    s32 quest_progress;         /* +0xd3c */
    u8 _pad_d40[0x10];          /* +0xd40..+0xd4f */
    u32 unlock_flags;           /* +0xd50: bit 0x100000 = feature unlocked */
    u8 _pad_d54[0x18];          /* +0xd54..+0xd6b */
    u16 active_quest_code;      /* +0xd6c */
} QuestSaveData;

typedef struct QuestPartyMemberInfo {
    s8 status;                  /* +0x00: 1 = busy */
} QuestPartyMemberInfo;

typedef struct QuestBannerModel {
    u32 _pad00[6];              /* +0x00..+0x17 */
    u32 flags;                  /* +0x18: bit 0 = visible */
} QuestBannerModel;

typedef struct QuestBanner {
    u8 _pad00[0x8c];            /* +0x00..+0x8b */
    QuestBannerModel *model;    /* +0x8c */
    u8 _pad90[0x58];            /* +0x90..+0xe7 */
    s32 mode;                   /* +0xe8 */
    s32 _pad_ec;                /* +0xec */
    s32 enabled;                /* +0xf0 */
    s32 timer;                  /* +0xf4 */
    s32 anim_playing;           /* +0xf8 */
} QuestBanner;

typedef struct QuestTransitionState {
    s32 next_quest_id;          /* +0x00 (-1 when none) */
    s32 dest_slot_a;            /* +0x04 (-1 when none) */
    s32 dest_slot_b;            /* +0x08 */
    s32 dest_slot_c;            /* +0x0c */
    s32 ready;                  /* +0x10 */
} QuestTransitionState;

typedef struct QuestPacketSrc {
    s8 byte0;                   /* +0x00 */
    s8 byte1;                   /* +0x01 */
    s8 byte2;                   /* +0x02 */
    u8 byte3;                   /* +0x03 */
} QuestPacketSrc;

typedef struct QuestPacketHeader {
    u8 type;                    /* +0x00 */
    u8 _pad01;                  /* +0x01 */
    u8 subtype;                 /* +0x02 */
    u8 version;                 /* +0x03 */
    s8 payload_a;               /* +0x04 */
    s8 payload_b;               /* +0x05 */
    s8 payload_c;               /* +0x06 */
    u8 payload_d;               /* +0x07 */
    u16 reserved_flags;         /* +0x08 */
    s8 target_slot;             /* +0x0a */
    u8 arg_byte;                /* +0x0b */
} QuestPacketHeader;            /* 12 (0x0c) bytes */

typedef struct QuestPartyHud {
    u8 _pad00[0x34];            /* +0x00..+0x33 */
    u8 *slot_mask_ptr;          /* +0x34 */
    u32 flags;                  /* +0x38: bit 2 = overlay HUD enabled */
} QuestPartyHud;

/* Target readable function bridges (70 functions, 0x02077114..0x02079f10) */
#define QuestPortal_OnClose              FUN_02077114
#define QuestPortal_CanActivate          FUN_02077144
#define QuestPortal_GetKind              FUN_0207725c
#define QuestPortal_GetSlotIndex         FUN_020772b0
#define QuestPortal_SetTargetFlag        FUN_02077594
#define QuestPortal_IsSpecialKind        FUN_02077664

#define QuestTracker_GetInstance         FUN_02077930
#define QuestTracker_MarkDirty           FUN_02077a84
#define QuestTracker_MarkObjectiveDone   FUN_02077aa0
#define QuestTracker_ClearObjectiveState FUN_02077ad0
#define QuestTracker_IsObjectiveDone     FUN_02077b00
#define QuestTracker_GetBankSlotValue    FUN_02077cc8
#define QuestTracker_GetStatus           FUN_02077d50
#define QuestTracker_SetActiveId         FUN_02077d90
#define QuestTracker_GetActiveId         FUN_02077d98
#define QuestTracker_GetSubState         FUN_02077da8
#define QuestTracker_InvokeFinishCb      FUN_02077dd4
#define QuestTracker_SetEventPending     FUN_02077e10
#define QuestTracker_ConsumeSignalB      FUN_02077e48
#define QuestTracker_ConsumeSignalA      FUN_02077e58
#define QuestTracker_ConsumeSignalC      FUN_02077e68
#define QuestTracker_ClearLockFlag       FUN_02077e78
#define QuestTracker_SetLockFlag         FUN_02077e84
#define QuestTracker_ClearAbortFlag      FUN_02077e90

#define QuestSpriteCache_GetInstance     FUN_02077f3c
#define QuestSpriteCache_GetMenuHandle   FUN_02077fec
#define QuestSpriteCache_GetBattleHandle FUN_02078038
#define QuestSpriteCache_EnsureMapHandle FUN_02078064
#define QuestSpriteCache_GetMapHandle    FUN_020780b0
#define QuestRng_GetInstance             FUN_020780f4
#define QuestRng_NextSeed16              FUN_02078158
#define QuestRng_NextScaled              FUN_0207816c
#define ItemSlot_IsValid                 FUN_02078188
#define EntityId_IsObject                FUN_02078198
#define EntityId_IsClassRange            FUN_020781b0
#define EntityId_IsInBounds              FUN_020781c8

#define StoryFlags_ResetAll              FUN_0207820c
#define StoryFlags_QueueEventB           FUN_02078244
#define StoryFlags_QueueEventA           FUN_02078294
#define StoryFlags_PopPendingEvent       FUN_020782e8
#define StoryFlags_PeekPendingEvent      FUN_02078310
#define QuestStory_GetActiveQuestId      FUN_02078348
#define QuestMode_BeginQuest             FUN_0207836c
#define StoryFlags_IsFlagIndexValid      FUN_02078620
#define QuestSession_ValidateStart       FUN_020788c0
#define QuestSession_CanAbort            FUN_0207890c
#define QuestSession_ArePartyFlagsClear  FUN_02078968
#define PartyQuestFlags_Set              FUN_02078a24
#define QuestSession_IsFeatureUnlocked   FUN_02078a3c
#define QuestSession_ArePartyReady       FUN_02078a98
#define StoryFlags_ClearSession          FUN_02078c80
#define QuestId_IsMultiplayer            FUN_02078ccc
#define PartyQuestFlags_TestBit          FUN_02078cec
#define QuestSlotRegistry_Get            FUN_02078d5c
#define QuestSlotRegistry_Unregister     FUN_02078d90

#define QuestBanner_SetVisible           FUN_02078ff0
#define QuestBanner_Update               FUN_02079044
#define QuestHud_GetInstance             FUN_02079114
#define QuestHud_FormatDigits            FUN_02079238
#define QuestHud_GetGlyphIndex           FUN_020792a4
#define QuestTransition_Commit           FUN_02079308
#define QuestTransition_Reset            FUN_0207935c
#define QuestTransition_MarkReady        FUN_02079370
#define QuestTransition_SetDestSlotA     FUN_02079388
#define QuestTransition_SetDestSlotC     FUN_020793a0
#define QuestTransition_SetNextQuest     FUN_020793bc
#define QuestTransition_SetDestSlotB     FUN_020793c8
#define QuestPacket_InitHeader           FUN_02079c14
#define QuestPartyHud_SyncAll            FUN_02079c7c
#define QuestPartyHud_ClearOverlay       FUN_02079f10

/* Callee bridges */
#define QuestPortal_BaseClose            FUN_0203041c
#define QuestPortalTarget_IsReady        FUN_02030700
#define QuestRng_Step                    FUN_02030d20
#define AreaManager_CopyCurrentKey       FUN_02032dfc
#define AreaManager_CanLeave             FUN_02032e14
#define QuestBanner_IsAnimPlaying        FUN_02038774
#define QuestBanner_BaseUpdate           FUN_02038e40
#define AreaKey_GetDemoCutscene          FUN_0206d3dc
#define QuestSceneFlow_GetInstance       FUN_02072af0
#define QuestSceneFlow_RequestState      FUN_02072c20
#define QuestEventRecord_Copy            FUN_02078268
#define QuestStory_GetDefaultDesc        FUN_0207832c
#define QuestMode_Reset                  FUN_020783b0
#define QuestMode_ApplyDesc              FUN_020783c0
#define StoryFlags_TriggerEvent          FUN_02078ae0
#define QuestSession_CanTriggerPortal    FUN_02078b6c
#define QuestBanner_SetHidden            FUN_02078f88
#define QuestPartyHud_UpdateSlot         FUN_02079f28
#define GameConfig_IsSingleplayer        FUN_02084be8
#define GameConfig_IsMultiplayer         FUN_02084bf8
#define GameConfig_IsBlocked             FUN_02084c2c
#define GameConfig_GetLocalSlot          FUN_02084c78
#define GameConfig_IsQuestReady          FUN_02084ce8
#define PartyMgr_GetActiveCount          FUN_02085438
#define PartyMgr_GetMemberId             FUN_020854f8
#define PartyMgr_GetSlotHudState         FUN_020855bc
#define PartyMgr_GetSlotState            FUN_020855fc
#define PartyMgr_GetMemberInfo           FUN_020856f4
#define SaveMgr_GetInstance              FUN_02086e3c
#define SaveMgr_GetActiveSave            FUN_020870c4
#define SpriteMgr_GetInstance            FUN_020c1fc8
#define SpriteMgr_LoadSheet              FUN_020c2438
#define NetMgr_NotifyTransition          FUN_020c2d94
#define PortalMenu_GetController         FUN_02129ed4
#define PortalMenu_NotifyClose           FUN_0212a3cc
#define PartyHudOverlay_GetInstance      FUN_overlay_4__0212bde0
#define PartyHudOverlay_Clear            FUN_overlay_4__0212be48

/* Function prototypes */
extern void FUN_02077114(QuestPortal *portal);
extern int FUN_02077144(QuestPortal *portal, int blocked);
extern int FUN_0207725c(QuestPortal *portal);
extern int FUN_020772b0(QuestPortal *portal, int *out_slot);
extern void FUN_02077594(QuestPortal *portal, u32 mode);
extern int FUN_02077664(QuestPortal *portal);

extern int FUN_02077930(void);
extern void FUN_02077a84(QuestTracker *tracker);
extern void FUN_02077aa0(QuestTracker *tracker, u32 key);
extern void FUN_02077ad0(QuestTracker *tracker, u32 key);
extern int FUN_02077b00(QuestTracker *tracker, u32 key);
extern u32 FUN_02077cc8(QuestTracker *tracker, int bank, int slot);
extern u32 FUN_02077d50(QuestTracker *tracker);
extern QuestTracker *FUN_02077d90(QuestTracker *tracker, u32 active_id);
extern u32 FUN_02077d98(QuestTracker *tracker);
extern u32 FUN_02077da8(QuestTracker *tracker);
extern void FUN_02077dd4(QuestTracker *tracker);
extern void FUN_02077e10(QuestTracker *tracker);
extern u32 FUN_02077e48(QuestTracker *tracker);
extern u32 FUN_02077e58(QuestTracker *tracker);
extern u32 FUN_02077e68(QuestTracker *tracker);
extern void FUN_02077e78(QuestTracker *tracker);
extern void FUN_02077e84(QuestTracker *tracker);
extern void FUN_02077e90(QuestTracker *tracker);

extern int FUN_02077f3c(void);
extern int FUN_02077fec(QuestSpriteCache *cache);
extern int FUN_02078038(QuestSpriteCache *cache);
extern void FUN_02078064(QuestSpriteCache *cache);
extern int FUN_020780b0(QuestSpriteCache *cache);
extern int FUN_020780f4(void);
extern u16 FUN_02078158(void);
extern u32 FUN_0207816c(QuestRng *rng, u32 scale);
extern int FUN_02078188(int slot_id);
extern int FUN_02078198(int entity_id);
extern int FUN_020781b0(int entity_id);
extern int FUN_020781c8(int entity_id);

extern void FUN_0207820c(void);
extern void FUN_02078244(QuestEventRecord *rec);
extern void FUN_02078294(QuestEventRecord *rec);
extern int FUN_020782e8(QuestEventRecord *out_rec);
extern QuestEventRecord *FUN_02078310(void);
extern int FUN_02078348(void);
extern int FUN_0207836c(u16 *quest_desc);
extern int FUN_02078620(void *table, int flag_index);
extern int FUN_020788c0(void);
extern int FUN_0207890c(void);
extern int FUN_02078968(void);
extern void FUN_02078a24(int slot_idx, u32 *flags_ptr);
extern int FUN_02078a3c(void);
extern int FUN_02078a98(void);
extern void FUN_02078c80(int clear_party);
extern int FUN_02078ccc(int quest_id);
extern int FUN_02078cec(int slot_idx, int bit_idx);
extern void *FUN_02078d5c(int slot_idx);
extern void FUN_02078d90(void *entry, int slot_idx);

extern void FUN_02078ff0(QuestBanner *banner, int visible);
extern void FUN_02079044(QuestBanner *banner);
extern int FUN_02079114(void);
extern void FUN_02079238(void *hud, s16 *out_digits, int number, int zero_pad);
extern u16 FUN_020792a4(void *hud, int digit, u32 style);
extern void FUN_02079308(int notify_net);
extern void FUN_0207935c(QuestTransitionState *trans);
extern void FUN_02079370(void);
extern void FUN_02079388(int val);
extern void FUN_020793a0(int val);
extern void FUN_020793bc(int val);
extern void FUN_020793c8(int val);
extern void FUN_02079c14(QuestPacketHeader *pkt, QuestPacketSrc *src, u32 arg_byte);
extern void FUN_02079c7c(QuestPartyHud *hud);
extern void FUN_02079f10(QuestPartyHud *hud);

/* Callee prototypes */
extern void FUN_0203041c(QuestPortal *portal);
extern int FUN_02030700(QuestPortalTarget *target);
extern u32 FUN_02030d20(u64 *rng_state, u32 scale);
extern void FUN_02032dfc(QuestAreaKeyBuf *out_key, int area_mgr);
extern int FUN_02032e14(void *area_mgr);
extern int FUN_02038774(QuestBanner *banner);
extern void FUN_02038e40(QuestBanner *banner);
extern int FUN_0206d3dc(QuestAreaKeyBuf *key, int out_mode);
extern QuestSceneFlow *FUN_02072af0(void);
extern void FUN_02072c20(QuestSceneFlow *flow, int state_id, int immediate);
extern void FUN_02078268(QuestEventRecord *dst, QuestEventRecord *src);
extern int FUN_0207832c(void);
extern void FUN_020783b0(QuestModeState *mode);
extern void FUN_020783c0(QuestModeState *mode, u16 *quest_desc);
extern void FUN_02078ae0(int event_kind);
extern int FUN_02078b6c(int arg);
extern void FUN_02078f88(QuestBanner *banner, int hidden);
extern void FUN_02079f28(QuestPartyHud *hud, int slot_idx, int active);
extern int FUN_02084be8(void *config);
extern int FUN_02084bf8(void *config);
extern int FUN_02084c2c(void *config);
extern int FUN_02084c78(void *config);
extern int FUN_02084ce8(void *config);
extern int FUN_02085438(void);
extern int FUN_020854f8(int slot_idx);
extern u32 FUN_020855bc(int slot_idx);
extern u32 FUN_020855fc(int slot_idx);
extern QuestPartyMemberInfo *FUN_020856f4(int member_id);
extern void *FUN_02086e3c(void);
extern QuestSaveData *FUN_020870c4(void *save_mgr);
extern void *FUN_020c1fc8(void);
extern s32 FUN_020c2438(void *sprite_mgr, char *path_a, char *path_b, int kind);
extern void FUN_020c2d94(int arg_a, int arg_b, int arg_c);
extern void *FUN_02129ed4(void);
extern void FUN_0212a3cc(void *ctrl, s32 param_a, s32 param_b, int kind, int arg);
extern void *FUN_overlay_4__0212bde0(void);
extern void FUN_overlay_4__0212be48(void);

/* Exact global symbol bridges */
#define g_QuestMapSpritePathA      D_020fa264
#define g_QuestMapSpritePathB      D_020fa274
#define g_QuestPendingSlotIds      DAT_020fa284
#define g_QuestAreaMgrPtr          UNK_02108c64
#define g_QuestAreaMgrHandle       D_02108c64
#define g_QuestTrackerPtr          DAT_0211a3ac
#define g_QuestSpriteCachePtr      DAT_0211a3b0
#define g_QuestRngPtr              DAT_0211a3b4
#define g_StoryFlags               DAT_0211a3b8
#define g_StoryFlagsAlias          D_0211a3b8
#define g_QuestModeState           DAT_0211a3c4
#define g_QuestModeStateAlias      D_0211a3c4
#define g_QuestModeStateUnk        UNK_0211a3c4
#define g_PartyQuestFlags          DAT_0211a3d4
#define g_PartyQuestFlagsAlias     D_0211a3d4
#define g_StoryEventSlotA          D_0211a3e4
#define g_StoryEventSlotB          DAT_0211a3fc
#define g_QuestSlotRegistryData    data_0211a418
#define g_QuestSlotRegistryAlias   D_0211a418
#define g_QuestHudPtr              DAT_0211a428
#define g_QuestTransition          DAT_0211a42c
#define g_QuestTransitionAlias     G_0211A42C
#define g_GameConfig               DAT_0211a51c

extern char D_020fa264[];
extern char D_020fa274[];
extern QuestPendingSlotIds DAT_020fa284;
extern void *UNK_02108c64;
extern int D_02108c64;
extern int DAT_0211a3ac[];
extern int DAT_0211a3b0[];
extern int DAT_0211a3b4[];
extern StoryFlagsState DAT_0211a3b8;
extern StoryFlagsState D_0211a3b8;
extern QuestModeState DAT_0211a3c4;
extern QuestModeState D_0211a3c4;
extern QuestModeState UNK_0211a3c4;
extern u32 DAT_0211a3d4[QUEST_PARTY_MAX];
extern u32 D_0211a3d4[QUEST_PARTY_MAX];
extern QuestEventRecord D_0211a3e4;
extern QuestEventRecord DAT_0211a3fc;
extern void *data_0211a418[QUEST_PARTY_MAX];
extern void *D_0211a418[QUEST_PARTY_MAX];
extern int DAT_0211a428[];
extern QuestTransitionState DAT_0211a42c;
extern QuestTransitionState G_0211A42C;
extern u8 DAT_0211a51c[];

/* Codegen-preserving inline/macro helpers for clean zero-cast bodies */
enum { QUEST_BOOL_FALSE = 0, QUEST_BOOL_TRUE = 1 };

#define Quest_IsBoolTrue(cond) \
    ((cond) ? QUEST_BOOL_TRUE : QUEST_BOOL_FALSE)

#define Quest_IsBoolInt(cond) \
    ((cond) ? 1 : 0)

#define QuestPortal_IsAreaGated(portal_kind) \
    ((u32)((portal_kind) - QUEST_PORTAL_KIND_AREA) <= 1u)

#define QuestParty_IsSlotActive(slot_state) \
    ((u32)((slot_state) - QUEST_PARTY_SLOT_ACTIVE_MIN) <= 1u)

#define QuestStory_ActiveIdVolatile() \
    (*(volatile s32 *)&g_StoryFlags.active_quest_id)

#define QuestStory_HasActiveQuest() \
    Quest_IsBoolTrue(g_StoryFlags.active_quest_id >= 0)

#define QuestStory_HasActiveQuestInt() \
    Quest_IsBoolInt(QuestStory_ActiveIdVolatile() >= 0)

#define QuestBanner_ModelIsVisible(mdl) \
    Quest_IsBoolTrue(((mdl)->flags & QUEST_BANNER_VISIBLE_BIT))

#define QuestSave_HasUnlockBit(save_data) \
    Quest_IsBoolTrue(((save_data)->unlock_flags & QUEST_SAVE_UNLOCK_BIT))

#define QuestPartyMember_IsBusy(member) \
    Quest_IsBoolTrue((member)->status == 1)

#define QuestParty_HasBusyFlag(slot_idx) \
    Quest_IsBoolInt((g_PartyQuestFlags[(slot_idx)] & QUEST_PARTY_FLAG_BUSY_BIT))

#define QuestParty_TestFlagBitInt(word, bit_idx) \
    Quest_IsBoolInt((word) & (1u << (bit_idx)))

#define QuestPortal_TargetReadyInt(target_ptr) \
    Quest_IsBoolInt(QuestPortalTarget_IsReady(target_ptr))

#define QuestRng_Low16(seed64) \
    ((u16)((seed64) & 0xffffULL))

#ifdef __cplusplus
}
#endif

#endif /* PSZ_QUEST_DATA_H */
