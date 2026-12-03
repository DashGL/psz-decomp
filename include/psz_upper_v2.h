/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 17B readable layer (0x020b7934..0x020cfd7c):
 *   - Upper Game / Engine / Resource / Camera Helpers (0x020b7934..0x020c6948)
 *   - GameSpy Available / DArray / HashTable / MD5 (0x020c6c04..0x020c7428)
 *   - GameSpy DS Socket / Timer / RNG / Base64 / Memory (0x020c7458..0x020c7c48)
 *   - GameSpy Core & GP / GPI Presence, Operations, Peers & Profiles (0x020c7e84..0x020cfd7c)
 */
#ifndef PSZ_UPPER_V2_H
#define PSZ_UPPER_V2_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER2_SET_VTABLE(obj, vtbl)       (*(u32 *)(obj) = (u32)(vtbl))
#define UPPER2_TO_U8(val)                  ((u8)(val))
#define UPPER2_TO_S8(val)                  ((s8)(val))
#define UPPER2_TO_S32(val)                 ((s32)(val))
#define UPPER2_TO_U32(val)                 ((u32)(val))
#define UPPER2_TO_PTR(val)                 ((void *)(val))
#define UPPER2_AS_VOID_FN(fn)              ((void *)(fn))
#define UPPER2_TO_CONST_CHAR_PTR(val)      ((const char *)(val))
#define UPPER2_CHAR_PTR_OFFSET(base, off)  ((void *)((base) + (off)))
#define UPPER2_HOSTENT_FIRST_IP(host_ptr)  (***(s32 ****)((host_ptr) + 12))
#define UPPER2_SOCKADDR_PORT(raw_addr)     (*(const u16 *)((raw_addr)->bytes + 2))
#define UPPER2_SWAP16(val)                 ((u16)((u8)((s32)(val) >> 8) | (((val) << 8) & 0xff00)))
#define UPPER2_B64_DEC0(b0, b1)            (((u32)(s32)(b0) << 2) | ((b1) >> 4))
#define UPPER2_B64_DEC1(b1, b2)            ((((u32)(s32)(b1) << 28) >> 24) | ((b2) >> 2))
#define UPPER2_B64_DEC2(b2, b3)            ((((u32)(s32)(b2) << 30) >> 24) | (b3))

/* ---- Constants ---- */
#define UPPER_CAM_RECORD_COUNT             3
#define UPPER_RES_TABLE_SLOTS              8
#define UPPER_RES_SLOT_FREE                ((u32)-1)
#define UPPER_TAG_HDR_LEN                  2u
#define UPPER_TAG_BODY_LEN                 14u
#define UPPER_FILE_ALIGN_NEG               (-32)
#define UPPER_FRIEND_PKT_KIND_DEFAULT      2

#define GS_AVAIL_SLOT_COUNT                3
#define GS_ARRAY_DEFAULT_CAP               8
#define GS_TABLE_DEFAULT_CHAINS            4
#define GS_TABLE_ASSERT_FREE_LINE          0x51
#define GS_TABLE_ASSERT_COUNT_LINE         0x61
#define GS_TABLE_ASSERT_MAP_LINE           0xb6
#define GS_TABLE_ASSERT_MAP2_LINE          0xd3
#define GS_MD5_DIGEST_LEN                  16u
#define GS_MD5_HEX_LEN                     32u
#define GS_SOCK_ERR_RET                    (-1)
#define GS_SOCK_ADDR_LEN                   8u
#define GS_SOCK_AF_INET                    2
#define GS_SOCK_IP4_LEN                    4
#define GS_SOCK_FCNTL_GETFL                3u
#define GS_SOCK_FCNTL_SETFL                4u
#define GS_SOCK_O_NONBLOCK                 4u
#define GS_TIME_SEC_LINE                   0x0c
#define GS_TIME_MS_LINE                    0x247
#define GS_TICK_TO_SEC_DIV                 0x01ff6210ULL
#define GS_TICK_TO_MS_DIV                  0x82eaULL
#define GS_ASCII_LIMIT                     128
#define GS_RNG_MULT                        16807u
#define GS_RNG_MOD_MASK                    0x7fffffffu
#define GS_RNG_LO_MASK                     0xffffu
#define GS_RNG_HI_MASK                     0x7fffu
#define GS_CORE_ERR_NOT_INIT               3u
#define GS_CORE_SHUTDOWN_CODE              3

#define GP_ERR_OK                          0
#define GP_ERR_MEMORY                      1
#define GP_ERR_PARAM                       2
#define GP_ERR_NETWORK                     3
#define GP_CONN_STATE_DISCONNECTED         4
#define GP_CALLBACK_COUNT                  9
#define GP_CHALLENGE_ALPHABET_LEN          0x3eu
#define GP_OP_TYPE_IGNORED                 3u
#define GP_OP_TYPE_CONNECT_PEER            2
#define GP_OP_TYPE_TRANSFER                9
#define GP_PEER_STATE_CONNECTING           0x65
#define GP_PEER_STATE_CLOSED               106u
#define GP_PROFILE_ELEM_SIZE               0x20
#define GP_PROFILE_BUCKET_COUNT            4
#define GP_INFO_CACHE_ELEM_SIZE            8
#define GP_INFO_CACHE_INIT_CAP             1
#define GP_KEY_PAIR_BUF_SIZE               64

/* ---- C++ Actor Vtable Layout (FUN_020b7934 / FUN_020b7950) ---- */
#ifdef __cplusplus
struct UpperActorVtableObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void on_destroy();
};
#endif

/* ---- Upper Game / Engine Struct Layouts ---- */

typedef struct UpperTeardownObj {
    u32 _pad00[5];                      /* +0x00..+0x13 */
    s32 handle;                         /* +0x14 */
} UpperTeardownObj;

typedef struct UpperGroupSlot {
    s8 active;                          /* +0x00 */
    s8 group;                           /* +0x01 */
} UpperGroupSlot;

typedef struct UpperFriendMsgHeader {
    u8 _pad00;                          /* +0x00 */
    u8 kind;                            /* +0x01 */
    u8 _pad02[4];                       /* +0x02..+0x05 */
    u16 session_id;                     /* +0x06 */
    u32 target_id;                      /* +0x08 */
    u32 param_id;                       /* +0x0c */
    u8 name_block[20];                  /* +0x10..+0x23 */
    u8 extra_block[20];                 /* +0x24..+0x37 */
} UpperFriendMsgHeader;

typedef struct UpperFriendSessionGlobals {
    u32 _pad00;                         /* +0x00 */
    u32 param_a;                        /* +0x04 */
    u32 param_b;                        /* +0x08 */
    u32 param_c;                        /* +0x0c */
} UpperFriendSessionGlobals;

typedef struct UpperResSlotEntry {
    u32 resource_ptr;                   /* +0x00 */
    u32 owner_arg;                      /* +0x04 */
    u32 slot_id;                        /* +0x08 */
    u32 handle;                         /* +0x0c */
    u32 flag_a;                         /* +0x10 */
    u32 flag_b;                         /* +0x14 */
    u32 flag_c;                         /* +0x18 */
} UpperResSlotEntry;

typedef struct UpperResSlotTable {
    UpperResSlotEntry **slots;          /* +0x00 */
} UpperResSlotTable;

typedef struct UpperTriBufferEntry {
    void *buf_a;                        /* +0x00 */
    void *buf_b;                        /* +0x04 */
    void *buf_c;                        /* +0x08 */
} UpperTriBufferEntry;

typedef struct UpperSubObjRecord {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    u32 reg_anchor;                     /* +0x0c */
    u32 _pad10[10];                     /* +0x10..+0x37 */
    u32 sub_c;                          /* +0x38 */
    u32 sub_a;                          /* +0x3c */
    u32 sub_b;                          /* +0x40 */
} UpperSubObjRecord;

typedef struct UpperCamSlot {
    u32 _pad00[11];                     /* +0x00..+0x2b */
    u32 active_flag;                    /* +0x2c */
} UpperCamSlot;                         /* 0x30 (48) bytes */

typedef struct UpperCamManager {
    UpperCamSlot slots[3];              /* +0x000..+0x08f */
    u8 _pad90[0x84];                    /* +0x090..+0x113 */
    u32 state_a;                        /* +0x114 */
    s32 mode;                           /* +0x118 (280) */
    u32 state_c;                        /* +0x11c */
    u32 state_d;                        /* +0x120 */
} UpperCamManager;

/* ---- GameSpy Common / DArray / HashTable / Sockets / Core ---- */

typedef struct GsAvailProfileSlot {
    u32 _pad00[11];                     /* +0x00..+0x2b */
    u32 active;                         /* +0x2c */
} GsAvailProfileSlot;                   /* 0x30 (48) bytes */

typedef struct GsArray {
    s32 count;                          /* +0x00 */
    s32 capacity;                       /* +0x04 */
    s32 elem_size;                      /* +0x08 */
    s32 grow_by;                        /* +0x0c */
    void (*elem_free)(void *);          /* +0x10 */
    char *data;                         /* +0x14 */
} GsArray;                              /* 0x18 (24) bytes */

typedef s32 (*GsCompareFn)(const void *, const void *);
typedef void (*GsArrayMapFn)(void *, void *);
typedef s32 (*GsArrayMap2Fn)(void *, void *);
typedef void (*GsElemFreeFn)(void *);

typedef struct GsHashTable {
    GsArray **buckets;                  /* +0x00 */
    s32 num_buckets;                    /* +0x04 */
} GsHashTable;

typedef struct GsMd5Workspace {
    u32 digest[4];                      /* +0x00..+0x0f */
    u32 context[22];                    /* +0x10..+0x67 */
} GsMd5Workspace;

typedef struct GsGlobalAllocState {
    s32 reserved0;                      /* +0x00 */
    s32 last_socket_error;              /* +0x04 */
    void *(*allocate)(u32);             /* +0x08 */
    void (*release)(void *);            /* +0x0c */
    void *(*resize)(void *, u32);       /* +0x10 */
    void *(*memalign)(u32, u32);        /* +0x14 */
} GsGlobalAllocState;

typedef struct GsSockAddrRaw {
    u8 bytes[8];                        /* +0x00..+0x07 */
} GsSockAddrRaw;

typedef struct GsSockAddrIn {
    u8 len;                             /* +0x00 */
    u8 family;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    s32 ip;                             /* +0x04 */
} GsSockAddrIn;

typedef struct GsLocalHostState {
    u8 _pad00[0x18];                    /* +0x00..+0x17 */
    void *host_name;                    /* +0x18 */
    void *aliases;                      /* +0x1c */
    u16 addr_type;                      /* +0x20 */
    u16 addr_len;                       /* +0x22 */
    void *addr_list;                    /* +0x24 */
    s32 local_ip;                       /* +0x28 */
    u8 _pad2c[0x10];                    /* +0x2c..+0x3b */
    void *primary_addr_ptr;             /* +0x3c */
    s32 addr_list_term;                 /* +0x40 */
} GsLocalHostState;

typedef struct GsRngState {
    u32 reserved0;                      /* +0x00 */
    u32 seed;                           /* +0x04 */
} GsRngState;

typedef struct GsAvailCheckState {
    s32 status;                         /* +0x00 */
    s32 socket;                         /* +0x04 */
    u32 _pad08[18];                     /* +0x08..+0x4f */
    s32 packet_len;                     /* +0x50 */
    u32 last_send_time;                 /* +0x54 */
} GsAvailCheckState;

typedef struct GsEndpointAddr {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
} GsEndpointAddr;

typedef struct GsCoreTaskEntry {
    u8 _pad00[0x34];                    /* +0x00..+0x33 */
    void (*shutdown_notify)(s32, void *); /* +0x34 */
    void *notify_param;                 /* +0x38 */
} GsCoreTaskEntry;

typedef struct GsCoreState {
    void *socket;                       /* +0x00 */
    GsArray *conn_array;                /* +0x04 */
    GsArray *task_array;                /* +0x08 */
    u32 initialized;                    /* +0x0c */
    u32 state_flag_a;                   /* +0x10 */
    u32 state_flag_b;                   /* +0x14 */
    u32 state_flag_c;                   /* +0x18 */
    u32 state_flag_d;                   /* +0x1c */
    u32 state_flag_e;                   /* +0x20 */
    void (*shutdown_notify)(s32, void *); /* +0x24 */
    s32 (*event_callback)(s32, s32, s32, s32, void *); /* +0x28 */
    void *callback_param;               /* +0x2c */
    u32 _pad30[2];                      /* +0x30..+0x37 */
    u16 listen_port;                    /* +0x38 */
} GsCoreState;

/* ---- GameSpy GP / GPI Presence Structs ---- */

typedef struct GpiCallbackSlot {
    u32 callback;                       /* +0x00 */
    u32 user_data;                      /* +0x04 */
} GpiCallbackSlot;

typedef struct GpiBuffer {
    char *data;                         /* +0x00 */
    s32 capacity;                       /* +0x04 */
    s32 length;                         /* +0x08 */
    s32 consumed;                       /* +0x0c */
} GpiBuffer;                            /* 0x10 (16) bytes */

typedef struct GpiInfoCachePair {
    void *key;                          /* +0x00 */
    void *value;                        /* +0x04 */
} GpiInfoCachePair;

typedef struct GpiOperation {
    u32 type;                           /* +0x00 */
    u32 _pad04;                         /* +0x04 */
    u32 blocking;                       /* +0x08 */
    u32 _pad0c[3];                      /* +0x0c..+0x17 */
    u32 id;                             /* +0x18 */
    u32 _pad1c;                         /* +0x1c */
    struct GpiOperation *next;          /* +0x20 */
} GpiOperation;

typedef struct GpiPeerMsgNode {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    struct GpiPeerMsgNode *next;        /* +0x0c */
} GpiPeerMsgNode;

typedef struct GpiPeer {
    u32 state;                          /* +0x00 */
    u32 _pad04;                         /* +0x04 */
    u32 ip;                             /* +0x08 */
    u16 port;                           /* +0x0c */
    u16 _pad0e;                         /* +0x0e */
    u32 profile_id;                     /* +0x10 */
    u32 _pad14[2];                      /* +0x14..+0x1b */
    void *in_buf_data;                  /* +0x1c */
    u32 _pad20[3];                      /* +0x20..+0x2b */
    void *out_buf_data;                 /* +0x2c */
    u32 _pad30[3];                      /* +0x30..+0x3b */
    GsArray *messages;                  /* +0x3c */
    GpiPeerMsgNode *msg_head;           /* +0x40 */
    GpiPeerMsgNode *msg_first;          /* +0x44 */
    GpiPeerMsgNode *msg_last;           /* +0x48 */
    struct GpiPeer *next;               /* +0x4c */
} GpiPeer;

typedef struct GpiTransferId {
    s32 id_a;                           /* +0x00 */
    s32 id_b;                           /* +0x04 */
    s32 id_c;                           /* +0x08 */
} GpiTransferId;

typedef struct GpiTransfer {
    u8 _pad000[0x14c];                  /* +0x000..+0x14b */
    s32 sender_id;                      /* +0x14c */
    s32 reason_code;                    /* +0x150 */
} GpiTransfer;

typedef struct GpiBuddyStatus {
    void *nick;                         /* +0x00 */
    void *uniquenick;                   /* +0x04 */
    void *status_str;                   /* +0x08 */
    void *location_str;                 /* +0x0c */
} GpiBuddyStatus;

typedef struct GpiProfileCache {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    void *nick;                         /* +0x08 */
    void *uniquenick;                   /* +0x0c */
    void *email;                        /* +0x10 */
    void *first_name;                   /* +0x14 */
    u32 _pad18[8];                      /* +0x18..+0x37 */
    GsArray *extra_array;               /* +0x38 */
} GpiProfileCache;

typedef struct GpiProfile {
    s32 profile_id;                     /* +0x00 */
    s32 user_id;                        /* +0x04 */
    GpiBuddyStatus *buddy_status;       /* +0x08 */
    GpiProfileCache *cache;             /* +0x0c */
    GpiBuddyStatus *auth_info;          /* +0x10 */
    s32 block_sig;                      /* +0x14 */
    s32 _pad18;                         /* +0x18 */
    s32 request_count;                  /* +0x1c */
} GpiProfile;                           /* 0x20 (32) bytes */

typedef struct GpiProfileLookupKey {
    s32 profile_id;                     /* +0x00 */
    u8 _pad04[0x1c];                    /* +0x04..+0x1f */
} GpiProfileLookupKey;

typedef struct GpiConnection {
    u8 _pad000[0x108];                  /* +0x000..+0x107 */
    s32 disconnected;                   /* +0x108 */
    u8 _pad10c[0x9c];                   /* +0x10c..+0x1a7 */
    GpiCallbackSlot callbacks[9];       /* +0x1a8..+0x1ef */
    u32 _pad1f0;                        /* +0x1f0 */
    s32 connect_state;                  /* +0x1f4 */
    u8 _pad1f8[0x1bc];                  /* +0x1f8..+0x3b3 */
    GsArray *info_cache;                /* +0x3b4 */
    u8 _pad3b8[0x20c];                  /* +0x3b8..+0x5c3 */
    GpiOperation *operation_list;       /* +0x5c4 */
    GsHashTable *profile_table;         /* +0x5c8 */
    s32 num_profiles;                   /* +0x5cc */
    s32 num_buddies;                    /* +0x5d0 */
    GpiPeer *peer_list;                 /* +0x5d4 */
    u32 _pad5d8[2];                     /* +0x5d8..+0x5df */
    GpiBuffer keyval_buf_a;             /* +0x5e0..+0x5ef */
    GpiBuffer keyval_buf_b;             /* +0x5f0..+0x5ff */
} GpiConnection;

typedef s32 (*GpiProfileVisitorFn)(void *, void *, void *);

typedef struct GpiProfileMapCtx {
    GpiConnection **conn_ptr;           /* +0x00 */
    GpiProfileVisitorFn visitor;        /* +0x04 */
    void *user_data;                    /* +0x08 */
} GpiProfileMapCtx;

typedef struct GpiProfileMatchQuery {
    const char *nick;                   /* +0x00 */
    const char *email;                  /* +0x04 */
    GpiProfile **out_profile;           /* +0x08 */
    s32 found;                          /* +0x0c */
} GpiProfileMatchQuery;

typedef struct GpiProfileIndexQuery {
    s32 target_index;                   /* +0x00 */
    s32 found_profile;                  /* +0x04 */
} GpiProfileIndexQuery;

/* ---- Global data bridges (preserve exact twin relocation symbols) ---- */
#define g_GsAsciiLowerTable                DAT_020eb958
#define g_GsHexDigits                      DAT_020f5c64
#define g_UpperActorVtable                 DAT_020fc7d8
#define g_GsTableFreeFuncName              D_020fcbc0
#define g_GsTableCountFuncName             D_020fcbd8
#define g_GsTableMapSafeFuncName           D_020fcbfc
#define g_GsTableMapSafe2FuncName          D_020fcc0c
#define g_GsHashTableFileName              D_020fcc24
#define g_GsTableParamName                 D_020fcc50
#define g_GsFnParamName                    D_020fcc68
#define g_GsRngState                       DAT_020fcc6c
#define g_GsTimeFuncName                   D_020fccdc
#define g_GsCurrentTimeFuncName            D_020fcce4
#define g_GsLocalHostName                  D_020fccf4
#define g_GsTickAvailExpr                  D_020fcd00
#define g_GsTimerFileName                  D_020fcd20
#define g_GsPlatformUtilFileName           D_020fcd30
#define g_GpiErrInvalidFunc                DAT_020fcd80
#define g_GpiErrDisconnected               D_020fcda4
#define g_GpiFmtDecimalInt                 DAT_020fd3c4
#define g_GpiChallengeChars                D_020fd604
#define g_GpiErrOutOfMemory                DAT_020fdd68
#define g_GpiFmtTransferHeader             D_020fdf8c
#define g_UpperFriendSession               DAT_0211b3d8
#define g_GsGlobalAlloc                    DAT_0211cef4
#define g_GsLocalHostState                 D_0211cef4
#define g_GsLocalHostEnt                   D_0211cf0c
#define g_GsLocalHostIpSlot                D_0211cf1c
#define g_GsLocalHostAddrList              D_0211cf30
#define g_GsAvailCheckState                D_0211cf6c
#define g_GsAvailCheckAddr                 D_0211cf74
#define g_GsAvailCheckPacket               D_0211cf7c

extern const u8 DAT_020eb958[];
extern const s8 DAT_020f5c64[];
extern u8 DAT_020fc7d8[];
extern const char D_020fcbc0[];
extern const char D_020fcbd8[];
extern const char D_020fcbfc[];
extern const char D_020fcc0c[];
extern const char D_020fcc24[];
extern const char D_020fcc50[];
extern const char D_020fcc68[];
extern GsRngState DAT_020fcc6c;
extern const char D_020fccdc[];
extern const char D_020fcce4[];
extern s32 D_020fccf4;
extern const char D_020fcd00[];
extern const char D_020fcd20[];
extern const char D_020fcd30[];
extern const char DAT_020fcd80[];
extern const char D_020fcda4[];
extern const char DAT_020fd3c4[];
extern const s8 D_020fd604[];
extern const char DAT_020fdd68[];
extern const char D_020fdf8c[];
extern UpperFriendSessionGlobals DAT_0211b3d8;
extern GsGlobalAllocState DAT_0211cef4;
extern GsLocalHostState D_0211cef4;
extern s32 D_0211cf0c;
extern s32 D_0211cf1c;
extern s32 D_0211cf30;
extern GsAvailCheckState D_0211cf6c;
extern s32 D_0211cf74[];
extern s32 D_0211cf7c[];

/* ---- External callee bridges ---- */
#define Upper2_AssertFailed                FUN_02000edc
#define Upper2_MemCpy                      FUN_020014d4
#define Upper2_MemMove                     FUN_020014f4
#define Upper2_QSort                       FUN_02003914
#define Upper2_Rand                        FUN_02003a78
#define Upper2_StrLen                      FUN_02003c70
#define Upper2_StrCpy                      FUN_02003c8c
#define Upper2_StrCmp                      FUN_02003e24
#define Upper2_ParseResourceB              FUN_020129d8
#define Upper2_ParseResourceA              FUN_02012aa4
#define Soc_GetHostId                      FUN_02027d48
#define Soc_Socket                         FUN_02027fe4
#define Soc_Bind                           FUN_02028010
#define Soc_Connect                        FUN_0202803c
#define Soc_Recv                           FUN_02028098
#define Soc_RecvFrom                       FUN_020280bc
#define Soc_Send                           FUN_0202814c
#define Soc_SendTo                         FUN_02028170
#define Soc_Shutdown                       FUN_020281f4
#define Soc_Close                          FUN_02028200
#define Soc_GetHostByName                  FUN_0202820c
#define Soc_GetSockName                    FUN_020282cc
#define Soc_Fcntl                          FUN_02028404
#define Soc_InetAtoN                       FUN_0202865c
#define Soc_HtoNlToPtr                     FUN_02028730
#define Md5_Init                           FUN_0202d764
#define Md5_Update                         FUN_0202d770
#define Md5_Final                          FUN_0202d77c
#define UpperActor_BaseDtor                FUN_02040a34
#define Upper2_SPrintf                     FUN_02066274
#define Upper2_OsSleep                     FUN_02066c68
#define Upper2_OsIsTickAvailable           FUN_02067d94
#define Upper2_OsGetTick                   FUN_02067e0c
#define UpperFriend_CopyExtraBlock         FUN_020743fc
#define UpperFriend_CopyNameBlock          FUN_02074504
#define Upper2_LoadFileAligned             FUN_020ba374
#define Upper2_GetTeardownWait             FUN_020ba4cc
#define Upper2_ReleaseSubHandle            FUN_020ba4d8
#define Upper2_FinishTeardown              FUN_020ba6f8
#define UpperGroup_InsertSlot              FUN_020bef98
#define UpperGroup_RemoveSlot              FUN_020bf048
#define UpperFriend_GetSessionId           FUN_020c0598
#define UpperFriend_ResetHeader            FUN_020c062c
#define UpperFriend_SetSessionParams       FUN_020c064c
#define UpperFriend_RefreshSession         FUN_020c0c58
#define UpperSlotMgr_GetInstance           FUN_020c1fc8
#define UpperRes_BindSlot                  FUN_020c22a4
#define UpperSlotMgr_Unregister            FUN_020c27f4
#define UpperCam_RunMode1                  FUN_020c6960
#define GsCommon_CheckInitialized          FUN_020c6bd8
#define GsArray_GetLength                  FUN_020c6e0c
#define GsArray_InsertAt                   FUN_020c6e38
#define GsArray_BinarySearch               FUN_020c7050
#define GsTable_NewInternal                FUN_020c70b8
#define GsTable_Remove                     FUN_020c7290
#define GsTable_Lookup                     FUN_020c72f8
#define GsSocket_PollStatus                FUN_020c75b4
#define GsMem_Alloc                        FUN_020c7bcc
#define GsMem_Realloc                      FUN_020c7bdc
#define GsCore_GetContext                  FUN_020c7e54
#define Gpi_InitConnection                 FUN_020c9200
#define Gpi_DestroyConnection              FUN_020c92e4
#define Gpi_ResetConnection                FUN_020c9344
#define Gpi_ProcessConnection              FUN_020c979c
#define Gpi_DeleteBuddyInternal            FUN_020cadc8
#define Gpi_SendBuddyMessageInternal       FUN_020cae6c
#define Gpi_AppendBufferRaw                FUN_020cb0cc
#define Gpi_AppendBufferEscaped            FUN_020cb254
#define Gpi_DisconnectInternal             FUN_020ccaa0
#define Gpi_DenyBuddyRequestInternal       FUN_020cd8cc
#define Gpi_SendPeerConnectMsg             FUN_020cde40
#define Gpi_AddOperation                   FUN_020ce6f4
#define Gpi_FreeOperation                  FUN_020ce764
#define Gpi_CompareProfileId               FUN_020cf550
#define Gpi_FreeProfile                    FUN_020cf558
#define Gpi_ProfileMapAdapter              FUN_020cf914
#define Gpi_FindProfileByIndexCb           FUN_020cf958
#define Gpi_InitTransfer                   FUN_020cfb7c
#define Gpi_StartTransfer                  FUN_020cfbf0
#define Gpi_SetErrorString                 FUN_020d1b74
#define Gt2_CloseSocket                    FUN_020d34c4
#define Gt2_ThinkSocket                    FUN_020d34d4

extern void FUN_02000edc(const void *expr, const void *file, const void *func, s32 line);
extern void *FUN_020014d4(void *dst, const void *src, u32 count);
extern void *FUN_020014f4(void *dst, const void *src, u32 count);
extern void FUN_02003914(void *base, u32 count, u32 stride, GsCompareFn compare);
extern u32 FUN_02003a78(void);
extern u32 FUN_02003c70(const char *text);
extern char *FUN_02003c8c(char *dst, const char *src);
extern s32 FUN_02003e24(const char *lhs, const char *rhs);
extern s32 FUN_020129d8(void *file_data, void *target);
extern s32 FUN_02012aa4(void *file_data, void *target);
extern s32 FUN_02027d48(void);
extern s32 FUN_02027fe4(s32 af, s32 type);
extern s32 FUN_02028010(s32 sock, void *addr);
#pragma thumb off
extern s32 FUN_0202803c(void *sock, GsSockAddrRaw *addr);
#pragma thumb reset
extern s32 FUN_02028098(u32 sock, u32 buf, u32 len, u32 flags);
extern s32 FUN_020280bc(u32 sock, void *buf, u32 len, u32 flags, u8 *addr);
extern s32 FUN_0202814c(u32 sock, u32 buf, u32 len, u32 flags);
extern s32 FUN_02028170(s32 sock, const void *buf, s32 len, s32 flags, void *addr);
extern s32 FUN_020281f4(u32 sock);
extern s32 FUN_02028200(u32 sock);
extern char *FUN_0202820c(const char *host_name);
extern s32 FUN_020282cc(u32 sock, u8 *addr);
extern s32 FUN_02028404(void *sock, u32 cmd, u32 arg);
#pragma thumb off
extern s32 FUN_0202865c(const char *addr_str, u32 *out_ip);
#pragma thumb reset
extern void FUN_02028730(s32 host_id, void *out_ip);
extern void FUN_0202d764(void *ctx);
extern void FUN_0202d770(void *ctx, const void *input, u32 length);
extern void FUN_0202d77c(void *digest, void *ctx);
extern void FUN_02040a34(void *actor);
extern s32 FUN_02066274(char *dst, const char *fmt, ...);
extern void FUN_02066c68(s32 ticks);
extern s32 FUN_02067d94(void);
extern u64 FUN_02067e0c(void);
extern void FUN_020743fc(void *dst, const void *src);
extern void FUN_02074504(void *dst, const void *src);
extern void *FUN_020ba374(const char *path, u32 *out_size, s32 align);
extern s32 FUN_020ba4cc(void);
extern void FUN_020ba4d8(u32 handle);
extern void FUN_020ba6f8(s32 handle);
extern void FUN_020bef98(u32 table, s32 group, UpperGroupSlot *slot);
extern void FUN_020bf048(u32 table, UpperGroupSlot *slot);
extern u16 FUN_020c0598(void);
extern void FUN_020c062c(void *header);
extern void FUN_020c064c(void *header, u32 param_a, u32 param_b, u32 param_c);
extern void FUN_020c0c58(void);
extern void *FUN_020c1fc8(void);
extern u32 FUN_020c22a4(UpperResSlotTable *table, u32 resource_ptr, u32 owner_arg, u32 arg_a, u32 arg_b);
extern void FUN_020c27f4(void *manager, u32 *reg_anchor);
extern void FUN_020c6960(void *cam_mgr);
extern GsAvailProfileSlot *FUN_020c6bd8(GsAvailProfileSlot *slot);
extern s32 FUN_020c6e0c(GsArray *array);
extern void FUN_020c6e38(GsArray *array, const void *elem, s32 index);
extern char *FUN_020c7050(const void *key, const char *base, s32 count, s32 stride, GsCompareFn compare, s32 *out_found);
extern GsHashTable *FUN_020c70b8(s32 elem_size, s32 num_buckets, s32 chain_len, void *hash_fn, void *compare_fn, void *free_fn);
extern void FUN_020c7290(GsHashTable *table, void *key);
extern void *FUN_020c72f8(GsHashTable *table, void *key);
extern s32 FUN_020c75b4(u32 sock, u32 *can_read, u32 *can_write, u32 *has_err);
extern void *FUN_020c7bcc(u32 size);
extern void *FUN_020c7bdc(void *block, u32 size);
extern GsCoreState *FUN_020c7e54(void);
extern s32 FUN_020c9200(void *conn_out, s32 product_id, s32 namespace_id, s32 partner_id);
extern void FUN_020c92e4(GpiConnection **conn_ptr);
extern void FUN_020c9344(GpiConnection **conn_ptr);
extern s32 FUN_020c979c(GpiConnection **conn_ptr, s32 blocking_id);
extern s32 FUN_020cadc8(GpiConnection **conn_ptr, s32 profile_id);
extern s32 FUN_020cae6c(GpiConnection **conn_ptr, s32 profile_id, s32 notify);
extern s32 FUN_020cb0cc(void *conn_ptr, void *buffer, const char *text, u32 length);
extern s32 FUN_020cb254(void *conn_ptr, void *buffer, const char *text, u32 length);
extern void FUN_020ccaa0(GpiConnection **conn_ptr, s32 tell_server);
extern s32 FUN_020cd8cc(GpiConnection **conn_ptr, s32 profile_id, s32 reason);
extern s32 FUN_020cde40(void *conn_ptr, u32 profile_id, u32 op_id);
extern s32 FUN_020ce6f4(void *conn_ptr, s32 op_type, s32 data, GpiOperation **out_op, s32 blocking, s32 callback, s32 param);
extern void FUN_020ce764(GpiConnection **conn_ptr, GpiOperation *op);
extern s32 FUN_020cf550(const void *lhs, const void *rhs);
extern void FUN_020cf558(void *elem);
extern s32 FUN_020cf914(void *elem, void *ctx);
extern s32 FUN_020cf958(void *conn_ptr, void *profile, void *query);
extern s32 FUN_020cfb7c(void *conn_ptr, GpiTransfer **out_transfer, s32 op_type);
extern s32 FUN_020cfbf0(void *conn_ptr, GpiTransfer *transfer, s32 blocking, s32 callback, s32 param);
extern void FUN_020d1b74(void *conn_ptr, const char *message);
extern void FUN_020d34c4(void *socket);
extern void FUN_020d34d4(void *socket);

/* ---- Batch 17B function symbol bridges (120 Thumb functions) ---- */

/* Upper Game / Engine / Resource / Camera Helpers (15) */
#define UpperActor_Dtor                    FUN_020b7934
#define UpperActor_DeletingDtor            FUN_020b7950
#define UpperTeardown_Kick                 FUN_020ba768
#define UpperGroup_SetSlotGroup            FUN_020bf014
#define UpperFriend_InitMsgHeader          FUN_020c0664
#define UpperRes_LoadAndParseA             FUN_020c2174
#define UpperRes_LoadAndParseB             FUN_020c2270
#define UpperRes_AllocTableSlot            FUN_020c2438
#define UpperRes_ReleaseTriBuffers         FUN_020c2974
#define UpperSlot_ReleaseAndClear          FUN_020c2b68
#define UpperSlot_TeardownAndUnregister    FUN_020c2c8c
#define UpperSlot_ReleaseSubHandles        FUN_020c2d38
#define UpperTag_CopyRecord                FUN_020c4450
#define UpperCam_InitState                 FUN_020c691c
#define UpperCam_UpdateIfMode1             FUN_020c6948

/* GameSpy Available / DArray / HashTable / MD5 (24) */
#define GsAvail_FindActiveSlot             FUN_020c6c04
#define GsAvail_GetActiveProfile           FUN_020c6c24
#define GsArray_FreeElementAt              FUN_020c6d60
#define GsArray_Grow                       FUN_020c6d74
#define GsArray_ReplaceAt                  FUN_020c6d90
#define GsArray_New                        FUN_020c6da8
#define GsArray_Free                       FUN_020c6de0
#define GsArray_Nth                        FUN_020c6e10
#define GsArray_Append                     FUN_020c6e28
#define GsArray_InsertSorted               FUN_020c6e84
#define GsArray_DeleteAt                   FUN_020c6eb8
#define GsArray_FreeAndDeleteAt            FUN_020c6eec
#define GsArray_FreeAndReplaceAt           FUN_020c6f00
#define GsArray_Sort                       FUN_020c6f1c
#define GsArray_MapBackwards               FUN_020c6fa8
#define GsArray_MapBackwards2              FUN_020c6fc8
#define GsArray_Clear                      FUN_020c6ff4
#define GsArray_LinearSearch               FUN_020c7010
#define GsTable_New                        FUN_020c70a0
#define GsTable_Free                       FUN_020c718c
#define GsTable_Count                      FUN_020c71d8
#define GsTable_MapSafe                    FUN_020c735c
#define GsTable_MapSafe2                   FUN_020c73a0
#define GsMd5_FormatHex                    FUN_020c73ec
#define GsMd5_DigestHex                    FUN_020c7428

/* GameSpy DS Socket / Timer / RNG / Base64 / Memory (24) */
#define GsSocket_WrapError                 FUN_020c7458
#define GsSocket_Create                    FUN_020c7468
#define GsSocket_Close                     FUN_020c7478
#define GsSocket_Shutdown                  FUN_020c7488
#define GsSocket_Bind                      FUN_020c7498
#define GsSocket_Connect                   FUN_020c74d0
#define GsSocket_Recv                      FUN_020c74fc
#define GsSocket_RecvFrom                  FUN_020c750c
#define GsSocket_Send                      FUN_020c7530
#define GsSocket_SendTo                    FUN_020c7540
#define GsSocket_GetSockName               FUN_020c7574
#define GsSocket_InetAddr                  FUN_020c7590
#define GsSocket_SetBlocking               FUN_020c7660
#define GsSocket_CanReceive                FUN_020c7694
#define GsSocket_CanSend                   FUN_020c76b0
#define GsSocket_GetLocalHost              FUN_020c76cc
#define GsTime_GetCurrentSec               FUN_020c7788
#define GsStr_Dup                          FUN_020c77cc
#define GsStr_ToLower                      FUN_020c77f0
#define GsTime_GetCurrentMs                FUN_020c7824
#define GsRng_Step                         FUN_020c786c
#define GsRng_Next                         FUN_020c78a4
#define GsRng_Seed                         FUN_020c78b8
#define GsRng_NextRange                    FUN_020c78d4
#define GsBase64_DecodeBlock               FUN_020c78ec
#define GsMem_SetAllocators                FUN_020c7bb8
#define GsMem_Free                         FUN_020c7bec
#define GsSocket_ResolveAddr               FUN_020c7c00
#define GsAvail_SendCheckPacket            FUN_020c7c48

/* GameSpy Core & Peer Runtime (8) */
#define GsCore_CompareEndpoint             FUN_020c7e84
#define GsCore_NotifyShutdown              FUN_020c7eb0
#define GsCore_InvokeCallback              FUN_020c8220
#define GsCore_Think                       FUN_020c8668
#define GsCore_Shutdown                    FUN_020c8684
#define GsCore_GetListenPort               FUN_020c86b0
#define GsCore_IsTaskArrayEmpty            FUN_020c87bc
#define GsCore_IsIdle                      FUN_020c87e0

/* GameSpy GP / GPI Presence, Operations, Peers & Profiles (44) */
#define Gp_Initialize                      FUN_020c8878
#define Gp_Destroy                         FUN_020c8898
#define Gp_Process                         FUN_020c88ac
#define Gp_SetCallback                     FUN_020c88d4
#define Gp_Disconnect                      FUN_020c89b4
#define Gp_DenyBuddyRequest                FUN_020c8ae0
#define Gp_DeleteBuddy                     FUN_020c8c44
#define Gp_GetNumBuddies                   FUN_020c8d00
#define Gp_SendBuddyMessage                FUN_020c8f20
#define Gpi_AppendString                   FUN_020cb184
#define Gpi_AppendInt                      FUN_020cb1a0
#define Gpi_AppendEscapedString            FUN_020cb314
#define Gpi_ConsumeBuffer                  FUN_020cb744
#define Gpi_GenerateChallenge              FUN_020cbafc
#define Gpi_AppendKeyValPairA              FUN_020cd564
#define Gpi_AppendKeyValPairB              FUN_020cd594
#define Gpi_FreeInfoCachePair              FUN_020ce0c0
#define Gpi_InitInfoCache                  FUN_020ce0dc
#define Gpi_ShutdownInfoCache              FUN_020ce110
#define Gpi_RemoveOperation                FUN_020ce7d0
#define Gpi_FindOperationById              FUN_020ce808
#define Gpi_HasBlockingOperation           FUN_020ce838
#define Gpi_FreePeer                       FUN_020cefb0
#define Gpi_GetPeerByProfile               FUN_020cf0d8
#define Gpi_GetPeerByAddr                  FUN_020cf0f8
#define Gpi_FreePeerMsgPtr                 FUN_020cf128
#define Gpi_ConnectPeer                    FUN_020cf198
#define Gpi_AppendTransferHeader           FUN_020cf334
#define Gpi_MarkPeerClosed                 FUN_020cf3ec
#define Gpi_CondMarkPeerClosed             FUN_020cf4a4
#define Gpi_AppendPeerMsgNode              FUN_020cf4c8
#define Gpi_HashProfileId                  FUN_020cf544
#define Gpi_InitProfiles                   FUN_020cf5fc
#define Gpi_GetProfile                     FUN_020cf7a8
#define Gpi_RemoveProfile                  FUN_020cf87c
#define Gpi_MatchProfileByNickEmail        FUN_020cf8b4
#define Gpi_FindProfileByNickEmail         FUN_020cf8e8
#define Gpi_MapProfiles                    FUN_020cf928
#define Gpi_FindProfileByIndex             FUN_020cf984
#define Gpi_FreeBuddyStatus                FUN_020cf9a0
#define Gpi_FreeProfileCache               FUN_020cf9c0
#define Gpi_CanFreeProfile                 FUN_020cfa00
#define Gpi_SendTransferRevoke             FUN_020cfd7c

/* ---- Internal cross-target prototypes ---- */
extern void FUN_020c2c8c(UpperSubObjRecord **slot_ptr);
extern void FUN_020c2d38(UpperSubObjRecord *record);
extern s32 FUN_020c6c04(GsAvailProfileSlot *slots);
extern void FUN_020c6d60(GsArray *array, s32 index);
extern void *FUN_020c6d90(GsArray *array, const void *elem, s32 index);
extern GsArray *FUN_020c6da8(s32 elem_size, s32 init_cap, GsElemFreeFn free_fn);
extern void FUN_020c6de0(GsArray *array);
extern void *FUN_020c6e10(GsArray *array, s32 index);
extern u32 FUN_020c6eb8(GsArray *array, s32 index);
extern void FUN_020c6eec(GsArray *array, s32 index);
extern void FUN_020c6fa8(GsArray *array, GsArrayMapFn visitor, void *context);
extern void *FUN_020c6fc8(GsArray *array, GsArrayMap2Fn predicate, void *context);
extern GsHashTable *FUN_020c70a0(s32 elem_size, s32 num_buckets, void *hash_fn, void *compare_fn, void *free_fn);
extern void *FUN_020c73a0(GsHashTable *table, GsArrayMap2Fn predicate, void *context);
extern void FUN_020c73ec(const u8 *digest, char *hex_out);
extern s32 FUN_020c7458(s32 result, s32 fallback);
extern s32 FUN_020c7540(s32 sock, const void *buf, s32 len, s32 flags, const u8 *addr, s32 addr_len);
extern u32 FUN_020c7590(const char *addr_str);
extern u64 FUN_020c7824(void);
extern u32 FUN_020c786c(u32 state);
extern u32 FUN_020c78a4(void);
extern void FUN_020c7bec(void *ptr);
extern s32 FUN_020cb184(void *conn_ptr, void *buffer, const char *text);
extern s32 FUN_020cb314(void *conn_ptr, void *buffer, const char *text);
extern void FUN_020ce0c0(void *pair);
extern GpiPeer *FUN_020cf0f8(GpiConnection **conn_ptr, u32 ip, u32 port);
extern s32 FUN_020cf544(const GpiProfile *profile, s32 num_buckets);
extern s32 FUN_020cf7a8(GpiConnection **conn_ptr, s32 profile_id, GpiProfile **out_profile);
extern s32 FUN_020cf8b4(void *conn_ptr, void *profile, void *query);
extern s32 FUN_020cf928(GpiConnection **conn_ptr, GpiProfileVisitorFn visitor, void *user_data);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V2_H */
