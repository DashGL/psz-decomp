/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * Batch 11D core engine subsystems (0x020c020c..0x020c5094):
 * 2D Collision & Geometry Helpers, Friend Roster & Profile Record Manager,
 * ExpHeap Allocator Wrapper & NitroSound Manager, 2D Display/OAM/Font/Text &
 * Resource Pool Managers, and Tagged Name / Cartridge Backup Save Manager.
 */
#ifndef PSZ_ENGINE_V3_H
#define PSZ_ENGINE_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral macro helpers (keeps .c bodies E1/E2/E4-free) ---- */
#define ENG3_NEGATE_U32(val)            ((val) * ~0u)
#define ENG3_HALF_DIFF(hi, lo)          ((s32)((hi) - (lo)) / 2)
#define ENG3_U64_LO(val)                ((u32)(val))
#define ENG3_U64_HI(val)                ((u32)((val) >> 32))
#define ENG3_PACK_DATE(y, m, d) \
    ((u16)((((y) & 127u) << 9) | (((m) & 15u) << 5) | ((d) & 31u)))
#define ENG3_RANK_INC(val)              ((s8)((val) + 1))
#define ENG3_KEY_STEP_ADD(k, step)      ((u8)((k) + (step)))
#define ENG3_ZERO_OBJ(ptr, size)        crt_clear((u8 *)(ptr), (size))
#define ENG3_BRIGHT_S8(val)             ((s8)(val))
#define ENG3_TILE_ALIGN_ADD(span, off)  ((s32)((u32)(span) + (u32)((off) % 8)))
#define ENG3_FIND_KEY_PAIR(key, tbl, n) FriendKey_FindIndex((key), (const u64 *)(tbl), (n))
#define ENG3_SAFE_VTABLE_DESTROY(obj) \
    do { if (obj) (obj)->vtbl->destroy(obj); } while (0)
#define ENG3_SAFE_VTABLE_DESTROY_2X(obj) \
    do { if (obj) { if (obj) (obj)->vtbl->destroy(obj); } } while (0)
#define ENG3_DESTROY_RES_POOL(pool) \
    do { if (pool) { ResNodePool_ClearAll(pool); psz_delete(pool); } } while (0)
#define ENG3_SAFE_FREE_ARRAY(ptr) \
    do { if (ptr) { psz_delete_array(ptr); (ptr) = 0; } } while (0)
#define ENG3_VTBL_PTR(sym)              ((const void *)(sym))
#define ENG3_ADDR_NOFOLD_S8(sym)        ((s8 *)((u32)(sym) + 0u))
#define ENG3_ADDR_NOFOLD_VOID(sym)      ((void *)((u32)(sym) + 0u))

/* ---- Domain constants ---- */
#define COL2D_HALF_SCALE                FX32_HALF
#define COL2D_MAX_HIT_DIST              4096000

#define FRIEND_ROSTER_CAPACITY          64
#define FRIEND_RANK_SENTINEL            127
#define FRIEND_KEY_TABLE_ADDR           ((void *)0x0211b444)
#define FRIEND_MGR_ALLOC_SIZE           12u
#define FRIEND_SYNC_STATUS_OK           0
#define FRIEND_SYNC_STATUS_INIT         1
#define FRIEND_SYNC_STATUS_DIRTY        2

#define EXPHEAP_ALIGN_DEFAULT           16
#define RANGE_STATE_ALLOC_SIZE          24u

#define SOUND_MGR_ALLOC_SIZE            272u
#define SOUND_TRACK_SLOT_COUNT          3
#define SOUND_ARCHIVE_DEFAULT_GROUP     10
#define SOUND_SE_FADE_VOLUME_MAX        255

#define REG_MAIN_MASTER_BRIGHT          ((void *)0x0400006c)
#define REG_SUB_MASTER_BRIGHT           ((void *)0x0400106c)
#define DISPLAY_SCREEN_BOTH             0
#define DISPLAY_SCREEN_MAIN             1
#define DISPLAY_SCREEN_SUB              2

#define OAM_ENTRY_COUNT                 128
#define OAM_PRIORITY_MASK               0x0c00u
#define OAM_PRIORITY_LOWEST             0x0c00u

#define FADE_PALETTE_BYTES              32u
#define FADE_MAIN_STATE_BYTES           24u
#define FADE_SUB_STATE_BYTES            16u
#define FADE_MODE_MAIN                  0
#define FADE_MODE_SUB                   1

#define FULLWIDTH_SPACE_CHAR            0x3000u
#define ASCII_SPACE_CHAR                32u
#define WIDE_TEXT_MAX_COLS              42u
#define TEXT_SCRATCH_CAP                256u
#define TEXT_TILE_SIZE                  8
#define GLYPH_NOT_FOUND                 0xffffu

#define FONT_MGR_ALLOC_SIZE             16u
#define FONT_FILE_ALIGN                 32
#define RES_POOL_ALLOC_SIZE             780u
#define RES_POOL_CATEGORY_COUNT         3
#define RES_POOL_SLOTS_PER_CAT          8

#define TAGNAME_HDR_BYTES               2u
#define TAGNAME_BODY_BYTES              14u
#define TAGNAME_ENCODING_ASCII          1
#define TAGNAME_ENCODING_UTF16          2
#define TAGNAME_ASCII_MAX_LEN           12
#define TAGNAME_UTF16_MAX_LEN           6

#define SAVE_MGR_ALLOC_SIZE             0x460u
#define SAVE_MAGIC_BYTES                8u
#define SAVE_HEADER_BYTES               16u
#define SAVE_SLOT_HDR_BYTES             8u
#define SAVE_STATE_READY                0u
#define SAVE_STATE_UNFORMATTED          3u
#define SAVE_ERR_NOT_READY              103u
#define SAVE_ERR_BAD_SLOT               106u
#define SAVE_SIZE_INVALID               (~0u)

/* ==========================================================================
 * Subsystem 1: 2D Collision & Geometry Helpers (0x020c020c..0x020c0488)
 * ========================================================================== */

typedef struct Vec2Fx32 {
    fx32 x;                   /* +0x00 */
    fx32 y;                   /* +0x04 */
} Vec2Fx32;

typedef struct Rect2Fx32 {
    Vec2Fx32 min;             /* +0x00 */
    Vec2Fx32 max;             /* +0x08 */
} Rect2Fx32;

typedef struct Obb2DFrame {
    Vec2Fx32 center;          /* +0x00 */
    Vec2Fx32 axis_x;          /* +0x08 */
    Vec2Fx32 axis_y;          /* +0x10 */
    Vec2Fx32 half_extents;    /* +0x18 */
} Obb2DFrame;

typedef struct Col2DQueryWork {
    u32 hit_flag;             /* +0x00 */
    u32 hit_kind;             /* +0x04 */
    fx32 max_dist;            /* +0x08 */
    u32 hit_info[9];          /* +0x0c..+0x2f */
    u32 hit_count;            /* +0x30 */
} Col2DQueryWork;

/* Globals (exact twin reloc symbols) */
extern u8 DAT_020f5bf4[];
extern u8 DAT_020f5be4[];
extern u8 DAT_020f5bfc[];

#define g_UnitAxisX2D                   DAT_020f5bf4
#define g_UnitAxisY2D                   DAT_020f5be4
#define g_ZeroCol2DHit                  DAT_020f5bfc

/* External callees */
#define Vec2Fx32_Copy                   FUN_02034e8c
#define Vec2Fx32_Scale                  FUN_02034e98
#define Vec2Fx32_Add                    FUN_020bf66c
#define Col2DHit_Reset                  FUN_020bf680
#define Col2D_TestSegmentVsShape        FUN_020bfdf4
#define Col2D_TestObbVsShape            FUN_020c024c

extern void FUN_02034e8c(Vec2Fx32 *dst, const void *src);
extern void FUN_02034e98(Vec2Fx32 *vec, fx32 scale);
extern void FUN_020bf66c(Vec2Fx32 *dst, const void *lhs, const void *rhs);
extern void FUN_020bf680(void *dst, const void *src, s32 mode);
extern s32 FUN_020bfdf4(void *shape_a, void *shape_b, Vec2Fx32 *out_mtv);
extern s32 FUN_020c024c(Obb2DFrame *obb, void *other, void *out_mtv);

/* Batch 11D Subsystem 1 functions */
#define Vec2Fx32_CopyScaled             FUN_020c020c
#define Col2D_TestShapeVsSegment        FUN_020c0220
#define Col2D_TestRectVsShape           FUN_020c0340
#define Col2D_TestShapeVsRect           FUN_020c03a4
#define Vec2Fx32_ClampToRect            FUN_020c03d0
#define Col2D_OnNullNotify              FUN_020c0484
#define Col2DQueryWork_Reset            FUN_020c0488

extern void FUN_020c020c(Vec2Fx32 *dst, const Vec2Fx32 *src, fx32 scale);
extern s32 FUN_020c0220(void *shape_a, void *shape_b, Vec2Fx32 *out_mtv);
extern s32 FUN_020c0340(const Rect2Fx32 *bounds, void *other, Vec2Fx32 *out_mtv);
extern s32 FUN_020c03a4(void *shape_a, void *rect_b, Vec2Fx32 *out_mtv);
extern void FUN_020c03d0(const Vec2Fx32 *point, Rect2Fx32 bounds, Vec2Fx32 *out_point);
extern void FUN_020c0484(void *receiver, s32 kind);
extern void FUN_020c0488(Col2DQueryWork *work);

/* ==========================================================================
 * Subsystem 2: Friend Roster & Profile Record Manager (0x020c05f8..0x020c1190)
 * ========================================================================== */

typedef struct FriendRecord {
    s8 lock_flag;             /* +0x00: nonzero protects slot from eviction */
    s8 active_flag;           /* +0x01: 1 when slot populated */
    s8 rank_order;            /* +0x02: relative recency/priority rank */
    s8 _pad03;                /* +0x03 */
    u16 packed_date;          /* +0x04: (year<<9)|(month<<5)|day */
    u16 friend_id;            /* +0x06: unique friend identifier */
    u32 friend_code_lo;       /* +0x08 */
    u32 friend_code_hi;       /* +0x0c */
    s16 name_chars[9];        /* +0x10..+0x21 */
    s16 comment_head;         /* +0x22 */
    u8 profile_tail[16];      /* +0x24..+0x33 */
} FriendRecord;               /* 0x34 (52) bytes */

typedef struct FriendKeyEntry {
    u8 bytes[12];             /* +0x00..+0x0b */
} FriendKeyEntry;             /* 0x0c (12) bytes */

typedef struct FriendKeyPair {
    u32 lo;                   /* +0x00 */
    u32 hi;                   /* +0x04 */
} FriendKeyPair;              /* 0x08 (8) bytes */

typedef struct FriendRosterBlockD {
    u8 _header[0x358];        /* +0x000..+0x357 */
    FriendRecord records[FRIEND_ROSTER_CAPACITY]; /* +0x358 */
} FriendRosterBlockD;

typedef struct FriendManager FriendManager;

typedef struct FriendMgrVtbl {
    void *dtor;               /* +0x00 */
    void (*destroy)(FriendManager *mgr); /* +0x04 */
} FriendMgrVtbl;

struct FriendManager {
    const FriendMgrVtbl *vtbl; /* +0x00 */
    u8 sync_status;            /* +0x04 */
    u8 _pad05[3];              /* +0x05..+0x07 */
    u32 dirty_flag;            /* +0x08 */
};

typedef struct FriendGlobalState {
    FriendManager *instance;  /* +0x00 (0x0211b3d8) */
    u32 rtc_year;             /* +0x04 (0x0211b3dc) */
    u32 rtc_month;            /* +0x08 (0x0211b3e0) */
    u32 rtc_day;              /* +0x0c (0x0211b3e4) */
} FriendGlobalState;

/* Globals (exact twin reloc symbols) */
extern const FriendMgrVtbl DAT_020fca38[];
extern FriendGlobalState DAT_0211b3d8;
extern u8 DAT_0211b3dc[];
extern u8 DAT_0211b3f0[];
extern u8 DAT_0211b404[];
extern FriendKeyEntry DAT_0211b444[FRIEND_ROSTER_CAPACITY];
extern FriendKeyEntry data_0211b444[FRIEND_ROSTER_CAPACITY];
extern const FriendKeyEntry D_0211b444[FRIEND_ROSTER_CAPACITY];
extern FriendRecord data_0211b744[FRIEND_ROSTER_CAPACITY];
extern FriendRecord D_0211b744[FRIEND_ROSTER_CAPACITY];
extern FriendRosterBlockD D_0211b3ec;
extern FriendKeyPair DAT_0211c444[FRIEND_ROSTER_CAPACITY];
extern s8 DAT_0211c644[];
extern s8 DAT_0211c664[];

#define g_FriendMgrVtbl                 DAT_020fca38
#define g_FriendState                   DAT_0211b3d8
#define g_FriendRtcDate                 DAT_0211b3dc
#define g_FriendSelfProfile             DAT_0211b3f0
#define g_FriendDwcUserData             DAT_0211b404
#define g_FriendKeyTable                DAT_0211b444
#define g_FriendKeyTableData            data_0211b444
#define g_FriendKeyTableD               D_0211b444
#define g_FriendRecordsData             data_0211b744
#define g_FriendRecordsD                D_0211b744
#define g_FriendRosterBlockD            D_0211b3ec
#define g_FriendRecentKeys              DAT_0211c444
#define g_FriendRatingBegin             DAT_0211c644
#define g_FriendRatingEnd               DAT_0211c664

/* External callees */
#define RTC_ReadDate                    FUN_02068b3c
#define ProfileTail_Copy                FUN_020743fc
#define SelfProfile_CopyOut             FUN_02074504
#define GameCode_GetLocalId             FUN_020bceac
#define FriendId_AllocateNext           FUN_020c0598
#define FriendKey_InsertFront           FUN_020c0a7c
#define FriendKey_Remove                FUN_020c0abc
#define FriendDwc_MarkSynced            FUN_020c0bc4
#define FriendDwc_PrepareExport         FUN_020c0be4
#define ProfileTail_Clear               FUN_020c4560
#define DWC_IsFriendBuddy               FUN_020dd250
#define DWC_CheckFriendKey              FUN_020dd3fc
#define DWC_FriendKeyToData             FUN_020dd468
#define DWC_IsValidFriendData           FUN_020dd6c4
#define DWC_CreateUserData              FUN_020dd6e0
#define DWC_CheckUserData               FUN_020dd6e8
#define DWC_CheckDirtyFlag              FUN_020dd724
#define DWC_CheckHasProfile             FUN_020dd740
#define DWC_ClearDirtyFlag              FUN_020dd7e4
#define DWC_CreateFriendKey             FUN_020dd878
#define DWC_CreateExchangeToken         FUN_020dd8b8
#define DWC_IsEqualFriendData           FUN_020dd920
#define DWC_CountValidFriends           FUN_020e25a0
#define DWC_DeleteBuddyFriendData       FUN_020e2648

extern u32 FUN_02068b3c(void *out_date);
extern void FUN_020743fc(void *dst, const void *src);
extern void FUN_02074504(void *src, void *dst);
extern u32 FUN_020bceac(void);
extern u16 FUN_020c0598(void);
extern s32 FUN_020c0a7c(u32 key_lo, u32 key_hi, FriendKeyPair *table, s32 count);
extern s32 FUN_020c0abc(u32 key_lo, u32 key_hi, FriendKeyPair *table, s32 count);
extern void FUN_020c0bc4(void);
extern void FUN_020c0be4(void);
extern void FUN_020c4560(void *tail);
extern s32 FUN_020dd250(const void *entry);
extern s32 FUN_020dd3fc(void *user_data, u32 key_lo, u32 key_hi);
extern void FUN_020dd468(void *out_data, u32 key_lo, u32 key_hi);
extern s32 FUN_020dd6c4(const void *entry);
extern void FUN_020dd6e0(void *user_data, u32 game_code);
extern s32 FUN_020dd6e8(const void *user_data);
extern s32 FUN_020dd724(const void *user_data);
extern s32 FUN_020dd740(const void *user_data);
extern void FUN_020dd7e4(void *user_data);
extern u64 FUN_020dd878(void *user_data);
extern void FUN_020dd8b8(void *user_data, void *out_token);
extern s32 FUN_020dd920(const void *lhs, const void *rhs);
extern s32 FUN_020e25a0(void *table, s32 capacity);
extern void FUN_020e2648(void *entry);

/* Batch 11D Subsystem 2 functions */
#define FriendRecord_InitWithCode       FUN_020c05f8
#define FriendRecord_Clear              FUN_020c062c
#define FriendRecord_SetPackedDate      FUN_020c064c
#define FriendRecord_UpdateProfile      FUN_020c06ac
#define FriendMgr_Ctor                  FUN_020c06d4
#define FriendMgr_Delete                FUN_020c070c
#define FriendMgr_CopySelfProfile       FUN_020c0790
#define FriendRoster_CompactRanks       FUN_020c086c
#define FriendRoster_SumRatingBias      FUN_020c0978
#define FriendRoster_ApplyKeyAction     FUN_020c09bc
#define FriendRoster_PromoteRecentKey   FUN_020c0a08
#define FriendKey_MoveToFront           FUN_020c0a40
#define FriendKey_FindIndex             FUN_020c0af8
#define FriendMgr_FlushDirtyUserData    FUN_020c0b30
#define FriendMgr_ValidateUserData      FUN_020c0b64
#define FriendMgr_GetOrCreate           FUN_020c0c18
#define FriendMgr_DestroyInstance       FUN_020c0c40
#define FriendMgr_RefreshRtcDate        FUN_020c0c58
#define FriendMgr_GetLocalFriendKey     FUN_020c0c68
#define FriendMgr_BuildLocalFriendData  FUN_020c0c78
#define FriendMgr_ExportExchangeToken   FUN_020c0ca8
#define FriendRoster_HasBuddyEntry      FUN_020c0f50
#define FriendRoster_FindEntryIndex     FUN_020c0f9c
#define FriendRoster_EvictOldestUnlocked FUN_020c1080
#define FriendRoster_CountActive        FUN_020c10ec
#define FriendRoster_FindByFriendId     FUN_020c1190

extern void FUN_020c05f8(FriendRecord *rec, u32 code_lo, u32 code_hi);
extern void FUN_020c062c(FriendRecord *rec);
extern FriendRecord *FUN_020c064c(FriendRecord *rec, u32 year, u32 month, u32 day);
extern void FUN_020c06ac(FriendRecord *rec, const void *profile_src);
extern FriendManager *FUN_020c06d4(FriendManager *mgr);
extern FriendManager *FUN_020c070c(FriendManager *mgr);
extern s32 FUN_020c0790(void *out_profile);
extern void FUN_020c086c(void);
extern s32 FUN_020c0978(void);
extern s32 FUN_020c09bc(s32 mode, u32 key_lo, u32 key_hi);
extern s32 FUN_020c0a08(u64 key);
extern s32 FUN_020c0a40(u64 key, FriendKeyPair *table, s32 count);
extern s32 FUN_020c0af8(u64 key, const u64 *table, s32 count);
extern s32 FUN_020c0b30(FriendManager *mgr);
extern u32 FUN_020c0b64(FriendManager *mgr);
extern FriendManager *FUN_020c0c18(void);
extern void FUN_020c0c40(void);
extern u32 FUN_020c0c58(void);
extern u64 FUN_020c0c68(void);
extern s32 FUN_020c0c78(void *out_data);
extern void FUN_020c0ca8(void *out_token);
extern s32 FUN_020c0f50(const void *key_data);
extern s32 FUN_020c0f9c(const void *key_data);
extern s32 FUN_020c1080(void);
extern s32 FUN_020c10ec(void);
extern FriendRecord *FUN_020c1190(u32 friend_id, s32 buddy_only);

/* ==========================================================================
 * Subsystem 3: ExpHeap Allocator Wrapper & NitroSound Manager
 * (0x020c133c..0x020c1f10)
 * ========================================================================== */

typedef struct ExpHeapWrapper {
    const void *vtbl;         /* +0x00 */
    void *raw_buf;            /* +0x04 */
    void *heap_handle;        /* +0x08 */
    u8 allocator[16];         /* +0x0c..+0x1b */
    u8 group_id;              /* +0x1c */
    u8 _pad1d[3];             /* +0x1d..+0x1f */
} ExpHeapWrapper;

typedef struct SoundTrackSlot {
    s32 track_id;             /* +0x00 */
    u32 state;                /* +0x04 */
    u32 handle;               /* +0x08 */
} SoundTrackSlot;             /* 0x0c (12) bytes */

typedef struct SoundArchiveSlot {
    u8 data[148];             /* +0x00..+0x93 */
} SoundArchiveSlot;           /* 0x94 (148) bytes */

typedef struct SoundManager SoundManager;

typedef struct SoundMgrVtbl {
    void *dtor;               /* +0x00 */
    void (*destroy)(SoundManager *mgr); /* +0x04 */
} SoundMgrVtbl;

struct SoundManager {
    const SoundMgrVtbl *vtbl; /* +0x00 */
    void *work_buf;           /* +0x04 */
    void *main_heap;          /* +0x08 */
    u32 _unk0c[2];            /* +0x0c..+0x13 */
    void **sub_heaps;         /* +0x14 */
    s32 main_heap_min_level;  /* +0x18 */
    s32 *sub_heap_min_levels; /* +0x1c */
    u8 main_archive[148];     /* +0x20..+0xb3 */
    SoundArchiveSlot *sub_archives; /* +0xb4 */
    u32 bgm_handle;           /* +0xb8 */
    u32 se_handle;            /* +0xbc */
    u32 stream_handle;        /* +0xc0 */
    SoundTrackSlot track_slots[SOUND_TRACK_SLOT_COUNT]; /* +0xc4..+0xe7 */
    u32 _unkE8[6];            /* +0xe8..+0xff */
    u32 master_volume;        /* +0x100 */
    u32 default_player_vol;   /* +0x104 */
    u32 _unk108;              /* +0x108 */
    u32 bgm_state;            /* +0x10c */
};                            /* 0x110 (272) bytes */

/* Globals (exact twin reloc symbols) */
extern u8 DAT_020fca4c[];
extern u8 D_020fca40;
extern const SoundMgrVtbl DAT_020fca6c[];
extern SoundManager *DAT_0211c85c;

#define g_ExpHeapVtbl                   DAT_020fca4c
#define g_ExpHeapNextGroupId            D_020fca40
#define g_SoundMgrVtbl                  DAT_020fca6c
#define g_SoundMgr                      DAT_0211c85c

/* External callees */
#define Snd_SetMasterVolume             FUN_0200d518
#define SndHandle_Stop                  FUN_0200d74c
#define SndHandle_Release               FUN_0200d7b8
#define SndHandle_SetVolume             FUN_0200d7d8
#define SndHandle_MoveVolume            FUN_0200d86c
#define SndArc_InitOnMemory             FUN_0200e834
#define SndArc_SetCurrent               FUN_0200eb60
#define SndHeap_Clear                   FUN_0200f0d0
#define SndHeap_SaveState               FUN_0200f1f4
#define SndHeap_LoadState               FUN_0200f240
#define SndHeap_GetCurrentLevel         FUN_0200f314
#define SndArc_LoadSeq                  FUN_0200f3d8
#define SndArc_LoadBank                 FUN_0200f404
#define SndArcPlayer_Setup              FUN_0200fe0c
#define SndArcPlayer_StartSeq           FUN_0200fea8
#define SndArcPlayer_StartSeqEx         FUN_0200fef0
#define SndArc_LoadGroup                FUN_02010130
#define SndArcStrm_Start                FUN_02010378
#define SndArcStrm_SetVolume            FUN_020103bc
#define NNS_FndCreateExpHeapEx          FUN_02012168
#define NNS_FndDestroyExpHeap           FUN_020121a0
#define NNS_FndAllocFromExpHeapEx       FUN_020121ac
#define NNS_FndFreeToExpHeap            FUN_020121dc
#define NNS_FndSetGroupIDForExpHeap     FUN_020122c4
#define NNS_FndInitAllocatorForExpHeap  FUN_02012890
#define psz_free_aligned                FUN_020ba8b4
#define psz_alloc_aligned_ex            FUN_020ba8bc
#define RangeState_Ctor                 FUN_020c14b8
#define SoundMgr_Ctor                   FUN_020c14f0
#define SoundMgr_ReleaseSubArchives     FUN_020c1768
#define SoundMgr_ResolveVolume          FUN_020c1e44

extern void FUN_0200d518(u32 volume);
extern u32 FUN_0200d74c(void *handle, u32 fade_frames);
extern void FUN_0200d7b8(void *handle);
extern void FUN_0200d7d8(void *handle, s32 volume);
extern void FUN_0200d86c(void *handle, s32 target_vol, u32 frames);
extern s32 FUN_0200e834(void *arc, const void *path, void *heap, s32 flag);
extern void FUN_0200eb60(void *arc);
extern void FUN_0200f0d0(void *heap);
extern s32 FUN_0200f1f4(void *heap);
extern void FUN_0200f240(void *heap, s32 level);
extern s32 FUN_0200f314(void *heap);
extern s32 FUN_0200f3d8(u32 seq_id, void *heap);
extern s32 FUN_0200f404(u32 bank_id, void *heap);
extern void FUN_0200fe0c(void *heap);
extern void FUN_0200fea8(void *handle, u32 seq_id);
extern s32 FUN_0200fef0(void *handle, u32 player_no, u32 seq_id);
extern void FUN_02010130(s32 group_id, void *heap);
extern void FUN_02010378(void *handle, u32 strm_id, u32 start_pos);
extern void FUN_020103bc(void *handle, u32 volume);
extern void *FUN_02012168(void *buf, u32 size, u32 opt_flag);
extern void FUN_020121a0(void *heap);
extern void *FUN_020121ac(void *heap, s32 size, s32 align);
extern void FUN_020121dc(void *heap, void *block);
extern u32 FUN_020122c4(void *heap, u32 group_id);
extern void FUN_02012890(void *allocator, void *heap, u32 align);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, s32 align);
extern void *FUN_020c14b8(void *state, u32 low, u32 high);
extern SoundManager *FUN_020c14f0(SoundManager *mgr, u32 arg);
extern void FUN_020c1768(void);
extern s32 FUN_020c1e44(s32 raw_vol);

/* Batch 11D Subsystem 3 functions */
#define ExpHeapWrap_Ctor                FUN_020c133c
#define ExpHeapWrap_Dtor                FUN_020c1388
#define ExpHeapWrap_Delete              FUN_020c13a4
#define ExpHeapWrap_Alloc               FUN_020c13c8
#define ExpHeapWrap_Free                FUN_020c13ec
#define ExpHeapWrap_AllocSecondary      FUN_020c140c
#define ExpHeapWrap_FreeSecondary       FUN_020c1430
#define RangeState_Create               FUN_020c149c
#define RangeState_NullDtor             FUN_020c14dc
#define SoundMgr_Dtor                   FUN_020c15a8
#define SoundMgr_Delete                 FUN_020c15e4
#define SoundMgr_Create                 FUN_020c1624
#define SoundMgr_DestroyInstance        FUN_020c163c
#define SoundMgr_PopMainHeapLevel       FUN_020c183c
#define SoundMgr_GetSubHeapLevel        FUN_020c186c
#define SoundMgr_SaveSubHeapState       FUN_020c1884
#define SoundMgr_PopSubHeapLevel        FUN_020c189c
#define SoundMgr_PlayBgm                FUN_020c18d8
#define SoundMgr_PlayStream             FUN_020c1908
#define SoundMgr_PlaySeWithFade         FUN_020c193c
#define SoundMgr_StopBgm                FUN_020c1988
#define SoundMgr_MountMainArchive       FUN_020c19b0
#define SoundMgr_LoadSeq                FUN_020c1aac
#define SoundMgr_LoadBank               FUN_020c1ae0
#define SoundMgr_ClearMainHeap          FUN_020c1b14
#define SoundMgr_ClearSubHeap           FUN_020c1b30
#define SoundMgr_ResetSubHeapToMin      FUN_020c1b50
#define SoundMgr_SetMasterVolume        FUN_020c1b8c
#define SoundMgr_StopAllTrackSlots      FUN_020c1e64
#define SoundMgr_SelectArchive          FUN_020c1f10

extern ExpHeapWrapper *FUN_020c133c(ExpHeapWrapper *wrap, u32 size);
extern ExpHeapWrapper *FUN_020c1388(ExpHeapWrapper *wrap);
extern ExpHeapWrapper *FUN_020c13a4(ExpHeapWrapper *wrap);
extern void *FUN_020c13c8(ExpHeapWrapper *wrap, s32 size, s32 align);
extern void FUN_020c13ec(ExpHeapWrapper *wrap, void *block);
extern void *FUN_020c140c(ExpHeapWrapper *wrap, s32 size, s32 align);
extern void FUN_020c1430(ExpHeapWrapper *wrap, void *block);
extern void *FUN_020c149c(u32 low, u32 high);
extern void FUN_020c14dc(void *receiver);
extern SoundManager *FUN_020c15a8(SoundManager *mgr);
extern SoundManager *FUN_020c15e4(SoundManager *mgr);
extern SoundManager *FUN_020c1624(u32 arg);
extern void FUN_020c163c(void);
extern void FUN_020c183c(s32 target_level);
extern s32 FUN_020c186c(u32 slot_idx);
extern s32 FUN_020c1884(u32 slot_idx);
extern void FUN_020c189c(s32 target_level, u32 slot_idx);
extern void FUN_020c18d8(u32 seq_id, s32 arc_idx);
extern void FUN_020c1908(u32 strm_id, u32 start_pos, s32 arc_idx);
extern void FUN_020c193c(u32 player_no, u32 seq_id, s32 raw_vol, u32 fade_frames, s32 arc_idx);
extern u32 FUN_020c1988(u32 fade_frames);
extern void FUN_020c19b0(const void *path);
extern s32 FUN_020c1aac(u32 seq_id, s32 arc_idx);
extern s32 FUN_020c1ae0(u32 bank_id, s32 arc_idx);
extern void FUN_020c1b14(void);
extern void FUN_020c1b30(u32 slot_idx);
extern void FUN_020c1b50(u32 slot_idx);
extern void FUN_020c1b8c(u32 volume);
extern void FUN_020c1e64(SoundManager *mgr);
extern void FUN_020c1f10(s32 arc_idx);

/* ==========================================================================
 * Subsystem 4: 2D Display/OAM, Palette Fade, Font/Text & Resource Pool
 * (0x020c2fc8..0x020c3f6c)
 * ========================================================================== */

typedef struct OamAttrEntry {
    u16 attr0;                /* +0x00 */
    u16 attr1;                /* +0x02 */
    u16 attr2;                /* +0x04 */
    u16 affine_param;         /* +0x06 */
} OamAttrEntry;               /* 0x08 (8) bytes */

typedef struct PaletteFadeCtrl {
    const void *vtbl;         /* +0x00 */
    u32 main_pal_state[6];    /* +0x04..+0x1b */
    u32 sub_pal_state[4];     /* +0x1c..+0x2b */
    u32 fade_phase;           /* +0x2c */
    u32 fade_step;            /* +0x30 */
    u32 fade_target;          /* +0x34 */
    u32 fade_flags;           /* +0x38 */
} PaletteFadeCtrl;

typedef struct GlyphDirection {
    s8 x;                     /* +0x00 */
    s8 y;                     /* +0x01 */
} GlyphDirection;

typedef struct FontGlyphInfo {
    u8 _pad00[7];             /* +0x00..+0x06 */
    u8 orientation;           /* +0x07 */
} FontGlyphInfo;

typedef struct FontResource {
    u32 _unk00[2];            /* +0x00..+0x07 */
    FontGlyphInfo *glyph_info; /* +0x08 */
} FontResource;

typedef struct TextPrinter {
    u32 _unk00;               /* +0x00 */
    FontResource **font_ref;  /* +0x04 */
} TextPrinter;

typedef struct TextCanvasVtbl {
    void *slot0;              /* +0x00 */
    void (*clear_surface)(void *surface, u32 fill_color); /* +0x04 */
    void (*fill_rect)(void *surface, u32 color, u32 x, u32 y, u32 w, u32 h); /* +0x08 */
} TextCanvasVtbl;

typedef struct TextBoxCanvas {
    u32 _unk00;               /* +0x00 */
    u32 surface_work[5];      /* +0x04..+0x17 */
    const TextCanvasVtbl *vtbl; /* +0x18 */
    TextPrinter printer;      /* +0x1c..+0x23 */
    u32 _unk24[2];            /* +0x24..+0x2b */
    s32 origin_x;             /* +0x2c */
    s32 origin_y;             /* +0x30 */
    u32 _unk34;               /* +0x34 */
    u32 text_limit;           /* +0x38 */
} TextBoxCanvas;

typedef struct FontManager FontManager;

typedef struct FontMgrVtbl {
    void *dtor;               /* +0x00 */
    void (*destroy)(FontManager *mgr); /* +0x04 */
} FontMgrVtbl;

struct FontManager {
    const FontMgrVtbl *vtbl;  /* +0x00 */
    void *font_handle;        /* +0x04 */
    u32 _unk08;               /* +0x08 */
    void *font_buf;           /* +0x0c */
};

typedef struct ResourceNode {
    u32 fields[8];            /* +0x00..+0x1f */
} ResourceNode;               /* 0x20 (32) bytes */

typedef struct ResourceNodePool {
    ResourceNode *category_heads[RES_POOL_CATEGORY_COUNT]; /* +0x00..+0x0b */
    ResourceNode categories[RES_POOL_CATEGORY_COUNT][RES_POOL_SLOTS_PER_CAT]; /* +0x0c..+0x30b */
} ResourceNodePool;           /* 0x30c (780) bytes */

/* Globals (exact twin reloc symbols) */
extern u8 DAT_0211c8f0[];
extern u8 DAT_0211c90c[];
extern u32 data_020fcb20[];
extern u8 DAT_020fcb34[];
extern u8 DAT_020f5c24[];
extern u8 DAT_0211ccd0[];
extern const FontMgrVtbl DAT_020fcb44[];
extern FontManager *DAT_0211ced0;
extern ResourceNodePool *DAT_0211ced4;

#define g_MainSpriteList                DAT_0211c8f0
#define g_SubSpriteList                 DAT_0211c90c
#define g_SpriteEngineActive            data_020fcb20
#define g_PaletteFadeVtbl               DAT_020fcb34
#define g_FadePaletteTable              DAT_020f5c24
#define g_TextScratchBuf                DAT_0211ccd0
#define g_FontMgrVtbl                   DAT_020fcb44
#define g_FontMgr                       DAT_0211ced0
#define g_ResNodePool                   DAT_0211ced4

/* External callees */
#define SpriteList_AllocSlot            FUN_02012f40
#define SpriteList_FreeSlot             FUN_02013024
#define SpriteList_CommitOam            FUN_020130e8
#define OamMgr_GetBuffer                FUN_02013414
#define OamMgr_BeginFrame               FUN_0201441c
#define Font_InitResource               FUN_02016cc8
#define Font_LookupGlyphIndex           FUN_02016cec
#define TextPrinter_DrawString          FUN_02018444
#define GX_SetMasterBrightnessReg       FUN_0205cf10
#define GX_GetMasterBrightnessReg       FUN_0205cf38
#define GX_LoadBGPltt                   FUN_0205eb64
#define GXS_LoadBGPltt                  FUN_0205ebb8
#define File_GetSize                    FUN_020ba288
#define File_ReadIntoBuffer             FUN_020ba2d4
#define Text_FormatScratch              FUN_020c36e4
#define WideText_MeasureWrapped         FUN_020c3740
#define FontMgr_Ctor                    FUN_020c3924
#define FontMgr_GetFontHandle           FUN_020c39b4
#define FontMgr_IsLoaded                FUN_020c39e4
#define ResNode_Init                    FUN_020c3a84
#define ResNodePool_Ctor                FUN_020c3a9c
#define ResNodePool_ClearAll            FUN_020c3be0
#define ResNodePool_ClearCategory       FUN_020c3c90

extern u32 FUN_02012f40(void *list, u32 kind, u32 count);
extern u32 FUN_02013024(void *list, u32 slot);
extern void FUN_020130e8(void *list);
extern OamAttrEntry *FUN_02013414(s32 engine_id);
extern void FUN_0201441c(void);
extern void FUN_02016cc8(void *font_slot, void *font_buf);
extern u32 FUN_02016cec(void *font_handle, u32 char_code);
extern void FUN_02018444(TextPrinter *printer, s32 x, s32 y, u32 style, u32 limit, const void *text, GlyphDirection dir);
extern void FUN_0205cf10(void *reg_addr, s32 value);
extern s32 FUN_0205cf38(void *reg_addr);
extern void FUN_0205eb64(const void *src, s32 offset, u32 size);
extern void FUN_0205ebb8(const void *src, s32 offset, u32 size);
extern u32 FUN_020ba288(const void *path);
extern u32 FUN_020ba2d4(const void *path, void *dst);
extern void FUN_020c36e4(void *dst, const void *src, u32 cap);
extern s32 FUN_020c3740(u16 *text, u32 max_cols);
extern FontManager *FUN_020c3924(FontManager *mgr);
extern void *FUN_020c39b4(FontManager *mgr);
extern s32 FUN_020c39e4(FontManager *mgr);
extern void FUN_020c3a84(ResourceNode *node);
extern ResourceNodePool *FUN_020c3a9c(ResourceNodePool *pool);
extern void FUN_020c3be0(ResourceNodePool *pool);
extern s32 FUN_020c3c90(ResourceNodePool *pool, u32 category);

/* Batch 11D Subsystem 4 functions */
#define Display_GetMasterBrightness     FUN_020c2fc8
#define SpriteMgr_ResetSubOamPriorities FUN_020c31ec
#define SpriteMgr_CommitActiveLists     FUN_020c3220
#define MainSpriteList_AllocSlot        FUN_020c33f8
#define SubSpriteList_AllocSlot         FUN_020c340c
#define MainSpriteList_FreeSlot         FUN_020c3420
#define SubSpriteList_FreeSlot          FUN_020c3430
#define PaletteFade_Ctor                FUN_020c3564
#define PaletteFade_NullCallback        FUN_020c3578
#define PaletteFade_Delete              FUN_020c357c
#define PaletteFade_Reset               FUN_020c3588
#define PaletteFade_UploadBlackPltt     FUN_020c35ac
#define WideText_ExpandSpacesAndMeasure FUN_020c3768
#define TextPrinter_DrawOriented        FUN_020c37e0
#define TextBoxCanvas_DrawFormatted     FUN_020c3864
#define TextBox_CalcTileSpan            FUN_020c38c8
#define TextBoxCanvas_ClearSurface      FUN_020c38f0
#define TextBoxCanvas_FillSurfaceRect   FUN_020c3900
#define FontMgr_Dtor                    FUN_020c3938
#define FontMgr_Delete                  FUN_020c394c
#define FontMgr_LoadFile                FUN_020c3968
#define FontMgr_Unload                  FUN_020c39c8
#define FontMgr_HasGlyph                FUN_020c39f4
#define FontMgr_GetOrCreate             FUN_020c3a28
#define FontMgr_DestroyInstance         FUN_020c3a50
#define ResNodePool_GetOrCreate         FUN_020c3aec
#define ResNodePool_CreateInstance      FUN_020c3b04
#define ResNodePool_DestroyInstance     FUN_020c3b28
#define ResNodePool_ResetCategory       FUN_020c3c20
#define PSZ_StrNLen                     FUN_020c3f6c

extern s32 FUN_020c2fc8(s32 screen_mode);
extern void FUN_020c31ec(void);
extern void FUN_020c3220(void);
extern u32 FUN_020c33f8(u32 kind, u32 count);
extern u32 FUN_020c340c(u32 kind, u32 count);
extern u32 FUN_020c3420(u32 slot);
extern u32 FUN_020c3430(u32 slot);
extern PaletteFadeCtrl *FUN_020c3564(PaletteFadeCtrl *ctrl);
extern void FUN_020c3578(void *receiver);
extern PaletteFadeCtrl *FUN_020c357c(PaletteFadeCtrl *ctrl);
extern void FUN_020c3588(PaletteFadeCtrl *ctrl);
extern void FUN_020c35ac(void *ctrl, s32 screen_mode);
extern s32 FUN_020c3768(u16 *text);
extern void FUN_020c37e0(TextPrinter *printer, s32 x, s32 y, u32 style, u32 limit, const void *text);
extern void FUN_020c3864(TextBoxCanvas *canvas, const void *text, s32 x, s32 y, u32 style);
extern s32 FUN_020c38c8(u32 ctx, s32 pixel_span, s32 origin_px);
extern void FUN_020c38f0(TextBoxCanvas *canvas, u32 fill_color);
extern void FUN_020c3900(TextBoxCanvas *canvas, u32 x, u32 y, u32 width, u32 height);
extern FontManager *FUN_020c3938(FontManager *mgr);
extern FontManager *FUN_020c394c(FontManager *mgr);
extern s32 FUN_020c3968(FontManager *mgr, const void *path);
extern void FUN_020c39c8(FontManager *mgr);
extern s32 FUN_020c39f4(FontManager *mgr, u32 char_code);
extern FontManager *FUN_020c3a28(void);
extern void FUN_020c3a50(void);
extern ResourceNodePool *FUN_020c3aec(void);
extern void FUN_020c3b04(void);
extern void FUN_020c3b28(void);
extern void FUN_020c3c20(ResourceNodePool *pool, u32 category);
extern u32 FUN_020c3f6c(const s8 *text, u32 limit);

/* ==========================================================================
 * Subsystem 5: Tagged Name Record, Cartridge Backup Save Manager & Stream Task
 * (0x020c4434..0x020c5094)
 * ========================================================================== */

typedef struct TaggedNameRecord {
    u8 encoding_kind;         /* +0x00: 1=ASCII, 2=UTF-16 */
    u8 flags;                 /* +0x01 */
    union {
        char ascii[TAGNAME_BODY_BYTES];
        u16 utf16[TAGNAME_BODY_BYTES / 2];
    } body;                   /* +0x02..+0x0f */
} TaggedNameRecord;           /* 0x10 (16) bytes */

typedef struct SaveSlotEntry {
    u32 offset;               /* +0x00 */
    u32 size;                 /* +0x04 */
} SaveSlotEntry;              /* 0x08 (8) bytes */

typedef struct SaveSlotHeader {
    u32 checksum;             /* +0x00 */
    u32 payload_size;         /* +0x04 */
} SaveSlotHeader;             /* 0x08 (8) bytes */

typedef struct SaveCardHeader {
    u8 magic[SAVE_MAGIC_BYTES]; /* +0x00..+0x07 */
    u32 format_version;       /* +0x08 */
    u32 reserved;             /* +0x0c */
} SaveCardHeader;             /* 0x10 (16) bytes */

typedef struct SaveCardManager SaveCardManager;

typedef void (*SaveCardErrCallback)(s32 code);

typedef struct SaveMgrVtbl {
    void *dtor;               /* +0x00 */
    void (*destroy)(SaveCardManager *mgr); /* +0x04 */
} SaveMgrVtbl;

struct SaveCardManager {
    const SaveMgrVtbl *vtbl;  /* +0x00 */
    u32 format_version;       /* +0x04 */
    u32 card_state;           /* +0x08 */
    u32 _unk0c[4];            /* +0x0c..+0x1b */
    SaveCardErrCallback error_cb; /* +0x1c */
    u32 _unk20;               /* +0x20 */
    u32 last_error;           /* +0x24 */
    u8 cipher_key_step;       /* +0x28 */
    u8 _pad29[11];            /* +0x29..+0x33 */
    SaveSlotEntry *slot_table; /* +0x34 */
    s32 slot_count;           /* +0x38 */
    SaveSlotHeader slot_hdr;  /* +0x3c..+0x43 */
};

typedef struct StreamTaskNode {
    const void *vtbl;         /* +0x00 */
    u32 _unk04[9];            /* +0x04..+0x27 */
    void *stream_buf;         /* +0x28 */
} StreamTaskNode;

/* Globals (exact twin reloc symbols) */
extern u8 DAT_020f5c44[];
extern const SaveMgrVtbl DAT_020fcb90[];
extern SaveCardManager *DAT_0211ceec;
extern u8 DAT_020fcba0[];

#define g_SaveMagicBytes                DAT_020f5c44
#define g_SaveMgrVtbl                   DAT_020fcb90
#define g_SaveCardMgr                   DAT_0211ceec
#define g_StreamTaskVtbl                DAT_020fcba0

/* External callees */
#define StreamTaskBase_Dtor             FUN_020b9e28
#define psz_free_node                   FUN_020ba940
#define SaveCardMgr_Ctor                FUN_020c45bc
#define SaveCardMgr_ReadSlotEx          FUN_020c48e8
#define SaveCardMgr_ReadSlot            FUN_020c4a0c
#define SaveCard_VerifyReady            FUN_020c4b78
#define SaveCard_ReadRaw                FUN_020c4bfc
#define SaveCard_WriteRaw               FUN_020c4ca4
#define SaveCard_CalcChecksum           FUN_020c4f10
#define SaveCardMgr_CloseDevice         FUN_020c4f98

extern void *FUN_020b9e28(void *node);
extern void FUN_020ba940(void *ptr);
extern void FUN_020c45bc(SaveCardManager *mgr, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern u32 FUN_020c48e8(SaveCardManager *mgr, u32 slot_idx, void *buf, u32 option);
extern u32 FUN_020c4a0c(SaveCardManager *mgr, u32 slot_idx, void *buf);
extern s32 FUN_020c4b78(void);
extern s32 FUN_020c4bfc(SaveCardManager *mgr, u32 card_offset, void *dst, u32 len);
extern s32 FUN_020c4ca4(SaveCardManager *mgr, u32 card_offset, const void *src, u32 len);
extern u32 FUN_020c4f10(SaveCardManager *mgr, const void *buf, u32 len);
extern void FUN_020c4f98(SaveCardManager *mgr);

/* Batch 11D Subsystem 5 functions */
#define TaggedName_InitEmpty            FUN_020c4434
#define TaggedName_InitAscii            FUN_020c4470
#define TaggedName_InitUtf16            FUN_020c44a8
#define TaggedName_Copy                 FUN_020c44e4
#define SaveCardMgr_CheckHeader         FUN_020c472c
#define SaveCardMgr_AppendSlotLayouts   FUN_020c4758
#define SaveCardMgr_Dtor                FUN_020c4794
#define SaveCardMgr_Delete              FUN_020c47bc
#define SaveCardMgr_CreateInstance      FUN_020c47ec
#define SaveCardMgr_DestroyInstance     FUN_020c4830
#define SaveCardMgr_IsAvailable         FUN_020c4848
#define SaveCard_ReadSlotGlobalEx       FUN_020c4870
#define SaveCardMgr_ResolveSlotPayload  FUN_020c4898
#define SaveCard_ReadSlotGlobal         FUN_020c49e8
#define SaveCard_WriteSlotGlobal        FUN_020c4a88
#define SaveCardMgr_WriteSlot           FUN_020c4aac
#define SaveCard_FormatHeaderGlobal     FUN_020c4b20
#define SaveCardMgr_FormatHeader        FUN_020c4b38
#define SaveCardMgr_ReadSlotHeader      FUN_020c4d50
#define SaveCardMgr_WriteSlotHeader     FUN_020c4d84
#define SaveCardMgr_GetSlotBounds       FUN_020c4e8c
#define SaveCard_GetSlotPayloadSize     FUN_020c4edc
#define SaveCardMgr_XorCryptBuffer      FUN_020c4f70
#define SaveCard_EraseHeaderGlobal      FUN_020c4fb8
#define SaveCardMgr_EraseSlotHeader     FUN_020c4fe4
#define StreamTask_Dtor                 FUN_020c5074
#define StreamTask_Delete               FUN_020c5094

extern TaggedNameRecord *FUN_020c4434(TaggedNameRecord *rec);
extern TaggedNameRecord *FUN_020c4470(TaggedNameRecord *rec, const char *text);
extern TaggedNameRecord *FUN_020c44a8(TaggedNameRecord *rec, const u16 *wide_text);
extern void FUN_020c44e4(TaggedNameRecord *dst, const TaggedNameRecord *src);
extern s32 FUN_020c472c(SaveCardManager *mgr, const SaveCardHeader *hdr);
extern void FUN_020c4758(SaveCardManager *mgr, const u32 *payload_sizes, s32 count, u32 *cursor_offset);
extern SaveCardManager *FUN_020c4794(SaveCardManager *mgr);
extern SaveCardManager *FUN_020c47bc(SaveCardManager *mgr);
extern s32 FUN_020c47ec(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5);
extern void FUN_020c4830(void);
extern s32 FUN_020c4848(void);
extern u32 FUN_020c4870(u32 slot_idx, void *buf, u32 option);
extern s32 FUN_020c4898(SaveCardManager *mgr, s32 slot_idx, u32 *out_offset, u32 *out_size);
extern u32 FUN_020c49e8(u32 slot_idx, void *buf);
extern u32 FUN_020c4a88(u32 slot_idx, void *buf);
extern s32 FUN_020c4aac(SaveCardManager *mgr, s32 slot_idx, u8 *buf);
extern u32 FUN_020c4b20(void);
extern s32 FUN_020c4b38(SaveCardManager *mgr);
extern s32 FUN_020c4d50(SaveCardManager *mgr, s32 slot_idx);
extern s32 FUN_020c4d84(SaveCardManager *mgr, s32 slot_idx, u32 checksum);
extern s32 FUN_020c4e8c(SaveCardManager *mgr, s32 slot_idx, u32 *out_offset, u32 *out_size);
extern u32 FUN_020c4edc(s32 slot_idx);
extern void FUN_020c4f70(SaveCardManager *mgr, const u8 *src, u8 *dst, u32 byte_count);
extern void FUN_020c4fb8(void);
extern s32 FUN_020c4fe4(SaveCardManager *mgr, s32 slot_idx);
extern StreamTaskNode *FUN_020c5074(StreamTaskNode *node);
extern StreamTaskNode *FUN_020c5094(StreamTaskNode *node);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ENGINE_V3_H */
