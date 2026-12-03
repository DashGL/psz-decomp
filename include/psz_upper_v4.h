/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 17D readable layer (0x020e0104..0x020eb90c):
 *   - DWC NetCheck / Error / Memory / Inet / Common (0x020e0104..0x020e0c38)
 *   - DWC Main / Connection / AID Table (0x020e13ac..0x020e1758)
 *   - DWC Login & Friend Management (0x020e1a08..0x020e2f04)
 *   - DWC Matchmaking & Option Keys (0x020e34e0..0x020e8574)
 *   - DWC Transport & NVRAM / Net Utilities (0x020e91b4..0x020eacb4)
 *   - ARM9 C++ Static Initializer Thunks (0x020eb2e0..0x020eb90c)
 */
#ifndef PSZ_UPPER_V4_H
#define PSZ_UPPER_V4_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER4_TO_U8(val)               ((u8)(val))
#define UPPER4_TO_S32(val)              ((s32)(val))
#define UPPER4_TO_U32(val)              ((u32)(val))
#define UPPER4_CPU_CLEAR32(val, dst, sz) \
    MI_CpuFill32((void *)(u32)(val), (u32)(dst), (sz))
#define UPPER4_SET_U64_WORDS(words, val) (*(u64 *)(words) = (val))
#define UPPER4_DWC_MAIN_RELOAD()        ((volatile DwcMainWork *)DAT_0211dcbc.ctrl)
#define UPPER4_AID_LIST_PTR(work)       ((void *)(work)->aid_list)
#define UPPER4_PAIR64_WORDS(pair)       ((u32 *)&(pair))

/* ---- Constants ---- */
#define DWC_ERROR_FATAL                 9u
#define DWC_ERR_SOCKET_FATAL            (-97003)
#define DWC_MEM_HEADER_SIZE             32u
#define DWC_MEM_DEFAULT_ALIGN           32
#define DWC_MEM_TYPE_DEFAULT            5
#define DWC_MEM_TYPE_MATCH_OPT          4
#define DWC_INET_INIT_KIND_DEFAULT      3u
#define DWC_INET_INIT_FLAG_DEFAULT      1u
#define DWC_INET_SSL_PRIORITY_DEFAULT   20u
#define DWC_INET_STATE_FATAL            6u
#define DWC_AUTH_SERVER_TEST            0
#define DWC_AUTH_SERVER_DEV             1
#define DWC_AUTH_SERVER_RELEASE         2
#define DWC_COMMON_KV_BUF_SIZE          4096u
#define DWC_CONN_MAX_SLOTS              32
#define DWC_CONN_TABLE_BYTES            128u
#define DWC_CONN_INFO_TABLE_BYTES       256u
#define DWC_GP_ERR_IGNORED_A            0x603
#define DWC_GP_ERR_IGNORED_B            0x901
#define DWC_GP_ERR_IGNORED_C            0xb01
#define DWC_LOGIN_STATE_AUTH            1u
#define DWC_LOGIN_STATE_LOGGED_IN       5u
#define DWC_LOGIN_AUTH_MODE_DEFAULT     2
#define DWC_FRIEND_STATE_COMPLETE       2
#define DWC_FRIEND_RECORD_BYTES         12u
#define DWC_MATCH_MODE_SERVER_A         2u
#define DWC_MATCH_MODE_SERVER_B         3u
#define DWC_MATCH_STATE_CLOSING         2u
#define DWC_MATCH_STATE_ABORTING        3u
#define DWC_MATCH_CLOSE_STATE_ACTIVE    2u
#define DWC_MATCH_NEW_CLIENT_NONE       0xffu
#define DWC_MATCH_FILTER_BUF_SIZE       0x100u
#define DWC_MATCH_PROTO_VERSION         3
#define DWC_MATCH_OPT_KEY_COUNT         154
#define DWC_MATCH_OPT_KEY_BASE_ID       100u
#define DWC_MATCH_OPT_TABLE_BYTES       0x738u
#define DWC_TRANSPORT_SEND_QUOTA_BYTES  0x6000
#define DWC_TRANSPORT_RECV_READY        1u
#define DWC_TRANSPORT_RECV_BUSY         2u
#define DWC_TRANSPORT_CTRL_BYTES        0x614u
#define DWC_TRANSPORT_SPLIT_MAX         0x5b9u
#define DWC_TRANSPORT_HDR_MAGIC_LEN     2u
#define DWC_TRANSPORT_HDR_SHORT_LEN     8
#define DWC_TRANSPORT_HDR_LONG_LEN      12
#define DWC_TRANSPORT_FREE_SPACE_PAD    519u
#define DWC_NVRAM_HEADER_OFFSET         32u
#define DWC_NVRAM_HEADER_SIZE           32u
#define DWC_NVRAM_PRIMARY_SIZE          768u
#define DWC_NVRAM_EXTENDED_SIZE         1024u
#define DWC_NVRAM_CONFIG_BIAS           1024u
#define DWC_NET_LOOPBACK_OCTET          127u
#define DWC_NET_UNICAST_MIN_OCTET       1u
#define DWC_NET_UNICAST_MAX_OCTET       223u
#define DWC_NET_BUF32_LEN               32
#define DWC_NET_IPV4_OCTETS             4
#define DWC_NET_BITS_PER_BYTE           8
#define DWC_NET_MASK_ALL_ONES           0xffffffffu
#define STATIC_SAVE_SLOT_INIT_ID        114u
#define STATIC_FX_VAL_2048              2048u
#define STATIC_FX_VAL_4096              4096
#define STATIC_FX_VAL_NEG_4096          (-4096)
#define STATIC_FX_VAL_6144              6144u
#define STATIC_FX_VAL_8192              8192u
#define STATIC_FX_VAL_NEG_8192          (-8192)
#define STATIC_FX_VAL_12288             12288u
#define STATIC_FX_VAL_16384             16384u
#define STATIC_FX_VAL_49152             49152u
#define STATIC_FX_VAL_122880            122880u
#define STATIC_FX_VAL_131072            131072u
#define STATIC_ACTION_TAG_PARAM         0x2333u
#define STATIC_FX_DIV_NUMER_A           0xb4000
#define STATIC_FX_DIV_NUMER_B           0x87000
#define STATIC_FX_DIV_DENOM             0x2000
#define STATIC_QUEST_ARRAY_STRIDE       4u
#define STATIC_QUEST_ARRAY_COUNT        4u
#define STATIC_ZONE_ARRAY_STRIDE        50u
#define STATIC_ZONE_ARRAY_COUNT         40u

/* ---- Shared struct layouts ---- */

typedef struct DwcNetcheckWork {
    u8 _pad0000[0x1000];                /* +0x0000..+0x0fff */
    u32 result;                         /* +0x1000 */
    u8 _pad1004[0x1d8];                 /* +0x1004..+0x11db */
    u8 mutex[0x18];                     /* +0x11dc */
} DwcNetcheckWork;

typedef struct DwcErrorState {
    u32 err_type;                       /* +0x00 */
    s32 err_code;                       /* +0x04 */
} DwcErrorState;

typedef struct DwcMemBlockHeader {
    u32 magic;                          /* +0x00 ('DWCM') */
    u32 size;                           /* +0x04 */
    u32 reserved[6];                    /* +0x08..+0x1f */
} DwcMemBlockHeader;

typedef struct DwcMemFuncs {
    void (*release)(s32 alloc_type, void *ptr, u32 size);             /* +0x00 */
    void *(*allocate)(s32 alloc_type, u32 size, s32 alignment);       /* +0x04 */
} DwcMemFuncs;

typedef struct DwcInetWork {
    u16 _pad00[2];                      /* +0x00..+0x03 */
    u16 state;                          /* +0x04 */
} DwcInetWork;

typedef struct DwcInetGlobals {
    void *reserved;                     /* +0x00 */
    DwcInetWork *ctrl;                  /* +0x04 */
} DwcInetGlobals;

typedef struct DwcConnInfo {
    u8 index;                           /* +0x00 */
    u8 aid;                             /* +0x01 */
} DwcConnInfo;

typedef struct DwcMainWork {
    u32 gt2_socket;                     /* +0x000 */
    u32 _pad004[8];                     /* +0x004..+0x023 */
    u32 state;                          /* +0x024 */
    u32 prev_state;                     /* +0x028 */
    u8 own_aid;                         /* +0x02c */
    u8 _pad02d[0x63];                   /* +0x02d..+0x08f */
    u32 close_cb;                       /* +0x090 */
    u32 close_param;                    /* +0x094 */
    u8 _pad098[0x2f5];                  /* +0x098..+0x38c */
    volatile u8 match_mode;             /* +0x38d */
    u8 _pad38e[0x2ba];                  /* +0x38e..+0x647 */
    u8 aid_list[0x20];                  /* +0x648..+0x667 */
    u32 aid_bitmap;                     /* +0x668 */
} DwcMainWork;

typedef struct DwcMainGlobals {
    DwcMainWork *ctrl;                  /* +0x00 (0x0211dcbc) */
    s32 last_sock_err;                  /* +0x04 (0x0211dcc0) */
} DwcMainGlobals;

typedef struct DwcGpErrorArg {
    s32 result;                         /* +0x00 */
    s32 err_code;                       /* +0x04 */
} DwcGpErrorArg;

typedef struct DwcLoginWork {
    u32 _pad00;                         /* +0x00 */
    u32 state;                          /* +0x04 */
    u32 _pad08[3];                      /* +0x08..+0x13 */
    void (*login_cb)(s32 err_type, s32 profile_id, void *param); /* +0x14 */
    void *login_param;                  /* +0x18 */
    u32 user_data;                      /* +0x1c */
    u32 _pad20[4];                      /* +0x20..+0x2f */
    u32 step;                           /* +0x30 */
} DwcLoginWork;

typedef struct DwcLoginGlobals {
    void *reserved;                     /* +0x00 */
    DwcLoginWork *ctrl;                 /* +0x04 */
} DwcLoginGlobals;

typedef struct DwcFriendData {
    u8 raw[12];                         /* +0x00..+0x0b */
} DwcFriendData;

typedef struct DwcFriendWork {
    s32 state;                          /* +0x00 */
    void *gp_conn;                      /* +0x04 */
    s32 sync_flag;                      /* +0x08 */
    u32 sync_tick_words[2];             /* +0x0c..+0x13 */
    u32 _pad14;                         /* +0x14 */
    DwcFriendData *friend_list;         /* +0x18 */
    u8 _pad1c;                          /* +0x1c */
    u8 update_result;                   /* +0x1d */
    u8 buddy_state;                     /* +0x1e */
    u8 update_flag;                     /* +0x1f */
    u8 _pad20[0x0c];                    /* +0x20..+0x2b */
    void (*update_cb)(s32 err, u8 result, void *param);          /* +0x2c */
    void *update_param;                 /* +0x30 */
    u32 _pad34[2];                      /* +0x34..+0x3b */
    void (*delete_cb)(s32 index, s32 reason, void *param);       /* +0x3c */
    void *delete_param;                 /* +0x40 */
} DwcFriendWork;

typedef struct DwcFriendGlobals {
    void *reserved[3];                  /* +0x00..+0x0b */
    DwcFriendWork *ctrl;                /* +0x0c */
} DwcFriendGlobals;

typedef struct DwcMatchCtrl {
    u32 _pad000;                        /* +0x000 */
    s32 *gt2_socket_ptr;                /* +0x004 */
    u32 _pad008;                        /* +0x008 */
    u8 _pad00c;                         /* +0x00c */
    u8 host_count;                      /* +0x00d */
    u8 client_count;                    /* +0x00e */
    u8 _pad00f;                         /* +0x00f */
    s32 sb_handle;                      /* +0x010 */
    u8 search_flag;                     /* +0x014 */
    u8 match_state;                     /* +0x015 */
    u8 cancel_flag;                     /* +0x016 */
    u8 _pad017;                         /* +0x017 */
    u16 _pad018;                        /* +0x018 */
    u16 keepalive_port;                 /* +0x01a */
    u32 keepalive_cb;                   /* +0x01c */
    u8 _pad020[0x180];                  /* +0x020..+0x19f */
    u32 user_data;                      /* +0x1a0 */
    u32 _pad1a4;                        /* +0x1a4 */
    u8 close_state;                     /* +0x1a8 */
    u8 suspend_flag;                    /* +0x1a9 */
    u8 _pad1aa[3];                      /* +0x1aa..+0x1ac */
    u8 cmd_retry_flag;                  /* +0x1ad */
    u8 _pad1ae[0x4a];                   /* +0x1ae..+0x1f7 */
    u32 cmd_tick_lo;                    /* +0x1f8 */
    u32 cmd_tick_hi;                    /* +0x1fc */
    u8 _pad200[0xd0];                   /* +0x200..+0x2cf */
    u8 aid_list[0xfc];                  /* +0x2d0..+0x3cb */
    u8 new_client_aid;                  /* +0x3cc */
    u8 new_client_flag;                 /* +0x3cd */
} DwcMatchCtrl;

typedef struct DwcMatchGlobals {
    u32 _pad00;                         /* +0x00 */
    DwcMatchCtrl *ctrl;                 /* +0x04 */
    u32 _pad08;                         /* +0x08 */
    u32 qr2_shutdown_pending;           /* +0x0c */
    u32 qr2_active;                     /* +0x10 */
} DwcMatchGlobals;

typedef struct DwcMatchOptKeyEntry {
    u8 used;                            /* +0x00 */
    u8 _pad01[3];                       /* +0x01..+0x03 */
    void *value;                        /* +0x04 */
    s32 size;                           /* +0x08 */
} DwcMatchOptKeyEntry;

typedef struct DwcTransportStats {
    s32 sent_packets;                   /* +0x00 */
    s32 queued_bytes;                   /* +0x04 */
} DwcTransportStats;

typedef struct DwcTransportHeader {
    u32 payload_size;                   /* +0x00 */
    u16 header_type;                    /* +0x04 */
    char magic[2];                      /* +0x06 ('DT') */
} DwcTransportHeader;

typedef struct DwcTransportConn {
    u32 _pad00;                         /* +0x00 */
    void *recv_buf;                     /* +0x04 */
    u32 recv_buf_size;                  /* +0x08 */
    u32 _pad0c;                         /* +0x0c */
    u32 recv_size;                      /* +0x10 */
    u32 _pad14;                         /* +0x14 */
    u32 recv_written;                   /* +0x18 */
    u8 send_state;                      /* +0x1c */
    u8 recv_state;                      /* +0x1d */
    u8 prev_recv_state;                 /* +0x1e */
    u8 _pad1f;                          /* +0x1f */
    u16 _pad20;                         /* +0x20 */
    u16 header_type;                    /* +0x22 */
    u32 _pad24[3];                      /* +0x24..+0x2f */
} DwcTransportConn;

typedef struct DwcTransportCtrl {
    DwcTransportConn connections[32];   /* +0x000..+0x5ff */
    u32 _pad600;                        /* +0x600 */
    u32 send_cb;                        /* +0x604 */
    u32 _pad608;                        /* +0x608 */
    void (*recv_timeout_cb)(s32 param, s32 aid);                 /* +0x60c */
    u16 send_split_max;                 /* +0x610 */
    u16 _pad612;                        /* +0x612 */
} DwcTransportCtrl;

typedef struct DwcNvramState {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    u32 config_offset;                  /* +0x08 */
} DwcNvramState;

typedef struct StaticPair64 {
    u32 lo;                             /* +0x00 */
    u32 hi;                             /* +0x04 */
} StaticPair64;

/* ---- Global data bridges (preserve exact twin relocation symbols) ---- */
#define g_DwcNetcheckWork               DAT_0211dbfc
#define g_DwcErrorState                 DAT_0211dc8c
#define g_DwcMemFuncs                   DAT_0211dc94
#define g_DwcInetGlobals                data_0211dc9c
#define g_DwcMainGlobals                DAT_0211dcbc
#define g_DwcConnTable                  DAT_0211dcc4
#define g_DwcConnInfoTable              DAT_0211dd44
#define g_DwcLoginGlobals               DAT_0211de44
#define g_DwcLoginGlobalsAlt            D_0211de44
#define g_DwcFriendGlobals              DAT_0211de50
#define g_DwcFriendGlobalsAlt           D_0211de50
#define g_DwcMatchGlobals               DAT_0211de64
#define g_DwcMatchGlobalsAlt            data_0211de64
#define g_DwcMatchOptKeyTable           D_0211de84
#define g_DwcMatchOptKeyTableAlt        data_0211de84
#define g_DwcTransportStats             DAT_0211e5dc
#define g_DwcTransportCtrl              DAT_0211e5e4
#define g_DwcTransportCtrlAlt           D_0211e5e4
#define g_DwcNvramState                 DAT_0211e5e8
#define g_DwcNvramStateAlt              data_0211e5e8
#define g_DwcNasTestUrl                 D_02101694
#define g_DwcNasDevUrl                  D_021016bc
#define g_DwcNasReleaseUrl              D_021016e0
#define g_DwcKeyValueFmt                DAT_02101700
#define g_DwcEmptyString                DAT_02101730
#define g_DwcFilterKeyPid               D_02101794
#define g_DwcFilterKeyMatchType         D_0210179c
#define g_DwcFilterKeyReserved          D_021017a8
#define g_DwcFilterKeyMatchVer          D_021017b4
#define g_DwcFilterQueryFmt             D_021017e0
#define g_DwcTransportMagic             DAT_02101870
#define g_StaticZeroPair64              DAT_020ebb98
#define g_StaticPairArrayA              DAT_020f8c64
#define g_StaticPairArrayB              DAT_020f9798
#define g_StaticSaveSlotId              DAT_020fa988
#define g_StaticStagePosTupleA          DAT_020fafcc
#define g_StaticFxParamA                DAT_020fb1d4
#define g_StaticPairArrayC              DAT_020fb200
#define g_StaticVec3A                   DAT_020fb39c
#define g_StaticVec3B                   DAT_020fb3a8
#define g_StaticVec3C                   DAT_020fb3b4
#define g_StaticStagePosTripletC        DAT_020fb42c
#define g_StaticStagePosTripletB        DAT_020fb438
#define g_StaticStagePosTripletA        DAT_020fb444
#define g_StaticStagePosTupleB          DAT_020fb4e4
#define g_StaticStagePosTupleC          DAT_020fb550
#define g_StaticStageActionTag          DAT_020fbe4c
#define g_StaticStagePosTupleD          DAT_020fbe58
#define g_StaticFxDivBounds             data_020fc794
#define g_StaticVec3CopyTarget          DAT_020fc958
#define g_StaticFxParamPairLo           DAT_020fc988
#define g_StaticFxParamPairHi           DAT_020fc98c
#define g_StaticBoundsTarget            DAT_020fc990
#define g_StaticFxParamQuad3            DAT_020fca54
#define g_StaticFxParamQuad2            DAT_020fca58
#define g_StaticFxParamQuad1            DAT_020fca5c
#define g_StaticFxParamQuad0            DAT_020fca60
#define g_StaticUiFlagPrimary           DAT_0211a208
#define g_StaticUiFlagSecondary         DAT_0211a20c
#define g_StaticQuestSyncDesc           DAT_0211a3c4
#define g_StaticQuestElemArray          DAT_0211a3d4
#define g_StaticQuestTriggerCoord       DAT_0211a3e4
#define g_StaticQuestEventRecord        DAT_0211a3fc
#define g_StaticGlobalTable0211a42c     DAT_0211a42c
#define g_StaticGameConfigAtExitNode    DAT_0211a510
#define g_StaticGameConfigObj           DAT_0211a51c
#define g_StaticNetObjSlotA             DAT_0211a578
#define g_StaticNetObjAtExitNodeA       DAT_0211a57c
#define g_StaticNetObjSlotB             DAT_0211a5c4
#define g_StaticNetObjAtExitNodeB       DAT_0211a5c8
#define g_StaticCatalogAtExitNode       DAT_0211a634
#define g_StaticCatalogDialogObj        DAT_0211a640
#define g_StaticShopStateAtExitNode     DAT_0211a9b8
#define g_StaticShopStateObj            DAT_0211a9c4
#define g_StaticZoneCoordRec            DAT_0211aa88
#define g_StaticZoneCoordArray          DAT_0211aaa4
#define g_StaticQuestElemCtor           DAT_02078d55
#define g_StaticZoneElemCtor            DAT_020b4961

extern DwcNetcheckWork *DAT_0211dbfc;
extern DwcErrorState DAT_0211dc8c;
extern DwcMemFuncs DAT_0211dc94;
extern DwcInetGlobals data_0211dc9c;
extern DwcMainGlobals DAT_0211dcbc;
extern void *DAT_0211dcc4[32];
extern u8 DAT_0211dd44[256];
extern DwcLoginGlobals DAT_0211de44;
extern DwcLoginGlobals D_0211de44;
extern DwcFriendGlobals DAT_0211de50;
extern DwcFriendGlobals D_0211de50;
extern DwcMatchGlobals DAT_0211de64;
extern DwcMatchGlobals data_0211de64;
extern DwcMatchOptKeyEntry D_0211de84[154];
extern DwcMatchOptKeyEntry data_0211de84[154];
extern DwcTransportStats DAT_0211e5dc;
extern DwcTransportCtrl *DAT_0211e5e4;
extern DwcTransportCtrl * volatile D_0211e5e4;
extern DwcNvramState DAT_0211e5e8;
extern DwcNvramState data_0211e5e8;
extern const char D_02101694[];
extern const char D_021016bc[];
extern const char D_021016e0[];
extern const char DAT_02101700[];
extern const char DAT_02101730[];
extern const char D_02101794[];
extern const char D_0210179c[];
extern const char D_021017a8[];
extern const char D_021017b4[];
extern const char D_021017e0[];
extern const char DAT_02101870[];
extern StaticPair64 DAT_020ebb98;
extern StaticPair64 DAT_020f8c64[];
extern StaticPair64 DAT_020f9798[3];
extern u32 DAT_020fa988;
extern u8 DAT_020fafcc[];
extern u8 DAT_020fb1d4[];
extern StaticPair64 DAT_020fb200[3];
extern VecFx32 DAT_020fb39c;
extern VecFx32 DAT_020fb3a8;
extern VecFx32 DAT_020fb3b4;
extern u8 DAT_020fb42c[];
extern u8 DAT_020fb438[];
extern u8 DAT_020fb444[];
extern u8 DAT_020fb4e4[];
extern u8 DAT_020fb550[];
extern u8 DAT_020fbe4c[];
extern u8 DAT_020fbe58[];
extern s32 data_020fc794[4];
extern u8 DAT_020fc958[];
extern u8 DAT_020fc988[];
extern u8 DAT_020fc98c[];
extern u8 DAT_020fc990[];
extern u8 DAT_020fca54[];
extern u8 DAT_020fca58[];
extern u8 DAT_020fca5c[];
extern u8 DAT_020fca60[];
extern u8 DAT_0211a208[];
extern u8 DAT_0211a20c[];
extern u8 DAT_0211a3c4[];
extern u8 DAT_0211a3d4[];
extern u8 DAT_0211a3e4[];
extern u8 DAT_0211a3fc[];
extern u8 DAT_0211a42c[];
extern u8 DAT_0211a510[];
extern u8 DAT_0211a51c[];
extern u8 DAT_0211a578[];
extern u8 DAT_0211a57c[];
extern u8 DAT_0211a5c4[];
extern u8 DAT_0211a5c8[];
extern u8 DAT_0211a634[];
extern u8 DAT_0211a640[];
extern u8 DAT_0211a9b8[];
extern u8 DAT_0211a9c4[];
extern u8 DAT_0211aa88[];
extern u8 DAT_0211aaa4[];
extern u8 DAT_02078d55[];
extern u8 DAT_020b4961[];

/* ---- External callee bridges ---- */
#define Upper4_MemCmp                   FUN_020015ac
#define Upper4_StrLen                   FUN_02003c70
#define Upper4_StrChr                   FUN_02003f6c
#define Upper4_ConstructArray           FUN_0200c394
#define Upper4_RegisterAtExit           FUN_0200c594
#define Upper4_QuestEventRecord_Init    FUN_020328d8
#define Upper4_StaticFxParam_Init       FUN_02042960
#define Upper4_OsLockMutex              FUN_0206719c
#define Upper4_OsUnlockMutex            FUN_02067220
#define Upper4_OsGetTick                FUN_02067e0c
#define Upper4_UiFlagTuple_ClearA       FUN_02072df8
#define Upper4_UiFlagTuple_ClearB       FUN_02072e04
#define Upper4_StagePosTuple_InitY      FUN_02076c4c
#define Upper4_QuestSyncDesc_Init       FUN_020787f0
#define Upper4_QuestTriggerCoord_Init   FUN_02078d44
#define Upper4_GlobalTable_Init         FUN_020793e4
#define Upper4_GameConfig_Ctor          FUN_02084b80
#define Upper4_GameConfig_Dtor          FUN_02084b94
#define Upper4_SaveSlotView_Identity    FUN_02087f44
#define Upper4_NetObj_Ctor              FUN_0208deb4
#define Upper4_NetObj_Dtor              FUN_0208dec0
#define Upper4_Vec3_CopyFromPtrs        FUN_0208e78c
#define Upper4_StageActionTag_Init      FUN_020a05a8
#define Upper4_CatalogDialog_Ctor       FUN_020a0ac8
#define Upper4_CatalogDialog_Dtor       FUN_020a0cc8
#define Upper4_ShopStateArray_Ctor      FUN_020afeac
#define Upper4_ShopStateArray_Dtor      FUN_020afebc
#define Upper4_ZoneCoordRec_Ctor        FUN_020b49a8
#define Upper4_StaticBounds_Init        FUN_020bc6c8
#define Upper4_GsSocket_GetLastError    FUN_020c75a8
#define Upper4_GpGetInfo                FUN_020c8a4c
#define Upper4_GpSendBuddyRequest       FUN_020c8b1c
#define Upper4_Gt2_CloseAllConnections  FUN_020d36ec
#define Upper4_Gt2_GetInBufFreeSpace    FUN_020d3744
#define Upper4_Gt2_GetSocketHandle      FUN_020d374c
#define Upper4_Gt2_GetConnInfo          FUN_020d377c
#define Upper4_Qr2_Shutdown             FUN_020d5848
#define Upper4_Sb_StopSearch            FUN_020d6674
#define Upper4_DwcAcc_CheckFriendKey    FUN_020dd6d8
#define Upper4_DwcAcc_FindFriend        FUN_020dd83c
#define Upper4_DwcAuth_SetServer        FUN_020dd9b8
#define Upper4_DwcMem_GetBlockHeader    FUN_020e0580
#define Upper4_DwcMem_InitBlockHeader   FUN_020e0584
#define Upper4_DwcMem_ReallocAligned    FUN_020e060c
#define Upper4_DwcInet_InitInternal     FUN_020e068c
#define Upper4_DwcConn_GetByAid         FUN_020e15cc
#define Upper4_DwcLogin_HandleGpError   FUN_020e1778
#define Upper4_DwcLogin_AuthCallback    FUN_020e1f90
#define Upper4_DwcLogin_SendAuthReq     FUN_020e205c
#define Upper4_DwcLogin_SetAuthHook     FUN_020e20c8
#define Upper4_DwcFriend_GetStatusImpl  FUN_020e2480
#define Upper4_DwcFriend_GetDataImpl    FUN_020e2544
#define Upper4_DwcFriend_HandleGpRes    FUN_020e2f9c
#define Upper4_DwcFriend_InfoCb         FUN_020e316c
#define Upper4_DwcFriend_StatusInfoCb   FUN_020e32ac
#define Upper4_DwcMatch_CanCancel       FUN_020e3514
#define Upper4_DwcMatch_OnSendEvent     FUN_020e4ae4
#define Upper4_DwcMatch_GetClientAids   FUN_020e4fd4
#define Upper4_DwcMatch_NotifyClose     FUN_020e7000
#define Upper4_DwcMatch_CancelInternal  FUN_020e7818
#define Upper4_DwcMatch_FinishAbort     FUN_020e7a8c
#define Upper4_DwcMatch_SuspendActive   FUN_020e88a4
#define Upper4_DwcMatch_SuspendIdle     FUN_020e88f8
#define Upper4_DwcMatch_GetCtrl         FUN_020e961c
#define Upper4_DwcTransport_ClearCtrl   FUN_020e9648
#define Upper4_DwcTransport_SendRaw     FUN_020e9830
#define Upper4_DwcTransport_SendRel     FUN_020e9c60
#define Upper4_DwcTransport_SendUnrel   FUN_020e9cf8
#define Upper4_DwcNvram_MatchConfig     FUN_020e9f4c
#define Upper4_DwcNvram_ReadBlock       FUN_020ea514
#define Upper4_DwcNvram_LoadConfigInfo  FUN_020eab5c

typedef void (*Upper4_AtExitDtorFn)(void *);
typedef void (*Upper4_GpInfoCallbackFn)(void *, char *);
typedef void (*Upper4_GpVoidCallbackFn)(void);
typedef void (*Upper4_AuthDoneFn)(s32, const void *);
typedef s32 (*Upper4_AuthReqFn)(const void *, const void *);

extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 count);
extern u32 FUN_02003c70(const char *str);
extern char *FUN_02003f6c(const char *str, s32 ch);
extern void FUN_0200c394(void *array, u32 elem_size, u32 count, void *ctor, void *dtor);
extern void *FUN_0200c594(void *obj, Upper4_AtExitDtorFn dtor, void *node);
extern u32 FUN_020328d8(void *rec);
extern void FUN_02042960(void *param, u32 value);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern u64 FUN_02067e0c(void);
extern void FUN_02072df8(void *slot);
extern void FUN_02072e04(void *slot);
extern u32 FUN_02076c4c(void *pos, u32 y_value);
extern u32 FUN_020787f0(void *desc);
extern u32 FUN_02078d44(void *coord);
extern u32 FUN_020793e4(void *table);
extern void FUN_02084b80(void *obj);
extern void FUN_02084b94(void *obj);
extern u32 FUN_02087f44(u32 slot_id, u32 mode);
extern void FUN_0208deb4(void *obj);
extern void FUN_0208dec0(void *obj);
extern u32 FUN_0208e78c(void *dst, void *src_a, void *src_b, void *src_c);
extern void FUN_020a05a8(void *tag, u32 param_a, u32 param_b);
extern void FUN_020a0ac8(void *obj);
extern void FUN_020a0cc8(void *obj);
extern void FUN_020afeac(void *obj);
extern void FUN_020afebc(void *obj);
extern u32 FUN_020b49a8(void *rec);
extern u32 FUN_020bc6c8(void *dst, void *src_a, void *src_b);
extern s32 FUN_020c75a8(void);
extern s32 FUN_020c8a4c(void *gp_conn, s32 profile_id, s32 cache_flag, s32 blocking, void *callback, s32 param);
extern s32 FUN_020c8b1c(void *gp_conn, s32 profile_id, const char *reason);
extern void FUN_020d36ec(s32 socket);
extern u32 FUN_020d3744(void *conn);
extern s32 FUN_020d374c(void *socket);
extern DwcConnInfo *FUN_020d377c(void *conn);
extern void FUN_020d5848(void);
extern void FUN_020d6674(s32 sb_handle);
extern s32 FUN_020dd6d8(const void *friend_data);
extern s32 FUN_020dd83c(u32 user_data, const void *friend_data);
extern void FUN_020dd9b8(const void *server_url);
extern DwcMemBlockHeader *FUN_020e0580(void *ptr);
extern void *FUN_020e0584(void *raw_block, u32 size);
extern void *FUN_020e060c(s32 alloc_type, const void *ptr, s32 old_size, s32 new_size, s32 alignment);
extern void FUN_020e068c(void *work, u32 kind, u32 flag, u32 ssl_priority);
extern void *FUN_020e15cc(u32 aid);
extern void FUN_020e1778(s32 code);
extern void FUN_020e1f90(s32 status, const void *data);
extern s32 FUN_020e205c(const void *req, const void *cfg, Upper4_AuthDoneFn callback, s32 mode);
extern void FUN_020e20c8(Upper4_AuthReqFn hook, s32 param);
extern u32 FUN_020e2480(u32 friend_data, void *unused_a, void *unused_b, void *out_str);
extern u32 FUN_020e2544(u32 friend_data, void *unused_a, void *unused_b, void *out_buf, u32 *out_size);
extern void FUN_020e2f9c(s32 gp_result);
extern void FUN_020e316c(void);
extern void FUN_020e32ac(void *gp_conn, char *arg);
extern s32 FUN_020e3514(void);
extern void FUN_020e4ae4(s32 aid, s32 header_type, s32 size);
extern u32 FUN_020e4fd4(void **out_list);
extern void FUN_020e7000(s32 aid);
extern void FUN_020e7818(void);
extern void FUN_020e7a8c(s32 reason);
extern void FUN_020e88a4(u32 flag);
extern void FUN_020e88f8(u32 flag);
extern DwcMatchCtrl *FUN_020e961c(void);
extern void FUN_020e9648(void);
extern s32 FUN_020e9830(s32 reliable, void *data, s32 size, s32 aid);
extern void FUN_020e9c60(s32 aid, const void *data, s32 size, s32 reliable);
extern void FUN_020e9cf8(s32 aid, const void *data, s32 size, s32 reliable);
extern s32 FUN_020e9f4c(const void *cfg_info, s32 mode);
extern u32 FUN_020ea514(u32 offset, u32 size, void *out_buf);
extern s32 FUN_020eab5c(void *out_info);

/* ---- Batch 17D function symbol bridges (120 Thumb functions) ---- */

/* DWC NetCheck / Error / Memory / Inet / Common */
#define DwcNetcheck_SetResultLocked     FUN_020e0104
#define DwcError_GetLastError           FUN_020e04a4
#define DwcError_Clear                  FUN_020e0544
#define DwcError_HasError               FUN_020e0558
#define DwcError_Set                    FUN_020e056c
#define DwcMem_GetBlockSize             FUN_020e0594
#define DwcMem_AllocEx                  FUN_020e05b8
#define DwcMem_Free                     FUN_020e05d8
#define DwcMem_Realloc                  FUN_020e05fc
#define DwcMem_ReallocDefault           FUN_020e065c
#define DwcMem_FreeDefault              FUN_020e0670
#define DwcInet_InitDefault             FUN_020e06c4
#define DwcAuth_SelectServer            FUN_020e06d4
#define DwcInet_IsFatalError            FUN_020e0a0c
#define DwcCommon_FormatKeyValue        FUN_020e0a6c
#define DwcCommon_AppendKeyValue        FUN_020e0a94
#define DwcCommon_WcsLen                FUN_020e0c38

/* DWC Main / Connection / AID Table */
#define DwcMain_SetCloseCallback        FUN_020e13ac
#define DwcMain_GetNumHost              FUN_020e1480
#define DwcMain_GetOwnAid               FUN_020e14b4
#define DwcMain_GetAidList              FUN_020e14cc
#define DwcMain_IsValidAid              FUN_020e1508
#define DwcMain_GetState                FUN_020e1534
#define DwcConn_GetAidFromConn          FUN_020e160c
#define DwcConn_GetIndexFromConn        FUN_020e1618
#define DwcConn_FindFreeSlot            FUN_020e1624
#define DwcConn_ClearTables             FUN_020e1640
#define DwcConn_HasAid                  FUN_020e16cc
#define DwcMain_ClearOwnAid             FUN_020e16f8
#define DwcMain_SetState                FUN_020e170c
#define DwcConn_BuildAidBitmap          FUN_020e1758

/* DWC Login & Friend Management */
#define DwcLogin_OnGpError              FUN_020e1a08
#define DwcMain_OnSocketError           FUN_020e1d74
#define DwcLogin_StartNasAuth           FUN_020e1de4
#define DwcLogin_GetUserData            FUN_020e1ea8
#define DwcLogin_HandleError            FUN_020e1ebc
#define DwcLogin_ResetState             FUN_020e1f24
#define DwcLogin_StartAuthRequest       FUN_020e204c
#define DwcLogin_IsLoggedIn             FUN_020e2454
#define DwcFriend_GetStatusString       FUN_020e2470
#define DwcFriend_GetStatusData         FUN_020e2534
#define DwcFriend_CountValidKeys        FUN_020e25a0
#define DwcFriend_IsIdle                FUN_020e2628
#define DwcFriend_GetBuddyInfo          FUN_020e2990
#define DwcFriend_GetBuddyStatusInfo    FUN_020e29bc
#define DwcFriend_FindFriendIndex       FUN_020e2a24
#define DwcFriend_ResetSyncTimer        FUN_020e2a98
#define DwcFriend_ClearState            FUN_020e2be0
#define DwcFriend_InvokeUpdateCallback  FUN_020e2d90
#define DwcFriend_DeleteEntryAndNotify  FUN_020e2db0
#define DwcFriend_SendBuddyRequest      FUN_020e2f04

/* DWC Matchmaking & Option Keys */
#define DwcMatch_RequestCloseOrCancel   FUN_020e34e0
#define DwcMatch_TryCancel              FUN_020e34fc
#define DwcMatch_ResetNewClientSlot     FUN_020e4a0c
#define DwcMatch_ClearSearchAndStop     FUN_020e4abc
#define DwcMatch_NotifyCloseIfActive    FUN_020e4d5c
#define DwcMatch_GetHostCount           FUN_020e4f3c
#define DwcMatch_GetClientCount         FUN_020e4f54
#define DwcMatch_GetAidListPtr          FUN_020e4fac
#define DwcMatch_IsUninitialized        FUN_020e5124
#define DwcMatch_FormatFilterQuery      FUN_020e56d0
#define DwcMatch_DispatchSuspend        FUN_020e6b74
#define DwcMatch_AbortIfNotClosing      FUN_020e7b3c
#define DwcMatch_CloseAllConnections    FUN_020e7c40
#define DwcMatch_AllocOptionKeyId       FUN_020e8348
#define DwcMatch_FreeAllOptionKeys      FUN_020e8374
#define DwcMatch_ResetCommandTimeout    FUN_020e8574

/* DWC Transport & NVRAM / Net Utilities */
#define DwcMatch_SetKeepAliveConfig     FUN_020e91b4
#define DwcMatch_SetUserData            FUN_020e9628
#define DwcTransport_ResetSendStats     FUN_020e9638
#define DwcTransport_CanSendMore        FUN_020e9684
#define DwcTransport_SendReliableRaw    FUN_020e981c
#define DwcTransport_SetRecvBuffer      FUN_020e993c
#define DwcTransport_SetSendCallback    FUN_020e9968
#define DwcTransport_InitPacketHeader   FUN_020e9984
#define DwcTransport_ParseHeaderType    FUN_020e99a0
#define DwcTransport_GetHeaderSize      FUN_020e99d0
#define DwcTransport_Init               FUN_020e99e4
#define DwcTransport_SendPacket         FUN_020e9a10
#define DwcTransport_NotifyRecvTimeout  FUN_020e9a38
#define DwcTransport_Shutdown           FUN_020e9bc0
#define DwcTransport_GetConnSlot        FUN_020e9bd4
#define DwcTransport_GetSendState       FUN_020e9be4
#define DwcTransport_GetRecvState       FUN_020e9bf8
#define DwcTransport_OnSendComplete     FUN_020e9e58
#define DwcTransport_GetSendFreeSpace   FUN_020e9e80
#define DwcConfig_ReadPrimaryBlock      FUN_020e9e9c
#define DwcConfig_InitNvramOffset       FUN_020e9ffc
#define DwcConfig_ReadExtendedBlock     FUN_020ea028
#define DwcNet_CountMaskBits            FUN_020ea140
#define DwcNet_PrefixLenToMask          FUN_020ea16c
#define DwcNet_IsNonZero32              FUN_020ea194
#define DwcNet_IsValidUnicastOctet      FUN_020ea1ec
#define DwcNvram_VerifyBlock            FUN_020ea5b4
#define DwcNvram_CheckActiveConfig      FUN_020eacb4

/* ARM9 C++ Static Initializer Thunks */
#define StaticInit_ClearPairSlotsA      FUN_020eb2e0
#define StaticInit_ClearPairSlotsB      FUN_020eb420
#define StaticInit_UiFlagTuples         FUN_020eb4a0
#define StaticInit_QuestSyncGlobals     FUN_020eb4c8
#define StaticInit_GlobalTable0211a42c  FUN_020eb504
#define StaticInit_GameConfigAtExit     FUN_020eb5e0
#define StaticInit_SaveSlotId           FUN_020eb600
#define StaticInit_NetObjSlotA          FUN_020eb614
#define StaticInit_StagePosTupleA       FUN_020eb648
#define StaticInit_NetObjSlotB          FUN_020eb65c
#define StaticInit_FxParam020fb1d4      FUN_020eb67c
#define StaticInit_ClearPairSlotsC      FUN_020eb690
#define StaticInit_DefaultVec3Triplet   FUN_020eb6b0
#define StaticInit_StagePosTriplet      FUN_020eb6f0
#define StaticInit_StagePosTupleB       FUN_020eb720
#define StaticInit_StagePosTupleC       FUN_020eb734
#define StaticInit_CatalogDialogAtExit  FUN_020eb7e4
#define StaticInit_StagePosAndActionTag FUN_020eb804
#define StaticInit_ShopStateAtExit      FUN_020eb838
#define StaticInit_ZoneCoordAndTable    FUN_020eb858
#define StaticInit_FxDivBoundsTable     FUN_020eb880
#define StaticInit_Vec3FromStatic       FUN_020eb8b0
#define StaticInit_FxParamPair          FUN_020eb8c8
#define StaticInit_BoundsFromStatic     FUN_020eb8e4
#define StaticInit_FxParamQuad          FUN_020eb90c

/* ---- Internal cross-target prototypes ---- */
extern void FUN_020e056c(u32 err_type, s32 err_code);
extern void FUN_020e05d8(s32 alloc_type, void *ptr, s32 unused_size);
extern void *FUN_020e05fc(s32 alloc_type, const void *ptr, s32 old_size, s32 new_size);
extern u32 FUN_020e0a6c(const char *key, const char *value, char *buf, s32 separator);
extern u32 FUN_020e160c(void *conn);
extern s32 FUN_020e16cc(s32 aid);
extern u32 FUN_020e1ea8(void);
extern void FUN_020e1f24(void);
extern s32 FUN_020e204c(const void *req, const void *cfg);
extern u32 FUN_020e4f3c(void);
extern u32 FUN_020e4f54(void);
extern u32 FUN_020e4fac(void **out_list);
extern void FUN_020e7c40(void);
extern void FUN_020e9638(void);
extern DwcTransportConn *FUN_020e9bd4(u32 aid);
extern u32 FUN_020e9bf8(u32 aid);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V4_H */
