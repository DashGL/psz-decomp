/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * AreaMapData / RoomGrid, AreaCamera, GameConfig, PartyMgr, and SaveMgr /
 * SaveProfile / SaveBufMgr subsystems (0x02083128..0x02087f48).
 */
#ifndef PSZ_SAVE_H
#define PSZ_SAVE_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral boolean/selection helpers (keeps .c bodies E4-free) ---- */
typedef enum PszBoolEnum {
    PSZ_ENUM_FALSE = 0,
    PSZ_ENUM_TRUE = 1
} PszBoolEnum;

#define PSZ_BOOL_INT(cond)        ((cond) ? 1 : 0)
#define PSZ_CMP_GT(a, b)          ((((a) > (b)) ? PSZ_ENUM_TRUE : PSZ_ENUM_FALSE) != 0)
#define PSZ_CMP_LT(a, b)          ((((a) < (b)) ? PSZ_ENUM_TRUE : PSZ_ENUM_FALSE) != 0)
#define SAVE_CARD_ERR_FROM_OK(ok) ((ok) ? PSZ_ENUM_FALSE : PSZ_ENUM_TRUE)
#define PSZ_READ_STACK_FX32(var)  (*(fx32 *)(((u32)&(var)) & 0xFFFFFFFFFFFFFFFFULL))
#define PSZ_RELOAD_S32(ptr)       (*(s32 *)(ptr))

/* Stride-first PartyMgr accessors matching Thumb addressing order */
#define PARTY_SLOT_OFFSET(idx)        ((s32)sizeof(PartyMemberSlot) * (idx))
#define PARTY_SLOT_STATE_AT(mgr, off) (((u8 *)(mgr) + (off))[0x95])
#define PARTY_SLOT_ACTOR_AT(mgr, off) (*(PartyActor **)((u8 *)(mgr) + (off) + 0x8c))
#define PARTY_BONUS_BASE(mgr, idx)    ((u8 *)(mgr) + (s32)sizeof(PartyBonusEntry) * (idx))
#define PARTY_BONUS_KEY(base)         (*(s32 *)((base) + 0x2b0))
#define PARTY_BONUS_ACTIVE_AT(base)   ((base)[0x2b8])
#define PARTY_BONUS_VALUE(base)       (((s8 *)(base))[0x2b9])

/* ---- AreaMapData / RoomGrid / AreaCamera constants ---- */
#define AREA_ROOM_EXIT_COUNT       4
#define AREA_ROOM_FLAG_VISITED     1u
#define AREA_ROOM_NONE             (-1)
#define ROOM_GRID_COLS             7
#define ROOM_GRID_ROWS             10
#define ROOM_GRID_CELL_COUNT       (ROOM_GRID_COLS * ROOM_GRID_ROWS)
#define ROOM_GRID_SENTINEL_BIT     1u
#define GRID_SPAN_MIN_SIZE         2
#define GRID_SPAN_MAX_SIZE         20
#define GRID_SPAN_DEFAULT_SIZE     10
#define ROOM_LIST_CAPACITY         20
#define ROOM_PRIORITY_LIMIT        10
#define AREA_LIGHT_TYPE_DEFAULT    1
#define AREA_LIGHT_LAYER_DEFAULT   5
#define AREA_LIGHT_FLAGS_DEFAULT   16

/* ---- Item / SetBonus / GameConfig constants ---- */
#define ITEM_CAT_MESETA            4
#define ITEM_STACK_LIMIT_DEFAULT   (-1)
#define SET_BONUS_COUNT            32
#define ITEM_LOOKUP_COUNT          8
#define GAME_MODE_SINGLE           0
#define GAME_MODE_LOCAL_MULTI      1
#define GAME_MODE_WIFI             2
#define GAME_LINK_CONNECTED        1
#define GAME_LINK_DISCONNECTED     (-1)
#define GAME_CONFIG_UNSET          (-1)

/* ---- PartyMgr constants ---- */
#define PARTY_SLOT_COUNT           4
#define PARTY_MEMBER_NONE          (-1)
#define PARTY_SLOT_STATE_INACTIVE  1
#define PARTY_SLOT_KIND_LOCAL_REF  3
#define PARTY_BONUS_COUNT          8
#define PARTY_BONUS_ACTIVE         1
#define PARTY_BONUS_MAX_VALUE      150
#define PARTY_BONUS_FX_SHIFT       12
#define PARTY_BONUS_FX_ONE         4096

/* ---- SaveMgr / SaveProfile / SaveBufMgr constants ---- */
#define SAVE_MGR_SIZE              0x1938u
#define SAVE_CARD_SLOT_PARAM       0x1e
#define SAVE_CARD_TYPE_PARAM       0x1001
#define SAVE_CARD_WORK_SIZE        0x10000
#define SAVE_CARD_ERR_UNSET        (-1)
#define SAVE_CARD_ERR_STATE_ID     15
#define SAVE_CARD_ERR_CODE_4       4
#define SAVE_CARD_ERR_CODE_6       6
#define SAVE_CARD_ERR_CODE_104     104
#define SAVE_CARD_ERR_CODE_105     105
#define SAVE_PLAYTIME_MAX_MINUTES  59999u
#define SAVE_SECONDS_PER_MINUTE    60u
#define SAVE_BUF_SLOT_COUNT        4
#define SAVE_BUF_SLOT_BYTES        2048u
#define SAVE_SLOT_VIEW_SIZE        0x18cu
#define SAVE_SLOT_TABLE_COUNT      4
#define SAVE_SLOT_TABLE_DEFAULT    0x7fffu

/* ---- AreaMapData / RoomGrid / AreaCamera structs ---- */
typedef struct AreaRoomEntry {
    u8 _pad00[0x18];              /* +0x00..+0x17 */
    s8 neighbor_slots[AREA_ROOM_EXIT_COUNT]; /* +0x18..+0x1b */
    u8 _pad1c[0x17];              /* +0x1c..+0x32 */
    u8 flags;                     /* +0x33: bit 0 = visited */
} AreaRoomEntry;                  /* 0x34 (52) bytes */

typedef struct AreaMapData {
    u8 _pad00[0x4ec];             /* +0x000..+0x4eb */
    AreaRoomEntry *rooms;         /* +0x4ec */
    s32 room_count;               /* +0x4f0 */
} AreaMapData;

typedef struct RoomGridCell {
    u8 flags;                     /* +0x00: bit 0 = sentinel flag */
    u8 _unk01[0x0f];              /* +0x01..+0x0f */
    s8 exits[AREA_ROOM_EXIT_COUNT]; /* +0x10..+0x13 */
    u8 _unk14[0x08];              /* +0x14..+0x1b */
} RoomGridCell;                   /* 0x1c (28) bytes */

typedef struct RoomGrid {
    RoomGridCell cells[ROOM_GRID_CELL_COUNT]; /* +0x000..+0x7a7 (7x10) */
    RoomGridCell sentinel;                    /* +0x7a8 (1960) */
} RoomGrid;

typedef struct GridSpan {
    s32 start;                    /* +0x00 */
    s32 length;                   /* +0x04 */
    s32 cursor;                   /* +0x08 */
} GridSpan;

typedef struct GridDirDelta {
    s32 dx;                       /* +0x00 */
    s32 dy;                       /* +0x04 */
} GridDirDelta;

typedef struct GridDirDeltaTable {
    GridDirDelta dirs[AREA_ROOM_EXIT_COUNT]; /* +0x00..+0x1f */
} GridDirDeltaTable;

typedef struct RoomCandidate {
    u8 _unk00[0x0d];              /* +0x00..+0x0c */
    s8 priority;                  /* +0x0d */
    u8 _unk0e[2];                 /* +0x0e..+0x0f */
} RoomCandidate;

typedef struct RoomCandidateList {
    RoomCandidate *entries[ROOM_LIST_CAPACITY]; /* +0x00..+0x4f */
    u32 count;                                  /* +0x50 */
} RoomCandidateList;

typedef struct AreaLightObj {
    u8 _base[0x60];               /* +0x00..+0x5f */
    fx32 intensity;               /* +0x60 */
    VecFx32 vec_a;                /* +0x64 */
    VecFx32 vec_b;                /* +0x70 */
    VecFx32 vec_c;                /* +0x7c */
} AreaLightObj;

typedef struct AreaTransformBlock {
    fx32 scalar;                  /* +0x00 */
    VecFx32 vec_a;                /* +0x04 */
    VecFx32 vec_b;                /* +0x10 */
    VecFx32 vec_c;                /* +0x1c */
    VecFx32 vec_d;                /* +0x28 */
} AreaTransformBlock;

typedef struct AreaCamera {
    u8 _pad00[0x18];              /* +0x00..+0x17 */
    VecFx32 cur_target;           /* +0x18..+0x23 */
    VecFx32 cur_eye;              /* +0x24..+0x2f */
    u8 _pad30[0x3c];              /* +0x30..+0x6b */
    VecFx32 desired_eye;          /* +0x6c..+0x77 */
    u8 _pad78[0x10];              /* +0x78..+0x87 */
    VecFx32 desired_target;       /* +0x88..+0x93 */
    u16 yaw;                      /* +0x94 */
} AreaCamera;

/* ---- Item / SetBonus / RTC / GameConfig structs ---- */
typedef struct SaveItemKey {
    u8 bytes[4];                  /* +0x00..+0x03 */
} SaveItemKey;

typedef struct WeaponSetRecord {
    u8 _pad00[8];                 /* +0x00..+0x07 */
    u16 flags_lo : 10;            /* +0x08 bits 0..9 */
    u16 set_id : 6;               /* +0x08 bits 10..15 */
} WeaponSetRecord;

typedef struct ArmorSetRecord {
    u8 _pad00[10];                /* +0x00..+0x09 */
    s8 set_id;                    /* +0x0a */
} ArmorSetRecord;

typedef struct SetBonusEntry {
    u8 data[10];                  /* +0x00..+0x09 */
} SetBonusEntry;

typedef struct RtcDate {
    u32 year;                     /* +0x00 */
    u32 month;                    /* +0x04 */
    u32 day;                      /* +0x08 */
    u32 weekday;                  /* +0x0c */
} RtcDate;

typedef struct RtcTime {
    u32 hour;                     /* +0x00 */
    u32 minute;                   /* +0x04 */
    u32 second;                   /* +0x08 */
} RtcTime;

typedef struct GameConfigGlobals {
    s32 _unk00;                   /* +0x00 */
    s32 rtc_stamp;                /* +0x04: packed RTC date/time / 10 */
} GameConfigGlobals;

typedef struct GameConfig {
    const void *vtable;           /* +0x00 */
    s32 mode;                     /* +0x04: GAME_MODE_* */
    s32 sub_mode;                 /* +0x08 */
    s32 link_state;               /* +0x0c: GAME_LINK_* */
} GameConfig;

/* ---- PartyMgr structs ---- */
typedef struct PartyActorVtable {
    void (*_slots[35])(void *);   /* +0x00..+0x8b */
    void (*on_notify)(void *);    /* +0x8c (slot 35) */
} PartyActorVtable;

typedef struct PartyActor {
    PartyActorVtable *vtable;     /* +0x00 */
    u8 _pad04[0x98];              /* +0x04..+0x9b */
    VecFx32 pos;                  /* +0x9c (156) */
} PartyActor;

typedef struct PartyMemberSlot {
    u8 _data00[0x84];             /* +0x00..+0x83 */
    s32 member_id;                /* +0x84 (+136 in PartyMgr for slot 0) */
    PartyActor *actor;            /* +0x88 (+140 in PartyMgr for slot 0) */
    u32 area_coord;               /* +0x8c (+144 in PartyMgr for slot 0) */
    u8 slot_kind;                 /* +0x90 (+148 in PartyMgr for slot 0) */
    u8 state;                     /* +0x91 (+149 in PartyMgr for slot 0) */
    u8 _pad92[2];                 /* +0x92..+0x93 */
} PartyMemberSlot;                /* 0x94 (148) bytes */

typedef struct PartyBonusEntry {
    s32 key;                      /* +0x00 */
    u32 _unk04;                   /* +0x04 */
    u8 active;                    /* +0x08 */
    s8 value;                     /* +0x09 */
    u8 _pad0a[2];                 /* +0x0a..+0x0b */
} PartyBonusEntry;                /* 0x0c (12) bytes */

typedef struct PartyMgr {
    u32 _unk00;                                      /* +0x000 */
    PartyMemberSlot slots[PARTY_SLOT_COUNT];         /* +0x004..+0x253 */
    s32 local_member_id;                             /* +0x254 (596) */
    u32 flags;                                       /* +0x258 (600) */
    s16 bonus_denom;                                 /* +0x25c (604) */
    s16 area_state;                                  /* +0x25e (606) */
    u8 _pad260[0x50];                                /* +0x260..+0x2af */
    PartyBonusEntry bonus_entries[PARTY_BONUS_COUNT]; /* +0x2b0 (688) */
} PartyMgr;

/* ---- SaveMgr / SaveProfile / SaveBufMgr structs ---- */
typedef struct SaveTimestamp {
    u32 year : 7;
    u32 month : 4;
    u32 day : 5;
    u32 hour : 8;
    u32 minute : 8;
} SaveTimestamp;

typedef struct SaveProfile {
    u8 _pad00[0xa4];              /* +0x00..+0xa3 */
    u32 play_minutes;             /* +0xa4 (clamped to 59999) */
} SaveProfile;

typedef struct SaveMgr {
    u8 _pad00[0xdb0];             /* +0x000..+0xdaf */
    u32 extra_block[1];           /* +0xdb0 */
} SaveMgr;

typedef struct SaveBufMgrObj {
    const void *vtable;           /* +0x00 */
} SaveBufMgrObj;

typedef struct SaveBufState {
    s32 active_flag;              /* +0x00 */
    s32 _unk04;                   /* +0x04 */
    SaveBufMgrObj *obj;           /* +0x08 */
} SaveBufState;

typedef struct SaveSlotView {
    u32 _opaque[SAVE_SLOT_VIEW_SIZE / 4];
} SaveSlotView;

/* ---- Global symbol bridges (exact twin symbol names preserved) ---- */
#define g_GridDirDeltas        DAT_020f2ef8
#define g_EmptySetBonus        DAT_020f2fc4
#define g_ItemLookupTable      D_020f2fd0
#define g_SetBonusTable        DAT_020f3110
#define g_SaveSlotLookupTable  data_020f3dfc
#define g_SaveCardConfigSize   DAT_020f44d0
#define g_SaveCardConfigData   DAT_020f44d4
#define g_GameConfigVtable     DAT_020fa96c
#define g_SaveCardErrorState   DAT_020fa984
#define g_SaveBufMgrVtable     DAT_020fa994
#define g_AreaDefaultVec       DAT_020fc958
#define g_AreaDefaultScalar    DAT_020fc988
#define g_GameConfigGlobals    D_0211a500
#define g_PartyMgr             DAT_0211a52c
#define g_PartyMgrAlt          UNK_0211a52c
#define g_SaveMgr              DAT_0211a530
#define g_SaveBufState         DAT_0211a534
#define g_SaveBufStateWords    G_0211A534
#define g_SaveBufMeta          DAT_0211a540
#define g_SaveBufHandles       DAT_0211a550
#define g_SaveBufSlots         data_0211a550
#define g_SaveBufSlotTable     D_0211a550

/* ---- External helper bridges ---- */
#define PlayTimer_GetSeconds        FUN_0200d0d0
#define PlayTimer_SetSeconds        FUN_0200d0e4
#define SaveBuf_AllocPool           FUN_02020aa4
#define SaveBuf_FreePool            FUN_02020b34
#define AreaCamera_ApplyBasis       FUN_0203454c
#define SaveUtil_RandMod            FUN_02035b60
#define Vec3_Sub                    FUN_02036348
#define Vec3_Length                 FUN_02037390
#define SaveItem_HasCategory        FUN_0203a820
#define AreaCamera_ReleaseBase      FUN_02040a34
#define FX_Atan2Idx                 FUN_0205c9e4
#define RTC_GetDateTime             FUN_02068c9c
#define NetSession_GetLocalSlot     FUN_02073198
#define NetSession_GetHostSlot      FUN_020731d8
#define MapRng_GetState             FUN_020780f4
#define MapRng_NextBounded          FUN_0207816c
#define AreaCoord_Matches           FUN_0207f45c
#define AreaMapData_GetRoomEntry    FUN_02082fac
#define RoomGridCell_Init           FUN_020832c4
#define ItemParam_GetWeaponSetRec   FUN_02084568
#define ItemParam_GetArmorSetRec    FUN_020845a8
#define SaveItem_IsStackable        FUN_02084900
#define SaveItem_GetStackLimit      FUN_02084944
#define SaveItem_GetStackCount      FUN_020849d4
#define GameConfig_FindPlayerSlot   FUN_02084c80
#define PartyMgr_IsSameGroup        FUN_02084d1c
#define PartyMgr_GetLocalSlotIndex  FUN_0208546c
#define PartyMgr_GetMemberPos       FUN_020866b4
#define PartyMgr_GetMemberActor     FUN_02086a1c
#define SaveMgr_Ctor                FUN_020873a8
#define SaveSlotView_Ctor           FUN_0208782c
#define SaveSlotView_Init           FUN_02087964
#define AreaLight_InitBase          FUN_02091d98
#define BackupCard_Register         FUN_020c47ec
#define BackupCard_GetLastError     FUN_020c4ec8

extern u32 FUN_0200d0d0(void);
extern void FUN_0200d0e4(u32 seconds);
extern void *FUN_02020aa4(u32 size, s32 align, s32 flags);
extern void FUN_02020b34(void *handle);
extern void FUN_0203454c(AreaCamera *cam);
extern s32 FUN_02035b60(s32 span);
extern void FUN_02036348(VecFx32 *dst, const VecFx32 *lhs, const VecFx32 *rhs);
extern void FUN_02037390(fx32 *out_len, const VecFx32 *vec);
extern s32 FUN_0203a820(const SaveItemKey *item, s32 category);
extern void FUN_02040a34(AreaCamera *cam);
extern s16 FUN_0205c9e4(fx32 dx, fx32 dz);
extern s32 FUN_02068c9c(RtcDate *date, RtcTime *time);
extern s32 FUN_02073198(void);
extern s32 FUN_020731d8(void);
extern void *FUN_020780f4(void);
extern u32 FUN_0207816c(void *rng_state, u32 scale);
extern s32 FUN_0207f45c(const u32 *slot_coord, const void *target_coord);
extern AreaRoomEntry *FUN_02082fac(AreaMapData *map_data, s32 room_index);
extern void FUN_020832c4(RoomGridCell *cell);
extern WeaponSetRecord *FUN_02084568(const void *weapon_item);
extern ArmorSetRecord *FUN_020845a8(const void *armor_item);
extern s32 FUN_02084900(const SaveItemKey *item);
extern s32 FUN_02084944(const SaveItemKey *item);
extern s32 FUN_020849d4(const SaveItemKey *item);
extern s32 FUN_02084c80(void *ctx);
extern s32 FUN_02084d1c(s32 member_id, s32 local_id);
extern s32 FUN_0208546c(void);
extern s32 FUN_020866b4(s32 member_idx, VecFx32 *out_pos);
extern PartyActor *FUN_02086a1c(s32 member_idx);
extern SaveMgr *FUN_020873a8(SaveMgr *mgr);
extern SaveSlotView *FUN_0208782c(SaveSlotView *view);
extern s32 FUN_02087964(SaveSlotView *view, s32 param_a, s32 param_b, s32 param_c);
extern void FUN_02091d98(AreaLightObj *light, s32 type_id, s32 layer_id, s32 flags, s32 arg4, s32 arg5);
extern void FUN_020c47ec(s32 slot_param, s32 type_param, const void *cfg_data, s32 cfg_size, s32 work_size, void (*error_cb)(s32));
extern s32 FUN_020c4ec8(void);

/* ---- Batch 4C readable function bridges (70 functions) ---- */
/* AreaMapData / RoomGrid / AreaCamera (18) */
#define AreaMapData_IsNeighborVisited   FUN_02083128
#define AreaMapData_MarkRoomVisited     FUN_02083168
#define AreaGen_RandBounded             FUN_020832b4
#define RoomGridCell_SetExit            FUN_020832f8
#define RoomGridCell_GetExit            FUN_02083308
#define RoomGrid_Init                   FUN_02083320
#define GridSpan_Init                   FUN_02083378
#define RoomGrid_GetDirDelta            FUN_02083484
#define RoomList_Init                   FUN_020834f0
#define RoomList_GetEntry               FUN_02083534
#define RoomList_FindBestPriority       FUN_02083564
#define AreaLight_Ctor                  FUN_02083810
#define AreaTransform_Init              FUN_02083da8
#define AreaCamera_NoOp                 FUN_02084280
#define AreaCamera_SyncVectors          FUN_02084284
#define AreaCamera_Dtor                 FUN_02084348
#define AreaCamera_Delete               FUN_02084354
#define AreaCamera_GetYaw               FUN_02084368

/* ItemSystem / GameConfig (22) */
#define SaveItem_CanAddQuantity         FUN_02084a60
#define SaveItem_GetWeaponArmorSetBonus FUN_02084ad0
#define SaveItem_FindTableIndex         FUN_02084b14
#define GameConfig_UpdateRtcStamp       FUN_02084b34
#define GameConfig_Ctor                 FUN_02084b80
#define GameConfig_SetMode              FUN_02084bd0
#define GameConfig_GetMode              FUN_02084bd4
#define GameConfig_SetSubMode           FUN_02084bd8
#define GameConfig_GetSubMode           FUN_02084bdc
#define GameConfig_SetLinkState         FUN_02084be0
#define GameConfig_GetLinkState         FUN_02084be4
#define GameConfig_IsSinglePlay         FUN_02084be8
#define GameConfig_IsMultiPlay          FUN_02084bf8
#define GameConfig_IsLocalMulti         FUN_02084c0c
#define GameConfig_IsWifiMulti          FUN_02084c1c
#define GameConfig_IsWifiConnected      FUN_02084c2c
#define GameConfig_IsWifiDisconnected   FUN_02084c4c
#define GameConfig_GetLocalPlayerSlot   FUN_02084c70
#define GameConfig_GetHostPlayerSlot    FUN_02084c78
#define GameConfig_GetActivePartySlot   FUN_02084cc0
#define GameConfig_IsLocalHost          FUN_02084ce8
#define GameConfig_IsLocalPlayerContext FUN_02084d00

/* PartyMgr (12) */
#define PartyMgr_NotifyAllActors        FUN_020852c8
#define PartyMgr_ValidateSlotIndex      FUN_020854f8
#define PartyMgr_GetSlotActor           FUN_0208558c
#define PartyMgr_IsSlotInLocalGroup     FUN_020855fc
#define PartyMgr_GetLocalActor          FUN_02085640
#define PartyMgr_MatchSlotAreaCoord     FUN_020857fc
#define PartyMgr_CalcBonusScale         FUN_020863d0
#define PartyMgr_GetBonusRemaining      FUN_0208641c
#define PartyMgr_IsBonusActive          FUN_02086464
#define PartyMgr_GetMemberDistance      FUN_020867c8
#define PartyMgr_FindNearestMember      FUN_020868f0
#define PartyMgr_FindFarthestMember     FUN_02086948

/* SaveMgr / SaveProfile / SaveBufMgr / SaveSlotView (18) */
#define SaveUtil_RandInRange            FUN_02086d60
#define SaveMgr_Init                    FUN_02086db4
#define SaveMgr_GetInstance             FUN_02086e3c
#define SaveProfile_StampRtcTime        FUN_02086f80
#define SaveProfile_UpdatePlayTime      FUN_02086ff0
#define SaveMgr_GetExtraBlock           FUN_0208724c
#define SaveMgr_OnCardError             FUN_02087604
#define SaveBufMgr_Init                 FUN_02087658
#define SaveBufMgr_Shutdown             FUN_020876c0
#define SaveBufMgr_AllocSlots           FUN_020876c8
#define SaveBufMgr_FreeSlots            FUN_020876f4
#define SaveBufMgr_GetSlot              FUN_02087718
#define SaveBufMgr_GetObject            FUN_0208772c
#define SaveBufMgr_NoOp                 FUN_02087738
#define SaveBufMgr_DeleteObject         FUN_0208773c
#define SaveSlotView_Create             FUN_020877fc
#define SaveSlotView_Identity           FUN_02087f44
#define SaveSlotView_GetTableValue      FUN_02087f48

/* Prototypes for Batch 4C functions called within this cluster */
extern void FUN_02087604(s32 ok_flag);
extern void FUN_020876f4(void);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SAVE_H */
