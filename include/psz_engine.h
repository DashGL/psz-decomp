/* Clean-room structs, constants, and symbol bridges for Phantasy Star Zero
 * core engine subsystems: Heap Allocator, AsyncTask / RingBuffer, Local
 * Wireless (WM), Pad & Touch Input, Fixed-Point Math, DWC Wi-Fi Session &
 * Roster, PRNG64, Audio Manager, ScreenFade, Str16 / TextLayer, VramNodePool,
 * and TaskSlot / SaveTask (0x020ba000..0x020c4f98).
 */
#ifndef PSZ_ENGINE_H
#define PSZ_ENGINE_H

#include <psz_core.h>

/* ---- Hardware MMIO registers (Nintendo DS public memory map) ---- */
#define REG_KEYINPUT                 (*(vu16 *)0x04000130)
#define REG_EXTKEYINPUT              (*(vu16 *)0x027FFFA8)
#define REG_MASTER_BRIGHT_MAIN_PTR   ((vu16 *)0x0400006C)
#define REG_MASTER_BRIGHT_SUB_PTR    ((vu16 *)0x0400106C)

/* ---- Codegen-neutral inline/macro helpers (keeps .c bodies E1/E2/E4-free) ---- */
#define PAD_KEY_MASK                 0x2fff
#define ENGINE_READ_HARDWARE_KEYS()  ((u16)(((REG_KEYINPUT | REG_EXTKEYINPUT) ^ PAD_KEY_MASK) & PAD_KEY_MASK))
#define ENGINE_FX_MUL_ROUND(a, b)    ((s32)(((s64)(a) * (s64)(b) + FX32_HALF) >> FX32_SHIFT))
#define ENGINE_FX_MUL_CALL(a, b)     ((fx32)((crt_mul64((s64)(a), (s64)(b)) + FX32_HALF) >> FX32_SHIFT))
#define ENGINE_S64_SQ(v)             ((s64)(v) * (s64)(v))
#define ENGINE_TO_U8(v)              ((u8)(v))
#define ENGINE_TO_U16(v)             ((u16)(v))
#define ENGINE_TO_U32(v)             ((u32)(v))
#define ENGINE_FLAG_BIT(expr)        ((expr) ? 1 : 0)
#define ENGINE_STR16_END(out, cap)   ((u32)(out) + ((cap) << 1) - 2)
#define ENGINE_STR16_LT(out, end)    ((u32)(out) < (end))
#define ENGINE_STR16_FULLWIDTH(ch)   ((u16)((ch) + STR16_FULLWIDTH_OFFSET))
#define ENGINE_VTABLE_PTR(sym)       ((void *)(sym))

/* ---- Domain constants ---- */
#define HEAP_DEFAULT_ALIGN           16

#define ASYNC_TASK_FLAG_ACTIVE       1u
#define RINGBUF_PKT_WORD_SIZE        4

#define WIRELESS_MEMBER_ID_COUNT     4
#define WIRELESS_PARENT_NONE         (-1)
#define WIRELESS_STATE_IDLE          0
#define WIRELESS_STATE_ERROR         1
#define WIRELESS_STATE_BUSY          2
#define WIRELESS_STATE_PARENT        3
#define WIRELESS_STATE_CHILD         4
#define WIRELESS_REQ_DISCONNECT      0
#define WIRELESS_REQ_PARENT          3
#define WIRELESS_REQ_CHILD           4

#define PAD_REPEAT_DELAY             10
#define PAD_REPEAT_RATE              3
#define PAD_BUTTON_COUNT             14

#define TRIG_ANGLE_SHIFT             4
#define TRIG_PAIR_STRIDE             2

#define WIFI_GAME_CODE_PSZ           0x4332344au
#define WIFI_PEER_MAX                4
#define WIFI_PACKET_MTU              1460
#define WIFI_PACKET_ALIGN            32
#define WIFI_STATE_DISCONNECTED      11
#define WIFI_STATE_MATCH_5           5
#define WIFI_STATE_MATCH_6           6
#define WIFI_STATE_MATCH_8           8
#define WIFI_STATE_MATCH_9           9
#define WIFI_HOST_IDX_NONE           (-1)
#define WIFI_FRIEND_KEY_COUNT        64

#define PRNG64_LCG_MULT              0x5d588b656c078965ULL
#define PRNG64_LCG_INC               0x269ec3ULL

#define AUDIO_HANDLE_INVALID         (~0u)
#define AUDIO_VOLUME_MIN             0
#define AUDIO_VOLUME_MAX             127
#define AUDIO_PLAYER_VAR_COUNT       16
#define AUDIO_TOTAL_VAR_COUNT        32

#define SCREEN_FADE_CHANNEL_COUNT    3
#define SCREEN_FADE_BRIGHT_MIN       (-16)
#define SCREEN_FADE_BRIGHT_MAX       16
#define SCREEN_FADE_MODE_BOTH        0
#define SCREEN_FADE_MODE_MAIN        1
#define SCREEN_FADE_MODE_SUB         2
#define SCREEN_FADE_STATE_IDLE       0
#define SCREEN_FADE_STATE_IN         1
#define SCREEN_FADE_STATE_OUT        2
#define SCREEN_FADE_COMPANION_WHITE  2

#define STR16_ASCII_APOSTROPHE       0x27
#define STR16_UNI_RSQUO              0x2019
#define STR16_ASCII_QUOTE            0x22
#define STR16_UNI_RDQUO              0x201d
#define STR16_ASCII_PRINT_MIN        0x21
#define STR16_ASCII_PRINT_MAX        0x7e
#define STR16_UNI_OVERLINE           0x203e
#define STR16_FULLWIDTH_OFFSET       0xfee0
#define TEXT_CTRL_END                1
#define TEXT_CTRL_MODE_NARROW        1
#define TEXT_HEADER_SKIP             2

#define VRAM_BANK_COUNT              3
#define VRAM_SLOTS_PER_BANK          8
#define VRAM_NODE_CAT_TRANSIENT      1
#define VRAM_NODE_CAT_FREE           3

#define TASK_REC_HEADER_BYTES        2
#define TASK_REC_BODY_BYTES          14
#define TASK_REC_BODY_HALFWORDS      7
#define TASK_REC_BODY_LAST_IDX       6
#define SAVETASK_ERR_UNAVAILABLE     105

#ifdef __cplusplus
/* ---- C++ helper layouts for //cpp twins ---- */
struct AsyncTaskNodeCpp {
    s32 header;                      /* +0x00 */
    u32 flags;                       /* +0x04: bit 0 = active */
    s32 _pad08[4];                   /* +0x08..+0x17 */
    AsyncTaskNodeCpp *next;          /* +0x18 */
};

struct WifiPeerQueueCpp {
    virtual ~WifiPeerQueueCpp();
};

struct WifiSessionCpp {
    u8 _pad00[0x20];                 /* +0x00..+0x1f */
    WifiPeerQueueCpp *peer_queues[4]; /* +0x20..+0x2f */
    u8 _pad30[0x08];                 /* +0x30..+0x37 */
    void *peer_bufs[4];              /* +0x38..+0x47 */
};
#endif

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Heap Allocator structs ---- */
typedef struct HeapManager {
    u32 primary_slot;                /* +0x00 */
    u32 secondary_heap;              /* +0x04 */
    s32 total_size;                  /* +0x08 */
    u32 primary_heap;                /* +0x0c */
} HeapManager;

/* ---- AsyncTask / FileLoader / RingBuffer structs ---- */
typedef struct AsyncTaskRecord {
    u32 _pad00[3];                   /* +0x00..+0x0b */
    u32 task_id;                     /* +0x0c */
} AsyncTaskRecord;

typedef struct AsyncTaskMgrGlobals {
    void *instance;                  /* +0x00 */
    s32 pending_count;               /* +0x04 */
} AsyncTaskMgrGlobals;

typedef struct RingBuffer {
    u32 _pad00;                      /* +0x00 */
    u8 *data;                        /* +0x04 */
    s32 capacity;                    /* +0x08 */
    s32 read_pos;                    /* +0x0c */
    s32 write_pos;                   /* +0x10 */
    s32 mark_pos;                    /* +0x14 */
} RingBuffer;

/* ---- Local Wireless / WM structs ---- */
typedef struct WirelessMemberPacket {
    u8 hdr[4];                       /* +0x00..+0x03 */
    s8 member_ids[4];                /* +0x04..+0x07 */
} WirelessMemberPacket;

typedef struct WirelessMemberList {
    u8 _pad00[0x0c];                 /* +0x00..+0x0b */
    s8 member_ids[4];                /* +0x0c..+0x0f */
} WirelessMemberList;

typedef void (*NetTransportDispatchFn)(void *self, void *packet);

typedef struct NetTransportVtable {
    void *_slots00[4];               /* +0x00..+0x0f */
    NetTransportDispatchFn dispatch_packet; /* [4] +0x10 */
} NetTransportVtable;

typedef struct NetTransportObj {
    NetTransportVtable *vtable;      /* +0x00 */
} NetTransportObj;

typedef struct WirelessManager {
    u16 _pad00[2];                   /* +0x00..+0x03 */
    u16 local_aid;                   /* +0x04 */
    u16 _pad06;                      /* +0x06 */
    u32 _pad08[17];                  /* +0x08..+0x4b */
    s32 target_mode;                 /* +0x4c (word 19) */
    s32 current_mode;                /* +0x50 (word 20) */
    u32 _pad54[2];                   /* +0x54..+0x5b */
    s32 parent_count;                /* +0x5c (word 23) */
} WirelessManager;

/* ---- Input: Pad & Touch structs ---- */
typedef struct PadState {
    u16 held_now;                    /* +0x00 */
    u16 repeat_delay;                /* +0x02 */
    u16 repeat_rate;                 /* +0x04 */
    u16 held;                        /* +0x06 */
    u16 triggered;                   /* +0x08 */
    u16 repeated;                    /* +0x0a */
    u16 released;                    /* +0x0c */
    u16 _pad0e;                      /* +0x0e */
    s32 locked;                      /* +0x10 */
} PadState;

typedef struct TouchState {
    u32 _pad00;                      /* +0x00 */
    u32 held;                        /* +0x04 */
    u32 released;                    /* +0x08 */
    u32 triggered;                   /* +0x0c */
    u16 x;                           /* +0x10 */
    u16 y;                           /* +0x12 */
} TouchState;

/* ---- Fixed-Point Math structs ---- */
typedef struct Vec2Fx32 {
    fx32 x;                          /* +0x00 */
    fx32 y;                          /* +0x04 */
} Vec2Fx32;

/* ---- NetSession / CommandStream / DWC Wi-Fi structs ---- */
typedef void (*CommandStreamCallbackFn)(u8 *input);

typedef struct CommandStream {
    u8 _pad00[8];                    /* +0x00..+0x07 */
    CommandStreamCallbackFn callback; /* +0x08 */
    u8 _pad0c[12];                   /* +0x0c..+0x17 */
    u8 *cursor;                      /* +0x18 */
} CommandStream;

typedef void (*NetSessionPollFn)(void *self);
typedef void (*NetSessionSendFastFn)(void *self, void *packet);

typedef struct NetSessionVtable {
    void *_slots00[3];               /* +0x00..+0x0b */
    NetSessionPollFn poll;           /* [3] +0x0c */
    void *_slot04;                   /* [4] +0x10 */
    NetSessionSendFastFn send_fast;  /* [5] +0x14 */
} NetSessionVtable;

typedef struct NetSessionObj {
    NetSessionVtable *vtable;        /* +0x00 */
} NetSessionObj;

typedef struct WifiSession {
    u8 _pad00[0x1c];                 /* +0x00..+0x1b */
    s8 state;                        /* +0x1c */
    u8 _pad1d[3];                    /* +0x1d..+0x1f */
    RingBuffer *peer_queues[4];      /* +0x20..+0x2f */
    u8 _pad30[8];                    /* +0x30..+0x37 */
    void *peer_bufs[4];              /* +0x38..+0x47 */
    u8 _pad48[0xed1];                /* +0x48..+0xf18 */
    s8 local_slot;                   /* +0xf19 (3865) */
    s8 host_slot;                    /* +0xf1a (3866) */
} WifiSession;

typedef struct WifiStateTracker {
    s8 current;                      /* +0x00 */
    s8 previous;                     /* +0x01 */
} WifiStateTracker;

typedef struct DwcFriendKey {
    u8 bytes[12];                    /* +0x00..+0x0b */
} DwcFriendKey;

/* ---- PRNG64 & Audio Manager structs ---- */
typedef struct Prng64State {
    u64 state;                       /* +0x00 */
    u64 multiplier;                  /* +0x08 */
    u64 increment;                   /* +0x10 */
} Prng64State;

typedef struct SoundHandle {
    u32 id;                          /* +0x00 */
    u32 flags;                       /* +0x04 */
    u32 aux_val;                     /* +0x08 */
} SoundHandle;

typedef struct AudioManager {
    u32 _pad00[2];                   /* +0x00..+0x07 */
    void *bgm_handle;                /* +0x08 (word 2) */
    u32 _pad0c[2];                   /* +0x0c..+0x13 */
    void **se_handles;               /* +0x14 (+20) */
    u8 _pad18[0xa0];                 /* +0x18..+0xb7 */
    u8 player_ctx[0x48];             /* +0xb8..+0xff */
    u32 master_volume;               /* +0x100 (word 64) */
    u32 target_volume;               /* +0x104 */
    s32 volume_offset;               /* +0x108 (word 66) */
    u32 output_mode;                 /* +0x10c (word 67) */
} AudioManager;

/* ---- Str16 / TextLayer / VramNodePool / TaskSlot / SaveTask structs ---- */
typedef struct TextLayer {
    u8 _pad00[28];                   /* +0x00..+0x1b */
    u8 canvas[16];                   /* +0x1c..+0x2b */
    s32 origin_x;                    /* +0x2c (+44) */
    s32 origin_y;                    /* +0x30 (+48) */
    u32 _pad34;                      /* +0x34 (+52) */
    u32 style_flags;                 /* +0x38 (+56) */
} TextLayer;

typedef struct TextCanvas {
    void *vtable;                    /* +0x00 */
    u32 field_04;                    /* +0x04 */
    u32 field_08;                    /* +0x08 */
    u32 field_0c;                    /* +0x0c */
} TextCanvas;

typedef struct VramNode {
    u32 prev;                        /* +0x00 */
    u32 next;                        /* +0x04 */
    u32 data_ptr;                    /* +0x08 */
    u32 byte_size;                   /* +0x0c */
    u32 offset;                      /* +0x10 */
    u32 tag;                         /* +0x14 */
    u32 status;                      /* +0x18 */
    u32 category;                    /* +0x1c */
} VramNode;

typedef struct VramNodePool {
    void *bank_heads[VRAM_BANK_COUNT]; /* +0x00..+0x0b */
    VramNode banks[VRAM_BANK_COUNT][VRAM_SLOTS_PER_BANK]; /* +0x0c..+0x30b */
} VramNodePool;

typedef struct TaskSlotRecord {
    s8 header[TASK_REC_HEADER_BYTES];          /* +0x00..+0x01 */
    u16 entries[TASK_REC_BODY_HALFWORDS];      /* +0x02..+0x0f */
} TaskSlotRecord;

typedef struct SaveTaskContext {
    u32 _pad00[9];                   /* +0x00..+0x23 */
    u32 error_code;                  /* +0x24 (word 9) */
    u32 _pad28[2];                   /* +0x28..+0x2f */
    u32 result_code;                 /* +0x30 (word 12) */
    u8 _pad34[0x420];                /* +0x34..+0x453 */
    void *work_buf;                  /* +0x454 */
    u32 work_buf_size;               /* +0x458 */
} SaveTaskContext;

/* ---- Global symbol bridges (exact twin relocation symbol names preserved) ---- */
#define g_HeapMgr_DAT                DAT_0211b28c
#define g_HeapMgr_D                  D_0211b28c
#define g_HeapBaseAddr               D_020fc8d8

#define g_AsyncTaskMgr               DAT_0211b280
#define g_AsyncTaskMgrGlobals        G_0211B280
#define g_FileLoaderLastSize         DAT_0211b288

#define g_WirelessMgr_DAT            DAT_0211b2c0
#define g_WirelessMgr_D              D_0211b2c0
#define g_WirelessMgr_G              G_0211B2C0
#define g_WirelessParentList         D_0211b320
#define g_WirelessSelectedParent     DAT_020fc950

#define g_PadState_DAT               DAT_0211b330
#define g_PadState_D                 D_0211b330
#define g_PadState_G                 G_0211B330
#define g_PadState_Data              data_0211b330
#define g_PadRepeatTimers            DAT_0211b344

#define g_TouchState_DAT             DAT_0211b360
#define g_TouchState_D               D_0211b360
#define g_TouchState_G               G_0211B360

#define g_TrigSinCosLut              UNK_020ed83c

#define g_NetSession_DAT             DAT_0211b3b8
#define g_NetSession_UNK             UNK_0211b3b8

#define g_WifiFriendKeys             G_0211B444
#define g_WifiUserData               DAT_0211b404

#define g_Prng64State                DAT_0211c844
#define g_AudioMgr                   DAT_0211c85c

#define g_ScreenFadeStates_D         D_0211c8e4
#define g_ScreenFadeStates_Data      data_0211c8e4
#define g_ScreenFadeCompanion        data_020fcb14

#define g_TextWidenBuf               DAT_0211ccd0
#define g_TextWidenBufEnd            DAT_0211cece
#define g_TextCanvasVtable           DAT_020fcb44
#define g_VramNodePool               DAT_0211ced0
#define g_SaveTaskCtx                DAT_0211ceec

/* ---- Global extern declarations ---- */
extern HeapManager DAT_0211b28c;
extern HeapManager D_0211b28c;
extern s32 D_020fc8d8;

extern void *DAT_0211b280;
extern AsyncTaskMgrGlobals G_0211B280;
extern s32 DAT_0211b288;

extern WirelessManager DAT_0211b2c0;
extern WirelessManager D_0211b2c0;
extern WirelessManager G_0211B2C0;
extern void *D_0211b320[];
extern s32 DAT_020fc950;

extern PadState DAT_0211b330;
extern PadState D_0211b330;
extern PadState G_0211B330;
extern PadState data_0211b330;
extern u16 DAT_0211b344[PAD_BUTTON_COUNT];

extern TouchState DAT_0211b360;
extern TouchState D_0211b360;
extern TouchState G_0211B360;

extern s16 UNK_020ed83c[];

extern NetSessionObj *DAT_0211b3b8;
extern NetSessionObj *UNK_0211b3b8;

extern DwcFriendKey G_0211B444[WIFI_FRIEND_KEY_COUNT];
extern s32 DAT_0211b404;

extern Prng64State DAT_0211c844;
extern AudioManager *DAT_0211c85c;

extern u32 D_0211c8e4[SCREEN_FADE_CHANNEL_COUNT];
extern u32 data_0211c8e4[SCREEN_FADE_CHANNEL_COUNT];
extern u32 data_020fcb14[SCREEN_FADE_CHANNEL_COUNT];

extern s16 DAT_0211ccd0[];
extern s16 DAT_0211cece[];
extern u8 DAT_020fcb44[];
extern void *DAT_0211ced0;
extern SaveTaskContext *DAT_0211ceec;

/* ---- Function symbol bridges (Batch 7C: 100 functions) ---- */

/* Heap Allocator (8) — psz_free (FUN_020ba84c) already bridged in psz_core.h */
#define HeapMgr_ClearPrimary         FUN_020ba7e8
#define HeapMgr_FreeSecondary        FUN_020ba870
#define psz_new_array                FUN_020ba8a0
#define psz_delete_buf               FUN_020ba8b4
#define psz_alloc_array_aligned      FUN_020ba8bc
#define HeapMgr_GetMemoryStats       FUN_020ba8cc
#define HeapMgr_ReleaseSecondary     FUN_020ba940

/* AsyncTask / FileLoader / RingBuffer (10) */
#define AsyncTaskList_IsAllIdle      FUN_020ba000
#define AsyncTask_MatchesId          FUN_020ba028
#define AsyncTaskMgr_GetInstance     FUN_020ba0bc
#define AsyncTaskMgr_Update          FUN_020ba258
#define AsyncTaskMgr_GetPendingCount FUN_020ba4cc
#define FileLoader_GetLastSize       FUN_020ba50c
#define RingBuf_GetUsedBytes         FUN_020baa40
#define RingBuf_PopPackets           FUN_020baab4
#define RingBuf_RollbackRead         FUN_020bab04
#define RingBuf_ResetPositions       FUN_020bab74

/* Local Wireless / WM Transport (10) */
#define Wireless_CopyMemberIds       FUN_020bb098
#define NetTransport_DispatchPacket  FUN_020bb0b0
#define Wireless_GetParentCount      FUN_020bb0bc
#define Wireless_GetParentInfo       FUN_020bb0c8
#define Wireless_ConnectToParent     FUN_020bb0ec
#define Wireless_RequestParentMode   FUN_020bb240
#define Wireless_RequestChildMode    FUN_020bb288
#define Wireless_RequestDisconnect   FUN_020bb2d0
#define Wireless_GetMode             FUN_020bb30c
#define Wireless_GetLocalAid         FUN_020bb318

/* Input: Pad & Touch Panel (13) */
#define Pad_Init                     FUN_020bbe44
#define Pad_ReadHardwareKeys         FUN_020bbe80
#define Pad_GetRepeatMask            FUN_020bbf54
#define Pad_GetHeldMask              FUN_020bbf60
#define Pad_IsRepeatPressed          FUN_020bbf6c
#define Pad_IsTriggered              FUN_020bbf80
#define Pad_IsHeld                   FUN_020bbf94
#define Touch_GetTriggeredPos        FUN_020bc204
#define Touch_HitTestTriggered       FUN_020bc220
#define Touch_GetReleasedPos         FUN_020bc244
#define Touch_IsReleased             FUN_020bc260
#define Touch_GetHeldPos             FUN_020bc26c
#define Touch_IsHeld                 FUN_020bc288

/* Fixed-Point Math (9) */
#define Math_RotateVecY              FUN_020bbfbc
#define VecFx32_Lerp                 FUN_020bc078
#define Fx32_MulInPlace              FUN_020bc5e8
#define Fx32_DivPtr                  FUN_020bc610
#define Fx32_ToIntFloor              FUN_020bc620
#define Fx32_SqrtPtr                 FUN_020bc628
#define Fx32_InvSqrtPtr              FUN_020bc638
#define Fx32_InvPtr                  FUN_020bc648
#define Vec2Fx32_Mag                 FUN_020bc674

/* Wi-Fi / DWC Session & Roster (16) */
#define NetSession_ClearGlobal       FUN_020bcdf4
#define NetSession_Dtor              FUN_020bce18
#define CommandStream_Dispatch       FUN_020bce24
#define NetSession_SendPacketFast    FUN_020bce50
#define NetSession_Poll              FUN_020bce64
#define Wifi_GetGameCode             FUN_020bceac
#define WifiSession_ReleaseAllPeers  FUN_020bd198
#define WifiSession_ReleasePeerSlot  FUN_020bd1b0
#define WifiSession_FlushPeerQueues  FUN_020bd3dc
#define WifiSession_Disconnect       FUN_020bd430
#define WifiSession_CancelMatch      FUN_020bdc90
#define WifiState_Transition         FUN_020be2f4
#define WifiSession_ResetHostIndices FUN_020be3e0
#define WifiSession_InvalidateHostIndices FUN_020be3f0
#define WifiRoster_ClearAllFriendKeys FUN_020c0bc4
#define WifiRoster_EnsureUserData    FUN_020c0be4

/* PRNG64 & Audio Manager (14) */
#define Prng64_SeedGlobal            FUN_020c1450
#define Prng64_Init                  FUN_020c1478
#define Prng64_Reset                 FUN_020c14b8
#define SoundHandle_Init             FUN_020c14e0
#define AudioMgr_Update              FUN_020c1654
#define AudioMgr_GetBgmStatus        FUN_020c1814
#define AudioMgr_GetBgmTick          FUN_020c1828
#define AudioMgr_SetTrackParam       FUN_020c1a78
#define AudioMgr_SetOutputMode       FUN_020c1b6c
#define AudioMgr_GetMasterVolume     FUN_020c1ba4
#define AudioMgr_FadeMasterVolume    FUN_020c1bb4
#define AudioMgr_ClampVolumeOffset   FUN_020c1e44
#define AudioMgr_SetSoundVarA        FUN_020c1e90
#define AudioMgr_SetSoundVarB        FUN_020c1ec4

/* ScreenFade / Str16 / TextLayer / VramNodePool / TaskSlot / SaveTask (20) */
#define ScreenFade_Init              FUN_020c2d5c
#define ScreenFade_IsChannelIdle     FUN_020c2e14
#define ScreenFade_IsAnyActive       FUN_020c2e38
#define ScreenFade_Update            FUN_020c2e5c
#define ScreenFade_SetBrightness     FUN_020c3018
#define ScreenFade_SnapToWhite       FUN_020c3064
#define Str16_ToFullWidth            FUN_020c36e4
#define TextLayer_DrawControlStr     FUN_020c3788
#define TextLayer_DispatchStr        FUN_020c38a0
#define TextCanvas_Init              FUN_020c3924
#define VramNodePool_GetInstance     FUN_020c3a1c
#define VramNode_Zero                FUN_020c3a70
#define VramNode_Reset               FUN_020c3a84
#define VramNodePool_FreeTransient   FUN_020c3be0
#define TaskSlot_ClearRecord         FUN_020c4560
#define TaskSlot_IsRecordEmpty       FUN_020c4578
#define SaveTask_Notify              FUN_020c4dc0
#define SaveTask_GetResultCode       FUN_020c4eb4
#define SaveTask_GetErrorCode        FUN_020c4ec8
#define SaveTask_FreeWorkBuf         FUN_020c4f98

/* ---- External engine / SDK callee bridges ---- */
#define crt_mul64                    FUN_0200a380
#define NNS_Snd_SetOutputMode        FUN_0200d75c
#define NNS_Snd_FadeVolume           FUN_0200d800
#define NNS_Snd_SetPlayerVarA        FUN_0200d8dc
#define NNS_Snd_SetGlobalVarA        FUN_0200d928
#define NNS_Snd_SetPlayerVarB        FUN_0200d940
#define NNS_Snd_SetGlobalVarB        FUN_0200d968
#define NNS_Snd_GetHandleTick        FUN_0200f1f4
#define NNS_Snd_GetHandleStatus      FUN_0200f314
#define NNS_Snd_SetTrackParam        FUN_0200f3c0
#define NNS_FndFreeToExpHeap         FUN_020121dc
#define NNS_FndGetTotalFreeSize      FUN_02012218
#define NNS_FndGetAllocatableSize    FUN_02012240
#define GXx_SetMasterBrightness      FUN_0205cf10
#define VecFx32_Scale                FUN_02083d30
#define AsyncTaskMgr_Tick            FUN_020b9ebc
#define RingBuf_ReadRaw              FUN_020baa54
#define Wireless_StartEnable         FUN_020bba64
#define Wireless_StepStateMachine    FUN_020bbb18
#define Wireless_StartConnect        FUN_020bbbc4
#define Touch_HitTestRect            FUN_020bc2ac
#define WifiSession_CleanupPeers     FUN_020bdcc0
#define AudioMgr_Tick                FUN_020c1668
#define AudioMgr_ApplyOutputMode     FUN_020c1e64
#define AudioMgr_SelectTrack         FUN_020c1f10
#define ScreenFade_StepIn            FUN_020c2ec8
#define ScreenFade_StepOut           FUN_020c2f30
#define TextLayer_DrawWstr           FUN_020c37e0
#define TextLayer_DrawWideStr        FUN_020c3864
#define SaveTask_DispatchEvent       FUN_020c4dd8
#define DWC_ClearFriendKey           FUN_020dd31c
#define DWC_CreateUserData           FUN_020dd6e0
#define DWC_CheckUserData            FUN_020dd6e8
#define DWC_CheckHasProfile          FUN_020dd7e4
#define DWC_CloseAllConnections      FUN_020e0df4
#define DWC_CancelMatching           FUN_020e34fc
#define DWC_SendReliable             FUN_020e981c

/* ---- Function prototypes ---- */
extern s64 FUN_0200a380(s64 a, s64 b);
extern void FUN_0200d75c(u32 mode);
extern void FUN_0200d800(void *player_ctx, u32 value, u32 frames);
extern s32 FUN_0200d8dc(void *player_ctx, s32 index, u32 value);
extern s32 FUN_0200d928(s32 index, u32 value);
extern s32 FUN_0200d940(void *player_ctx, s32 index, u32 value);
extern s32 FUN_0200d968(s32 index, u32 value);
extern u32 FUN_0200f1f4(void *handle);
extern s32 FUN_0200f314(void *handle);
extern s32 FUN_0200f3c0(u32 param, void *handle);
extern u32 FUN_020121dc(u32 heap, void *ptr);
extern s32 FUN_02012218(u32 heap);
extern s32 FUN_02012240(u32 heap, s32 align);

extern void FUN_0205cf10(vu16 *reg, s32 brightness);
extern void FUN_02083d30(VecFx32 *out, fx32 *scale, VecFx32 *src);
extern void FUN_020b9ebc(void *mgr);
extern void FUN_020ba870(void *ptr);
extern void *FUN_020ba8a0(u32 size);
extern void FUN_020ba8b4(void *ptr);
extern void *FUN_020ba8bc(u32 size, s32 align);
extern s32 FUN_020baa40(RingBuffer *rb);
extern s32 FUN_020baa54(RingBuffer *rb, void *dst, s32 len);
extern s32 FUN_020baab4(RingBuffer *rb, void *dst, s32 max_len);
extern void FUN_020bab04(RingBuffer *rb);
extern void *FUN_020bb0c8(s32 index);
extern void FUN_020bba64(void);
extern void FUN_020bbb18(void);
extern s32 FUN_020bbbc4(void);
extern u16 FUN_020bbe80(void);
extern s32 FUN_020bc2ac(void *rect);
extern u32 FUN_020bceac(void);
#ifdef __cplusplus
extern void FUN_020bd1b0(WifiSessionCpp *session, s32 slot);
#else
extern void FUN_020bd1b0(WifiSession *session, s32 slot);
#endif
extern void FUN_020bdcc0(WifiSession *session);
extern void FUN_020c1668(AudioManager *mgr);
extern void FUN_020c1e64(AudioManager *mgr);
extern void FUN_020c1f10(s32 index);
extern void FUN_020c2ec8(s32 channel);
extern void FUN_020c2f30(s32 channel);
extern s32 FUN_020c3018(s32 screen, s32 amount);
extern void FUN_020c3788(TextLayer *layer, const s8 *text, s32 x, s32 y, u32 color);
extern void FUN_020c37e0(void *canvas, s32 x, s32 y, u32 color, u32 style, s16 *wbuf);
extern void FUN_020c3864(TextLayer *layer, const s8 *text, s32 x, s32 y, u32 color);
extern void FUN_020c3a84(VramNode *node);
extern void FUN_020c4dd8(SaveTaskContext *ctx, u32 event_arg);
extern void FUN_020dd31c(DwcFriendKey *key);
extern void FUN_020dd6e0(void *user_data, u32 game_code);
extern s32 FUN_020dd6e8(void *user_data);
extern void FUN_020dd7e4(void *user_data);
extern void FUN_020e0df4(void);
extern void FUN_020e34fc(void);
extern s32 FUN_020e981c(u8 aid, void *buf, s32 len);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_ENGINE_H */
