/* Clean-room structs and symbol bridges for the Phantasy Star Zero Scene / Land /
 * Skybox / Spawn-Set Loader (scene/%c%c/%c/%s.{narc,nsbtx}, scene/fp/%s.{narc,nsbtx},
 * set/%c%c/%c/%c%c%c/%s_%s.rel, and /lnd/{pr,cl,md,ta}).
 */
#ifndef PSZ_SCENE_H
#define PSZ_SCENE_H

#include <psz_core.h>

#ifdef __cplusplus
struct SceneVirtualArchive {
    virtual ~SceneVirtualArchive();
};
typedef SceneVirtualArchive SceneArchiveSlot;
#else
typedef NARCArchive SceneArchiveSlot;
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define SCENE_HANDLE_NONE        0xffff
#define SCENE_ROOM_FLAG_NONE     0x7fff
#define SCENE_SKY_ANIM_SLOTS     5
#define SCENE_PATH_BUF_SIZE      64
#define SCENE_PREFIX_BUF_SIZE    16
#define SCENE_NAME_BUF_SIZE      12
#define SCENE_SUFFIX_BUF_SIZE    4
#define SCENE_FILE_ALIGN         16
#define SCENE_FLOOR_MIN          1
#define SCENE_FLOOR_MAX          9

typedef struct AreaKey {
    s32 fields[5];            /* 20-byte stage/block/room descriptor */
} AreaKey;

typedef struct AreaCoord {
    s8 is_field;              /* +0x00: 1 = field/dungeon, 0 = city */
    s8 sub_zone;              /* +0x01 */
    s8 block_idx;             /* +0x02 */
    s8 _pad03;                /* +0x03 */
} AreaCoord;                  /* 4 bytes */

typedef struct AreaTransition {
    u32 words[2];             /* 8-byte area transition state */
} AreaTransition;

typedef struct AreaWarpState {
    u32 _unk00;               /* +0x00 */
    u16 flags;                /* +0x04 */
    u16 _pad06;               /* +0x06 */
    u32 state;                /* +0x08 */
    u32 entries[4];           /* +0x0c..+0x1b */
} AreaWarpState;              /* 28 (0x1c) bytes */

typedef struct AreaRoomRecord {
    u8 _pad00[0x18];          /* +0x00..+0x17 */
    s8 neighbor_ids[4];       /* +0x18..+0x1b */
    u8 door_masks[4];         /* +0x1c..+0x1f */
    u8 _pad20[0x08];          /* +0x20..+0x27 */
    volatile s32 parent_dir;  /* +0x28 */
    u8 enemy_quota;           /* +0x2c */
    u8 _pad2d[3];             /* +0x2d..+0x2f */
    s8 room_kind;             /* +0x30: 5 = special/boss */
    s8 _pad31;                /* +0x31 */
    s8 parent_room_idx;       /* +0x32 */
    u8 room_flags;            /* +0x33: bit 1 = rare room */
} AreaRoomRecord;             /* 52 (0x34) bytes */

typedef struct AreaMapData {
    AreaRoomRecord rooms[20]; /* +0x000..+0x40f (20 * 52 = 1040 = 0x410) */
    s32 room_count;           /* +0x410 */
    u8 _pad414[0xd8];         /* +0x414..+0x4eb */
    AreaRoomRecord *room_table; /* +0x4ec */
    s32 room_table_count;     /* +0x4f0 */
} AreaMapData;                /* 1272 (0x4f8) bytes */

typedef struct AreaManagerState {
    AreaMapData *map_data;    /* +0x00 */
    u16 area_flags;           /* +0x04: bit 0 = active, bit 1 = cleared, bit 10 = exit_locked */
    u16 _pad06;               /* +0x06 */
    s32 state_timer;          /* +0x08 */
    AreaCoord coord_a;        /* +0x0c */
    AreaCoord coord_b;        /* +0x10 */
    s8 is_field;              /* +0x14 */
    s8 sub_zone;              /* +0x15 */
    s8 curr_block_idx;        /* +0x16 */
    s8 _pad17;                /* +0x17 */
    AreaCoord prev_coord;     /* +0x18 */
    s32 active_portal_idx;    /* +0x1c */
    s32 active_spawn_idx;     /* +0x20 */
    AreaKey curr_key;         /* +0x24..+0x37 */
    AreaTransition curr_trans;/* +0x38..+0x3f */
    AreaKey next_key;         /* +0x40..+0x53 */
    AreaTransition next_trans;/* +0x54..+0x5b */
    u32 _pad5c[3];            /* +0x5c..+0x67 */
    u32 transition_state;     /* +0x68 */
    AreaWarpState warp;       /* +0x6c..+0x87 */
} AreaManagerState;           /* 136 (0x88) bytes */

typedef struct QuestModeState {
    s32 _unk00;               /* +0x00 */
    s32 _unk04;               /* +0x04 */
    s32 session_id;           /* +0x08: >= 0 while a quest session is active */
    s8 mode;                  /* +0x0c: 0 = demo, 1 = story, else field quest */
} QuestModeState;

typedef struct QuestProgressRecord {
    u8 _pad00[0x0b];
    s8 floor_number;          /* +0x0b: field floor 1..9 */
    u8 _pad0c[0x28];
    u16 enemy_level_scale;    /* +0x34 (52): default 100 */
} QuestProgressRecord;

typedef struct QuestSlot {
    u32 _unk00[3];            /* +0x00..+0x0b */
    QuestProgressRecord *progress; /* +0x0c */
    u16 state_flags;          /* +0x10 */
    u16 _pad12;               /* +0x12 */
} QuestSlot;

typedef struct QuestManager {
    QuestSlot *slots[2];      /* +0x00..+0x07 */
    s32 active_slot_idx;      /* +0x08 */
    void *quest_tables[2];    /* +0x0c..+0x13: [0]=multi, [1]=solo */
    void *quest_table_bufs[2];/* +0x14..+0x1b */
    u32 _unk1c[2];            /* +0x1c..+0x23 */
    void *field_enemy_mgr;    /* +0x24 */
    void *city_npc_mgr;       /* +0x28 */
    u8 kill_tracker[8];       /* +0x2c..+0x33 */
    s32 current_block_id;     /* +0x34 */
    s32 msg_slots[2];         /* +0x38..+0x3f: [0]=multi, [1]=solo */
    u32 _unk40[2];            /* +0x40..+0x47 */
    s32 common_msg_slot;      /* +0x48 */
    void *rel_table;          /* +0x4c */
    void *rel_raw_buf;        /* +0x50 */
} QuestManager;               /* 84 (0x54) bytes */

typedef struct QuestEventRecord {
    AreaCoord coord;          /* +0x00..+0x03 */
    u32 _unk04[4];            /* +0x04..+0x13 */
    u16 flags;                /* +0x14 */
    u16 _pad16;               /* +0x16 */
    u32 event_id;             /* +0x18 */
} QuestEventRecord;           /* 28 (0x1c) bytes */

typedef struct QuestScriptHeader {
    u8 _pad00[0x0c];          /* +0x00..+0x0b */
    u16 script_id;            /* +0x0c */
} QuestScriptHeader;

typedef struct QuestNodeRecord {
    u8 _pad00[4];             /* +0x00..+0x03 */
    u8 target_id;             /* +0x04 */
} QuestNodeRecord;

typedef struct QuestRecordArg {
    s8 field_flag;            /* +0x00 */
    s8 _pad01[3];             /* +0x01..+0x03 */
    s8 route_flag;            /* +0x04 */
} QuestRecordArg;

typedef struct QuestDemoMsgMap {
    s8 entries[8];
} QuestDemoMsgMap;

typedef struct StageFogState {
    u8 _pad00[0x50];          /* +0x00..+0x4f */
    s32 reset_flag;           /* +0x50 */
} StageFogState;

typedef struct SceneLandParam {
    u32 _unk00;               /* +0x00 */
    void *sub_param;          /* +0x04 */
    u32 field_effect_id;      /* +0x08 */
    const char *fp_name;      /* +0x0c: skybox/backdrop asset stem */
    u16 room_flags;           /* +0x10 */
} SceneLandParam;

typedef struct SceneSkyHandles {
    u16 mdl_id;                             /* +0x00: l.md / s.md */
    u16 tex_id;                             /* +0x02: shared fp .nsbtx */
    u16 anim_ids[SCENE_SKY_ANIM_SLOTS];     /* +0x04..+0x0d: [0]=ca, [2]=ma */
} SceneSkyHandles;                          /* 14 (0x0e) bytes */

typedef struct SceneLandManager {
    SceneArchiveSlot *land_narc;  /* +0x00: "scn" room NARC */
    SceneLandParam *land_param;   /* +0x04: resolved /lnd/pr */
    void *set_raw_buf;            /* +0x08: raw set/.../*.rel buffer */
    void *set_table;              /* +0x0c: resolved spawn-set table */
    u16 land_mdl_id;              /* +0x10: /lnd/md model handle */
    u16 land_ta_id;               /* +0x12: /lnd/ta tex-anim handle */
    u16 land_tex_id;              /* +0x14: room .nsbtx handle */
    u16 _pad16;                   /* +0x16 */
    void *land_tex_buf;           /* +0x18: raw room .nsbtx buffer */
    void *land_collision;         /* +0x1c: resolved /lnd/cl */
    SceneArchiveSlot *fp_narc;    /* +0x20: "fpm" skybox/backdrop NARC */
    void *fp_tex_buf;             /* +0x24: raw scene/fp/%s.nsbtx buffer */
    SceneSkyHandles fp_large;     /* +0x28..+0x35: large backdrop (l.*) */
    SceneSkyHandles fp_small;     /* +0x36..+0x43: small backdrop (s.*) */
} SceneLandManager;               /* 68 (0x44) bytes */

/* SceneLandManager function bridges */
#define SceneLandManager_Create          FUN_020414c0
#define SceneLandManager_Destroy         FUN_020414e4
#define SceneSkyHandles_Reset            FUN_02041510
#define SceneLandManager_Ctor            FUN_0204152c
#define SceneLandManager_StubA           FUN_0204156c
#define SceneLandManager_StubB           FUN_02041570
#define SceneLandManager_LoadRoom        FUN_02041574
#define SceneLandManager_UnloadRoom      FUN_020415f8
#define SceneLandManager_LoadLandFiles   FUN_020416dc
#define SceneLandManager_RegisterLand    FUN_02041740
#define SceneLandManager_LoadBackdrop    FUN_02041794
#define SceneLandManager_UnregisterSky   FUN_020418c8
#define SceneLandManager_LoadSpawnSet    FUN_02041918
#define AreaKey_Copy                     FUN_02041a08
#define SceneLandManager_SelectSetSuffix FUN_02041a20
#define SceneLandManager_FormatFloorTag  FUN_02041a50
#define SceneLandManager_LoadSetRel      FUN_02041adc
#define SceneLand_LoadTexture            FUN_02041afc
#define SceneLandManager_GetSubParam     FUN_02041b2c
#define SceneLandManager_GetSkyHandles   FUN_02041b4c
#define SceneLand_FormatSceneDir         FUN_02041b58
#define SceneLand_FormatSetDir           FUN_02041b80
#define SceneLandManager_GetRoomFlags    FUN_02041bb8
#define SceneLand_NormalizeAreaKey       FUN_02041bcc

extern void FUN_020414c0(void);
extern void FUN_020414e4(void);
extern SceneSkyHandles *FUN_02041510(SceneSkyHandles *handles);
extern SceneLandManager *FUN_0204152c(SceneLandManager *mgr);
extern void FUN_0204156c(void);
extern void FUN_02041570(void);
extern void FUN_02041574(SceneLandManager *mgr, const AreaKey *area_key);
extern void FUN_020415f8(SceneLandManager *mgr);
extern void FUN_020416dc(SceneLandManager *mgr, const AreaKey *area_key);
extern void FUN_02041740(SceneLandManager *mgr);
extern void FUN_02041794(SceneLandManager *mgr, const SceneLandParam *param);
extern void FUN_020418c8(SceneLandManager *mgr, SceneSkyHandles *sky);
extern void FUN_02041918(SceneLandManager *mgr, const AreaKey *area_key);
extern void FUN_02041a08(AreaKey *dst, const AreaKey *src);
extern void FUN_02041a20(SceneLandManager *mgr, char *out_suffix);
extern void FUN_02041a50(char *out_suffix);
extern void FUN_02041adc(SceneLandManager *mgr, const char *rel_path);
extern void FUN_02041afc(const char *tex_path, void **out_buf, u16 *out_handle);
extern void *FUN_02041b2c(SceneLandManager *mgr);
extern SceneSkyHandles *FUN_02041b4c(SceneLandManager *mgr, int selector);
extern int FUN_02041b58(char *out_dir, const s8 *room_name);
extern int FUN_02041b80(char *out_dir, const s8 *room_name);
extern u32 FUN_02041bb8(SceneLandManager *mgr);
extern void FUN_02041bcc(AreaKey *out_key, const AreaKey *in_key);

/* QuestManager & AreaManager constants */
#define QUEST_MANAGER_BYTES       84
#define AREA_MANAGER_BYTES        136
#define AREA_MAP_DATA_BYTES       1272
#define QUEST_SLOT_COUNT          2
#define QUEST_MSG_SLOT_MULTI      2
#define QUEST_MSG_SLOT_SOLO       3
#define QUEST_MSG_SLOT_COMMON     15
#define QUEST_MSG_ROW_MAX         2
#define QUEST_MSG_COL_MAX         3
#define QUEST_ONLINE_ID_MIN       1000000
#define QUEST_DEFAULT_LEVEL_SCALE 100u
#define AREA_FLAG_ACTIVE          0x0001u
#define AREA_FLAG_CLEARED         0x0002u
#define AREA_FLAG_EXIT_LOCKED     0x0400u
#define AREA_ROOM_KIND_SPECIAL    5
#define AREA_ROOM_FLAG_RARE       0x02u
#define AREA_NEIGHBOR_COUNT       4
#define AREA_WARP_ENTRY_COUNT     4
#define AREA_ID_INVALID           (~0u)
#define AREA_TYPE_CITY            0
#define AREA_TYPE_TOWER           8
#define AREA_MODE_FIELD           1
#define AREA_MODE_QUEST           3
#define STORY_FLAG_BIT_4          0x0004u
#define STORY_FLAG_BIT_8          0x0008u
#define STORY_FLAG_BIT_16         0x0010u
#define STORY_FLAG_BIT_32         0x0020u

/* QuestManager & AreaManager function bridges */
#define QuestManager_InitNoOp          FUN_02031a28
#define QuestManager_Create            FUN_02031a2c
#define QuestManager_Destroy           FUN_02031a4c
#define QuestManager_GetInstance       FUN_02031a74
#define QuestManager_ResetSession      FUN_02031bc4
#define QuestManager_UpdateSlots       FUN_02031bf8
#define QuestManager_InitStoryQuest    FUN_02031c14
#define QuestManager_AreSlotsIdle      FUN_02031c44
#define QuestManager_GetProgress       FUN_02031c74
#define QuestManager_GetSlot1Progress  FUN_02031c88
#define QuestManager_GetActiveTable    FUN_02031c98
#define QuestManager_FindQuestEntry    FUN_02031cb8
#define QuestManager_SyncActiveSlot    FUN_02031e28
#define QuestManager_ClearSlot1        FUN_02031e4c
#define QuestManager_StartSlotQuest    FUN_02031e60
#define QuestManager_UnloadTables      FUN_02031ee4
#define QuestManager_OnEnterField      FUN_02031f10
#define QuestManager_QuerySpawnSlot    FUN_02031f48
#define QuestManager_ApplyEnemyScale   FUN_02031f88
#define QuestManager_DispatchRecordA   FUN_02031fc0
#define QuestManager_DispatchRecordB   FUN_02031fec
#define QuestManager_LoadMsgBanks      FUN_02032018
#define QuestManager_UnloadMsgBanks    FUN_0203208c
#define QuestManager_GetMsgBankIndex   FUN_020321b8
#define QuestManager_GetQuestText      FUN_02032208
#define QuestManager_GetAreaText       FUN_02032250
#define QuestManager_ReadMsgEntry      FUN_0203227c
#define QuestManager_GetLevelScale     FUN_020322c0
#define QuestManager_LoadRelTable      FUN_020322d4
#define QuestManager_UnloadRelTable    FUN_020322f8
#define QuestManager_GetAreaName       FUN_02032310
#define QuestManager_GetDemoMsg        FUN_02032350
#define QuestManager_GetKillTotal      FUN_020323fc
#define QuestManager_GetBlockKills     FUN_02032420
#define QuestManager_AddBlockKills     FUN_02032444
#define AreaManager_Create             FUN_02032468
#define AreaManager_Destroy            FUN_02032488
#define AreaWarpState_Reset            FUN_020324b0
#define AreaManager_Ctor               FUN_020324c8
#define AreaManager_Dtor               FUN_0203254c
#define AreaManager_ResetState         FUN_02032578
#define AreaManager_Update             FUN_020325cc
#define AreaManager_CheckBlockClear    FUN_0203260c
#define AreaCoord_Copy                 FUN_02032838
#define AreaManager_GetBlockMarker     FUN_02032854
#define QuestEventRecord_Init          FUN_020328d8
#define AreaManager_NoOp               FUN_020328f0
#define AreaManager_BuildMapLayout     FUN_020328f4
#define AreaManager_ClearMapLayout     FUN_02032960
#define AreaManager_EnterBlock         FUN_02032974
#define AreaManager_LockExitOnClear    FUN_020329e8
#define AreaManager_ClearActiveFlag    FUN_02032a58
#define AreaManager_LeaveBlock         FUN_02032a64
#define AreaManager_GetRoomCount       FUN_02032bd4
#define AreaManager_GetPortalKey       FUN_02032bfc
#define AreaManager_GetQuestPortalKey  FUN_02032c10
#define AreaManager_MatchesSpawnIdx    FUN_02032c3c
#define AreaManager_QueryPortalPos     FUN_02032c5c
#define AreaManager_QueryBlockBounds   FUN_02032c80
#define AreaManager_GetRoomRecord      FUN_02032ca0
#define AreaManager_ShouldPlayIntro    FUN_02032cd0
#define AreaManager_GetRoomAttr        FUN_02032d2c
#define AreaManager_GetCurrentKey      FUN_02032dfc
#define AreaManager_IsSpecialRoom1     FUN_02032e14
#define AreaManager_HasParentRoom      FUN_02032e30
#define AreaMapData_GetInlineRoom      FUN_02032e5c
#define AreaState_IsRareRoom           FUN_02032e78
#define AreaManager_IsRoomAndParentClear FUN_02032ea0
#define AreaManager_QueryBlockExit     FUN_02032ee4
#define AreaManager_GetRemainingKills  FUN_02032f00
#define AreaRoomRecord_HasDoorMask     FUN_02032fc4
#define AreaManager_FindPathDirection  FUN_02032fe0

/* Shared ResMgr, Area, Quest, and FieldEffect bridges */
#define StageSubMgr_Create        FUN_02030994
#define StageSubMgr_Destroy       FUN_020309bc
#define StageSubMgr_Reset         FUN_02030a64
#define StageSubMgr_OnFieldEnter  FUN_02030a80
#define ScriptMgr_StartEvent      FUN_02031144
#define QuestManager_Ctor         FUN_02031a80
#define QuestManager_Dtor         FUN_02031b34
#define AreaManager_SyncBlockState FUN_02032a9c
#define StageFog_Create           FUN_0203324c
#define StageFog_Destroy          FUN_02033270
#define StageFog_Update           FUN_020332d0
#define StageFog_CheckReady       FUN_02033400
#define ResMgr_BindModelTex       FUN_02033f30
#define ResMgr_UnbindModelTex     FUN_02033fcc
#define ResMgr_RegisterModel      FUN_02037adc
#define ResMgr_UnregisterModel    FUN_02037b88
#define ResMgr_RegisterTex        FUN_02037bd0
#define ResMgr_UnregisterTex      FUN_02037c5c
#define ResMgr_RegisterAnim       FUN_02037c88
#define ResMgr_UnregisterAnim     FUN_02037d20
#define PlayerActor_IsDeadScene   FUN_0203ae60
#define EnemyPool_IsBlockCleared  FUN_0205136c
#define AreaTrans_Ctor            FUN_0206d0b8
#define AreaTrans_Reset           FUN_0206d0cc
#define AreaKey_IsEmpty           FUN_0206d0f8
#define AreaTrans_IsValid         FUN_0206d124
#define AreaTrans_IsReturn        FUN_0206d158
#define AreaKey_Ctor              FUN_0206d178
#define AreaKey_Reset             FUN_0206d198
#define AreaKey_Init              FUN_0206d1ec
#define AreaKey_FormatRoomName    FUN_0206d2e4
#define AreaKey_GetCityVariant    FUN_0206d36c
#define AreaKey_GetDemoCutscene   FUN_0206d3dc
#define QuestEvent_GetScript      FUN_020781fc
#define QuestEvent_FindActive     FUN_020782b4
#define QuestStory_GetDefaultDesc FUN_0207832c
#define StoryFlags_TriggerEvent   FUN_02078ae0
#define QuestId_IsMultiplayer     FUN_02078ccc
#define QuestSlot_Update          FUN_0207981c
#define QuestSlot_Start           FUN_02079834
#define QuestSlot_Clear           FUN_02079970
#define EnemySpawnMgr_OnEnter     FUN_0207f1e4
#define EnemySpawnMgr_Reset       FUN_0207f1f8
#define EnemySpawnMgr_Query       FUN_0207f20c
#define EnemySpawnMgr_HandleA     FUN_0207f270
#define EnemySpawnMgr_HandleB     FUN_0207f2b0
#define EnemySpawnMgr_SetScale    FUN_0207f308
#define AreaCoord_Ctor            FUN_0207f3fc
#define AreaCoord_Reset           FUN_0207f418
#define AreaCoord_EqualsBlock     FUN_0207f430
#define AreaCoord_Equals          FUN_0207f45c
#define AreaMapData_Ctor          FUN_020828d0
#define AreaMapData_Dtor          FUN_02082a30
#define AreaMapData_Clear         FUN_02082a3c
#define AreaMapData_BuildDefault  FUN_02082a98
#define AreaMapData_BuildField    FUN_02082b30
#define AreaMapData_BuildQuest    FUN_02082bbc
#define AreaMapData_GetPortalKey  FUN_02082ed0
#define AreaMapData_GetQuestKey   FUN_02082efc
#define AreaMapData_GetMarker     FUN_02082f20
#define AreaMapData_GetAttr       FUN_02082f70
#define AreaMapData_GetPortalPos  FUN_02082fd0
#define AreaMapData_GetBounds     FUN_02083068
#define AreaMapData_GetExit       FUN_02083128
#define AreaMapData_EnterBlock    FUN_02083168
#define AreaMapData_BuildTower    FUN_020831a0
#define AreaDir_Invert            FUN_020834c0
#define GameConfig_IsMultiplayer  FUN_02084bf8
#define GameConfig_GetDifficulty  FUN_02084c70
#define MsgMgr_LoadBank           FUN_0208ef48
#define MsgMgr_GetEntry           FUN_0208efa8
#define MsgMgr_UnloadBank         FUN_0208efd4
#define MsgMgr_GetInstance        FUN_0208f068
#define QuestProgress_GetNode     FUN_02094264
#define QuestTable_FindEntry      FUN_02094320
#define KillTracker_Reset         FUN_0209cf8c
#define KillTracker_GetTotal      FUN_0209cffc
#define KillTracker_GetBlockCount FUN_0209d018
#define KillTracker_AddBlockCount FUN_0209d054
#define FieldEffectMgr_GetInstance FUN_0209f170
#define FieldEffectMgr_Request    FUN_0209f2d0
#define File_LoadAligned          FUN_020ba374
#define Rel_ResolveTable          FUN_020ba440

extern void FUN_02031a28(void);
extern void FUN_02031a2c(void);
extern void FUN_02031a4c(void);
extern QuestManager *FUN_02031a74(void);
extern void FUN_02031bc4(QuestManager *mgr);
extern void FUN_02031bf8(QuestManager *mgr);
extern void FUN_02031c14(QuestManager *mgr);
extern int FUN_02031c44(QuestManager *mgr);
extern QuestProgressRecord *FUN_02031c74(QuestManager *mgr);
extern QuestProgressRecord *FUN_02031c88(QuestManager *mgr);
extern void *FUN_02031c98(QuestManager *mgr);
extern int FUN_02031cb8(QuestManager *mgr, u32 quest_id, void *out_entry);
extern void FUN_02031e28(QuestManager *mgr);
extern void FUN_02031e4c(QuestManager *mgr);
extern void FUN_02031e60(QuestManager *mgr, void *quest_desc, int slot_idx, int active_flag, void *extra);
extern void FUN_02031ee4(QuestManager *mgr);
extern void FUN_02031f10(QuestManager *mgr, const QuestRecordArg *record);
extern int FUN_02031f48(QuestManager *mgr, void *query_arg, int entry_idx);
extern void FUN_02031f88(QuestManager *mgr, void *arg_a, void *arg_b, void *arg_c, void *arg_d);
extern void FUN_02031fc0(QuestManager *mgr, const QuestRecordArg *record);
extern void FUN_02031fec(QuestManager *mgr, const QuestRecordArg *record);
extern void FUN_02032018(QuestManager *mgr, int load_both);
extern void FUN_0203208c(QuestManager *mgr);
extern int FUN_020321b8(QuestManager *mgr, int col, int row);
extern int FUN_02032208(QuestManager *mgr, int quest_id, int col, int row, int entry_idx);
extern int FUN_02032250(QuestManager *mgr, int entry_idx);
extern int FUN_0203227c(QuestManager *mgr, int bank_slot, int section_id, int entry_idx, int is_online);
extern u32 FUN_020322c0(QuestManager *mgr);
extern void FUN_020322d4(QuestManager *mgr);
extern void FUN_020322f8(QuestManager *mgr);
extern int FUN_02032310(QuestManager *mgr, const AreaKey *area_key);
extern int FUN_02032350(QuestManager *mgr, const AreaKey *area_key);
extern int FUN_020323fc(QuestManager *mgr);
extern int FUN_02032420(QuestManager *mgr, int block_idx);
extern int FUN_02032444(QuestManager *mgr, int block_idx, int delta);
extern void FUN_02032468(void);
extern void FUN_02032488(void);
extern void FUN_020324b0(AreaWarpState *warp);
extern AreaManagerState *FUN_020324c8(AreaManagerState *mgr);
extern AreaManagerState *FUN_0203254c(AreaManagerState *mgr);
extern void FUN_02032578(AreaManagerState *mgr);
extern void FUN_020325cc(AreaManagerState *mgr);
extern void FUN_0203260c(AreaManagerState *mgr);
extern void FUN_02032838(s8 *dest, const s8 *source);
extern u32 FUN_02032854(AreaManagerState *mgr);
extern QuestEventRecord *FUN_020328d8(QuestEventRecord *rec);
extern void FUN_020328f0(void);
extern void FUN_020328f4(AreaManagerState *mgr, const AreaKey *area_key, int seed_arg);
extern void FUN_02032960(AreaManagerState *mgr);
extern void FUN_02032974(AreaManagerState *mgr);
extern void FUN_020329e8(AreaManagerState *mgr);
extern AreaManagerState *FUN_02032a58(AreaManagerState *mgr);
extern void FUN_02032a64(AreaManagerState *mgr);
extern int FUN_02032bd4(AreaManagerState *mgr);
extern void FUN_02032bfc(AreaKey *out_key, AreaManagerState *mgr, int portal_idx);
extern int FUN_02032c10(AreaKey *out_key, AreaManagerState *mgr, int portal_idx);
extern int FUN_02032c3c(AreaManagerState *mgr, int spawn_idx);
extern int FUN_02032c5c(AreaManagerState *mgr, void *out_pos, void *out_rot);
extern int FUN_02032c80(AreaManagerState *mgr, void *out_min, void *out_max);
extern AreaRoomRecord *FUN_02032ca0(AreaManagerState *mgr, int room_idx);
extern int FUN_02032cd0(AreaManagerState *mgr);
extern int FUN_02032d2c(AreaManagerState *mgr, int attr_idx);
extern void FUN_02032dfc(AreaKey *out_key, const AreaManagerState *mgr);
extern int FUN_02032e14(AreaManagerState *mgr);
extern int FUN_02032e30(AreaManagerState *mgr, int room_idx);
extern AreaRoomRecord *FUN_02032e5c(AreaMapData *map_data, int room_idx);
extern int FUN_02032e78(AreaManagerState *area_mgr, int block_idx);
extern int FUN_02032ea0(AreaManagerState *mgr, int room_idx);
extern u32 FUN_02032ee4(AreaManagerState *mgr, void *out_exit);
extern u32 FUN_02032f00(AreaManagerState *mgr, int room_idx);
extern int FUN_02032fc4(AreaRoomRecord *room, int door_idx, u32 mask);
extern int FUN_02032fe0(AreaManagerState *mgr, int mode_kind, int from_room, int to_room);

extern void FUN_02030994(void);
extern void FUN_020309bc(void);
extern void FUN_02030a64(void *sub_mgr);
extern void FUN_02030a80(void *sub_mgr, const QuestRecordArg *record);
extern void FUN_02031144(void *script_mgr, QuestScriptHeader *script, u32 script_id);
extern QuestManager *FUN_02031a80(void *mem);
extern void FUN_02031b34(QuestManager *mgr);
extern void FUN_02032a9c(AreaManagerState *mgr, AreaCoord *coord);
extern void FUN_0203324c(void);
extern void FUN_02033270(void);
extern void FUN_020332d0(StageFogState *fog, AreaManagerState *area_mgr);
extern int FUN_02033400(StageFogState *fog, int check_mode);
extern void FUN_02033f30(void *res_mgr, u32 mdl_id, u32 tex_id);
extern void FUN_02033fcc(void *res_mgr, u32 mdl_id);
extern u32 FUN_02037adc(void *res_mgr, void *mdl_buf, int flags);
extern int FUN_02037b88(void *res_mgr, u32 handle);
extern u32 FUN_02037bd0(void *res_mgr, void *tex_buf);
extern int FUN_02037c5c(void *res_mgr, u32 handle);
extern u32 FUN_02037c88(void *res_mgr, void *anim_buf, int kind, int flags);
extern int FUN_02037d20(void *res_mgr, u32 handle);
extern int FUN_0203ae60(void *player_actor);
extern int FUN_0205136c(void *enemy_pool, int block_idx, int mode);
extern void FUN_0206d0b8(AreaTransition *trans);
extern void FUN_0206d0cc(AreaTransition *trans);
extern int FUN_0206d0f8(const AreaKey *key);
extern int FUN_0206d124(AreaTransition *trans);
extern int FUN_0206d158(AreaTransition *trans);
extern int FUN_0206d178(AreaKey *key);
extern void FUN_0206d198(AreaKey *key);
extern AreaKey *FUN_0206d1ec(AreaKey *key, u32 a, u32 b, u32 c, u32 d, u32 e);
extern int FUN_0206d2e4(const AreaKey *key, char *out_name);
extern int FUN_0206d36c(const AreaKey *key, u32 *out_variant);
extern int FUN_0206d3dc(const AreaKey *key, s32 *out_mode);
extern QuestScriptHeader *FUN_020781fc(QuestEventRecord *rec);
extern int FUN_020782b4(QuestEventRecord *rec);
extern void *FUN_0207832c(void);
extern void FUN_02078ae0(int event_kind);
extern int FUN_02078ccc(u32 quest_id);
extern void FUN_0207981c(QuestSlot *slot);
extern void FUN_02079834(QuestSlot *slot, void *quest_desc, int active_flag, void *extra);
extern void FUN_02079970(QuestSlot *slot);
extern void FUN_0207f1e4(void *enemy_mgr, const QuestRecordArg *record);
extern void FUN_0207f1f8(void *enemy_mgr);
extern int FUN_0207f20c(void *enemy_mgr, void *query_arg, int entry_idx, s32 block_id);
extern void FUN_0207f270(void *enemy_mgr, const QuestRecordArg *record);
extern void FUN_0207f2b0(void *enemy_mgr, const QuestRecordArg *record);
extern void FUN_0207f308(void *enemy_mgr, void *a, void *b, void *c, u32 diff, void *d, int flag);
extern void FUN_0207f3fc(AreaCoord *coord);
extern void FUN_0207f418(AreaCoord *coord);
extern int FUN_0207f430(AreaCoord *a, AreaCoord *b);
extern int FUN_0207f45c(AreaCoord *a, AreaCoord *b);
extern AreaMapData *FUN_020828d0(void *mem);
extern void FUN_02082a30(AreaMapData *map_data);
extern void FUN_02082a3c(AreaMapData *map_data);
extern void FUN_02082a98(AreaMapData *map_data, const AreaKey *key);
extern void FUN_02082b30(AreaMapData *map_data, int area_type);
extern void FUN_02082bbc(AreaMapData *map_data, int area_type, u32 target_id);
extern void FUN_02082ed0(AreaKey *out_key, AreaMapData *map_data, int portal_idx);
extern int FUN_02082efc(AreaKey *out_key, AreaMapData *map_data, int portal_idx);
extern u16 FUN_02082f20(AreaMapData *map_data, int block_idx);
extern int FUN_02082f70(AreaMapData *map_data, int attr_idx);
extern int FUN_02082fd0(AreaMapData *map_data, void *out_pos, void *out_rot, int block_idx, int portal_idx);
extern int FUN_02083068(AreaMapData *map_data, void *out_min, void *out_max, int block_idx);
extern u32 FUN_02083128(AreaMapData *map_data, int block_idx, void *out_exit);
extern void FUN_02083168(AreaMapData *map_data, int block_idx);
extern void FUN_020831a0(AreaMapData *map_data, int mode, int seed_arg);
extern int FUN_020834c0(int dir);
extern int FUN_02084bf8(void *config);
extern u32 FUN_02084c70(void *config);
extern int FUN_0208ef48(void *msg_mgr, const char *path, int slot_kind);
extern int FUN_0208efa8(void *msg_mgr, int bank_handle, int section_id, int entry_idx);
extern void FUN_0208efd4(void *msg_mgr, int bank_handle);
extern void *FUN_0208f068(void);
extern QuestNodeRecord *FUN_02094264(QuestProgressRecord *progress, int arg);
extern int FUN_02094320(void *quest_table, u32 quest_id, void *out_entry);
extern void FUN_0209cf8c(void *kill_tracker);
extern int FUN_0209cffc(void *kill_tracker);
extern int FUN_0209d018(void *kill_tracker, int block_idx);
extern int FUN_0209d054(void *kill_tracker, int block_idx, int delta);
extern void *FUN_0209f170(void);
extern void FUN_0209f2d0(void *fse_mgr, u32 effect_id);
extern void *FUN_020ba374(const char *path, u32 *out_size, int align);
extern void *FUN_020ba440(void *raw_buf);

/* Proven global symbol bridges */
#define g_StageSubMgr             DAT_02108c54
#define g_ScriptMgr               DAT_02108c58
#define g_QuestManager            DAT_02108c60
#define g_AreaManager             DAT_02108c64
#define g_StageFogState           DAT_02108c68
#define g_ResMgr                  DAT_02108c84
#define g_LocalPlayerActor        DAT_02108d04
#define g_SceneLandManager        DAT_02108d64
#define g_EnemyPoolMgr            DAT_0210e24c
#define g_StoryFlags              DAT_0211a3b8
#define g_QuestModeState          DAT_0211a3c4
#define g_GameConfig              DAT_0211a51c

#define g_QuestDemoMsgMap         DAT_020ec2a0
#define g_QuestMsgTableSolo       DAT_020ec2a8
#define g_QuestMsgTableMulti      DAT_020ec2c0
#define g_QuestMsgPathMulti       DAT_020f6cac
#define g_QuestMsgPathSolo        DAT_020f6cd0
#define g_QuestMsgPathCommon      DAT_020f6cf4
#define g_QuestRelTablePath       DAT_020f6d10

/* Codegen-preserving inline/macro helpers */
enum { SCENE_BOOL_FALSE = 0, SCENE_BOOL_TRUE = 1 };

#define QuestMode_IsSessionActive(qmode) \
    (((qmode).session_id >= 0) ? SCENE_BOOL_TRUE : SCENE_BOOL_FALSE)

#define QuestSlot_IsIdleBool(slot) \
    (((slot)->state_flags == 0) ? SCENE_BOOL_TRUE : SCENE_BOOL_FALSE)

#define QuestSlot_HasProgressBool(slot) \
    (((slot)->progress != 0) ? 1 : 0)

#define QuestRecord_IsFieldBool(rec) \
    (((rec)->field_flag == 1) ? 1 : 0)

#define QuestRecord_IsFieldRouteBool(rec) \
    (((rec)->route_flag == 1) ? SCENE_BOOL_TRUE : SCENE_BOOL_FALSE)

#define AreaMgr_IsFieldBool(mgr) \
    (((mgr)->is_field == 1) ? 1 : 0)

#define AreaMgr_IsCityBool(mgr) \
    (((mgr)->is_field == 0) ? SCENE_BOOL_TRUE : SCENE_BOOL_FALSE)

#define AreaMgr_IsActiveBool(mgr) \
    (((mgr)->area_flags & AREA_FLAG_ACTIVE) ? 1 : 0)

#define AreaRoom_HasParentBool(room) \
    (((room)->parent_room_idx >= 0) ? 1 : 0)

#define AreaRoom_IsRareBool(room) \
    ((((room)->room_flags & AREA_ROOM_FLAG_RARE) != 0) ? 1 : 0)

#define Quest_SelectBankSlot(is_multi) \
    ((is_multi) ? SCENE_BOOL_FALSE : SCENE_BOOL_TRUE)

#define AreaMgr_CurrCoordPtr(mgr) \
    ((AreaCoord *)&(mgr)->is_field)

#define AreaMgr_CopyCurrToPrev(mgr) \
    AreaCoord_Copy(&(mgr)->prev_coord.is_field, &(mgr)->is_field)

#define StoryFlags_HasBit(flags, bit) \
    (((flags) & (bit)) != 0)

#define QuestManager_RawTablesPtr(mgr, idx) \
    ((mgr)->quest_tables[(idx)])

#define g_SceneMountNames         DAT_020f8d04
#define g_LndParamEntry           DAT_020f8d14
#define g_LndCollisionEntry       DAT_020f8d1c
#define g_SceneNarcFmt            DAT_020f8d24
#define g_SceneTexFmt             DAT_020f8d30
#define g_LndModelEntry           DAT_020f8d3c
#define g_LndTexAnimEntry         DAT_020f8d44
#define g_FpNarcFmt               DAT_020f8d4c
#define g_FpTexFmt                DAT_020f8d60
#define g_FpLargeModelEntry       DAT_020f8d74
#define g_FpLargeCamAnimEntry     DAT_020f8d7c
#define g_FpLargeMatAnimEntry     DAT_020f8d84
#define g_FpSmallModelEntry       DAT_020f8d8c
#define g_FpSmallCamAnimEntry     DAT_020f8d94
#define g_FpSmallMatAnimEntry     DAT_020f8d9c
#define g_SetSuffixCityMulti      DAT_020f8da4
#define g_SetSuffixCitySolo       DAT_020f8da8
#define g_SetSuffixDemo           DAT_020f8dac
#define g_SetRelFmt               DAT_020f8db0
#define g_SetSuffixRare           DAT_020f8dc0
#define g_SetSuffixStory          DAT_020f8dc4
#define g_SetSuffixEventDemo      DAT_020f8dc8
#define g_SetSuffixFloorLow       DAT_020f8dcc
#define g_SetSuffixFloorHigh      DAT_020f8dd0
#define g_SetSuffixFloorFmt       DAT_020f8dd4
#define g_SetSuffixFloorDefault   DAT_020f8dd8
#define g_SceneDirFmt             DAT_020f8ddc
#define g_SetDirFmt               DAT_020f8dec

#ifdef __cplusplus
}
#endif

#endif /* PSZ_SCENE_H */
