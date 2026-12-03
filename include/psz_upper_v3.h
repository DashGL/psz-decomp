/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 17C readable layer (0x020d1b58..0x020df674):
 *   - GameSpy GP / GPI Presence & File Transfer (0x020d1b58..0x020d1f58)
 *   - GameSpy GStats Persistent Storage (0x020d1ff8..0x020d2668)
 *   - GameSpy GT2 Transport (0x020d2a70..0x020d5128)
 *   - GameSpy NATNeg NAT Negotiation (0x020d5848..0x020d5e78)
 *   - GameSpy QR2 Query & Reporting (0x020d64e0..0x020d77c0)
 *   - GameSpy GOA Crypt & ServerBrowsing (0x020d7994..0x020d9890)
 *   - DWC 3.1 Plus AC / BM / Account / Auth / HTTP / NetCheck (0x020da9f4..0x020df674)
 */
#ifndef PSZ_UPPER_V3_H
#define PSZ_UPPER_V3_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER_TO_U8(val)                ((u8)(val))
#define UPPER_TO_U16(val)               ((u16)(val))
#define UPPER_TO_S16(val)               ((s16)(val))
#define UPPER_TO_S32(val)               ((s32)(val))
#define UPPER_TO_U32(val)               ((u32)(val))
#define UPPER_TO_U64(val)               ((u64)(val))
#define UPPER_BSWAP16(val)              ((u16)((((val) >> 8) & 0xff) | (((val) << 8) & 0xff00)))
#define UPPER_ARRAY_NTH_PTR(arr, idx)   (*(void **)FUN_020c6e10((arr), (idx)))
#define UPPER_ARRAY_NTH_U32(arr, idx)   (*(u32 *)FUN_020c6e10((arr), (idx)))
#define UPPER_EXTRACT_CH_BYTE(val)      (((u32)(val) << 22) >> 24)
#define UPPER_SHIFT_MASK_U8(val)        ((u8)(((val) >> 2) + 25))
#define UPPER_AC_SLOT_PTR(base, idx)    ((u8 *)(base) + ((idx) << 8))

/* ---- Constants ---- */
#define GPI_ERROR_STRING_MAX_LEN        256u
#define GPI_TRANSFER_TYPE_PTR           2
#define GSTATS_SOCKET_INVALID           0xffffffffu

#define GTI2_CHALLENGE_KEY_LEN          32
#define GTI2_CHALLENGE_SKIP_IDX_A       0
#define GTI2_CHALLENGE_SKIP_IDX_B       13
#define GTI2_BUF_ASSERT_LINE            0x23
#define GTI2_SET_DATA_ASSERT_LINE       464u
#define GTI2_GET_DATA_ASSERT_LINE       471u
#define GTI2_KEEPALIVE_TIMEOUT_MS       30000u
#define GTI2_CONN_STATE_CONNECTING      0
#define GTI2_CONN_STATE_AWAITING_ACCEPT 2
#define GTI2_CONN_STATE_CONNECTED       5
#define GTI2_CONN_STATE_CLOSING         6
#define GTI2_PUBLIC_STATE_CONNECTING    0
#define GTI2_PUBLIC_STATE_CONNECTED     1
#define GTI2_PUBLIC_STATE_CLOSING       2
#define GTI2_PUBLIC_STATE_CLOSED        3
#define GTI2_MSG_TYPE_CHALLENGE         1
#define GTI2_MSG_CHALLENGE_LEN          4

#define NATNEG_MAGIC_LEN                6u
#define NATNEG_HOST_BUF_LEN             64
#define NATNEG_STATE_CANCELED           4
#define NATNEG_INVALID_SOCKET           (-1)

#define QR2_USER_KEY_MIN                50
#define QR2_USER_KEY_MAX                254
#define QR2_INT_BUF_LEN                 20
#define QR2_PACKET_HEADER_LEN           5u

#define SB_QUERY_KEYS_MAX               20
#define SB_INT_BUF_LEN                  20
#define SB_SERVER_FLAG_PRIVATE_IP       2
#define SB_SERVER_LIST_INIT_CAP         100
#define SB_AUX_UPDATE_DEFAULT_FLAGS     128
#define SB_STATE_CONNECTED              0
#define SB_STATE_LIST_TRANSFERRING      1
#define SB_STATE_QUERYING               2
#define SB_STATE_ERROR                  3
#define SB_LIST_STATE_IDLE              0
#define SB_LIST_STATE_TRANSFERRING      1
#define SB_LIST_STATE_DISCONNECTED      3

#define DWC_AC_AP_TYPE_UNKNOWN          255u
#define DWC_AC_STATUS_MIN_CONNECTED     10u
#define DWC_AC_STATUS_MAX_CONNECTED     16u
#define DWC_AC_SUBBUF_MAIN              1u
#define DWC_AC_SUBBUF_NETCHECK          8u
#define DWC_AC_SUBBUF_AP_CONFIG         16u
#define DWC_AC_AP_SLOT_COPY_LEN         240u
#define DWC_AC_SAVE_HEADER_LEN          12u
#define DWC_AC_SAVE_BODY_LEN            3352u
#define DWC_AC_AP_INDEX_DIRECT_MAX      2u
#define DWC_AC_AP_INDEX_OFFSET          3u
#define DWC_AC_WEP_FLAG_A_ON            0x30000u
#define DWC_AC_WEP_FLAG_A_OFF           0x20000u
#define DWC_AC_WEP_FLAG_B_ON            0xc0000u
#define DWC_AC_WEP_FLAG_B_OFF           0x80000u
#define DWC_AC_STEP_RETRY               14
#define DWC_AC_STEP_ACTIVE              16u
#define DWC_AC_STEP_FAIL                17
#define DWC_AC_STEP_OK                  18
#define DWC_AC_ERR_NETCHECK_FAIL        3
#define DWC_AC_ERR_CODE_NO_AP           0xffff3c4du
#define DWC_AC_ERR_CODE_CONNECT_FAIL    0xffff3865u
#define DWC_AC_MAX_CHANNEL_BIT          13u
#define DWC_AC_MAX_WM_CHANNEL           12

#define DWC_BM_DECODED_BUF_LEN          24
#define DWC_BM_SSID_PREFIX_LEN          8u
#define DWC_BM_LOAD_STATE_BUSY          2
#define DWC_BM_LOAD_RESULT_BUSY         2

#define DWC_ACC_ASCII_CHECK_LEN         10
#define DWC_ACC_ASCII_MIN               32
#define DWC_ACC_ASCII_MAX               126
#define DWC_ACC_USERID_HI_SHIFT         0u
#define DWC_ACC_USERID_HI_MASK          0x7ffu
#define DWC_ACC_FLAGS_SHIFT             11u
#define DWC_ACC_FLAGS_MASK              0x1fffffu
#define DWC_ACC_TYPE_MASK               3u
#define DWC_ACC_TYPE_NONE               0u
#define DWC_ACC_TYPE_LOGIN_ID           1u
#define DWC_ACC_TYPE_FRIEND_KEY         2u
#define DWC_ACC_TYPE_GS_PROFILE         3u
#define DWC_ACC_FLAG_DIRTY              4u
#define DWC_ACC_FLAG_LOGIN              8u
#define DWC_ACC_FLAG_SYNC               16u
#define DWC_ACC_FLAG_BUDDY              32u
#define DWC_ACC_FLAG_STATUS_MASK        60u
#define DWC_ACC_FRIEND_DATA_SIZE        12u
#define DWC_ACC_FRIEND_KEY_STR_LEN      13u
#define DWC_HTTP_BUF_SLOT_SIZE          16u

/* ---- Shared struct layouts ---- */

typedef struct GpiConnection {
    u8 _pad00[0x5b8];                   /* +0x000..+0x5b7 */
    u32 error_code;                     /* +0x5b8 */
} GpiConnection;

typedef struct GpiTransferEntry {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    s32 offset;                         /* +0x08 */
} GpiTransferEntry;

typedef struct GpiTransferData {
    u32 _pad00;                         /* +0x00 */
    s32 storage_type;                   /* +0x04 (2 = external pointer) */
    u32 _pad08;                         /* +0x08 */
    void *data_ptr;                     /* +0x0c (inline buffer start when type != 2) */
} GpiTransferData;

typedef struct GstatsGame {
    u32 _pad00[7];                      /* +0x00..+0x1b */
    void *team_ids;                     /* +0x1c */
    void *player_ids;                   /* +0x20 */
} GstatsGame;

typedef struct Gti2Buffer {
    char *data;                         /* +0x00 */
    s32 size;                           /* +0x04 */
    s32 len;                            /* +0x08 */
} Gti2Buffer;

typedef struct Gti2BufferU {
    void *data;                         /* +0x00 */
    u32 size;                           /* +0x04 */
    u32 len;                            /* +0x08 */
} Gti2BufferU;

typedef struct Gti2Socket {
    u32 _pad00[3];                      /* +0x00..+0x0b */
    void *connections;                  /* +0x0c */
    void *closed_connections;           /* +0x10 */
    u32 _pad14;                         /* +0x14 */
    s32 close_flag;                     /* +0x18 */
} Gti2Socket;

typedef struct Gti2Connection {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    Gti2Socket *socket;                 /* +0x08 */
    s32 state;                          /* +0x0c */
    s32 initiated;                      /* +0x10 */
    u32 _pad14[11];                     /* +0x14..+0x3f */
    u32 user_data;                      /* +0x40 */
    u32 _pad44[17];                     /* +0x44..+0x87 */
    u32 last_send_time;                 /* +0x88 */
    u32 _pad8c;                         /* +0x8c */
    u32 ack_pending;                    /* +0x90 */
    u32 ack_start_time;                 /* +0x94 */
    u32 _pad98[2];                      /* +0x98..+0x9f */
} Gti2Connection;

typedef struct Gti2ConnLookupKey {
    Gti2Connection *conn_ptr;           /* +0x00 */
    Gti2Connection dummy;               /* +0x04..+0xa3 */
} Gti2ConnLookupKey;

typedef struct NatNegNegotiator {
    s32 sock;                           /* +0x00 */
    s32 _pad04[3];                      /* +0x04..+0x0f */
    s32 state;                          /* +0x10 */
} NatNegNegotiator;

typedef struct Qr2Context {
    u32 _pad00[40];                     /* +0x00..+0x9f */
    u32 natneg_callback;                /* +0xa0 */
    u32 client_message_callback;        /* +0xa4 */
    u32 public_address_callback;        /* +0xa8 */
} Qr2Context;

typedef struct Qr2PacketBuffer {
    u8 bytes[0x578];                    /* +0x000..+0x577 */
    u32 length;                         /* +0x578 */
} Qr2PacketBuffer;

typedef struct SbQueryNode {
    u32 _pad00[9];                      /* +0x00..+0x23 */
    struct SbQueryNode *next;           /* +0x24 */
} SbQueryNode;

typedef struct SbQueryQueue {
    SbQueryNode *head;                  /* +0x00 */
    SbQueryNode *tail;                  /* +0x04 */
    s32 count;                          /* +0x08 */
} SbQueryQueue;

typedef struct SbQueryEngine {
    u32 _pad00[2];                      /* +0x00..+0x07 */
    SbQueryQueue pending_list;          /* +0x08..+0x13 */
    SbQueryQueue fifo_list;             /* +0x14..+0x1f */
    s32 query_socket;                   /* +0x20 */
    u32 _pad24[2];                      /* +0x24..+0x2b */
    u8 query_keys[SB_QUERY_KEYS_MAX];   /* +0x2c..+0x3f */
    s32 num_query_keys;                 /* +0x40 */
    u32 _pad44[2];                      /* +0x44..+0x4b */
} SbQueryEngine;

typedef struct SbServer {
    u32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    u32 private_ip;                     /* +0x08 */
    u16 private_port;                   /* +0x0c */
    u16 _pad0e;                         /* +0x0e */
    u32 _pad10;                         /* +0x10 */
    u8 state;                           /* +0x14 */
    u8 flags;                           /* +0x15 */
    u8 _pad16[2];                       /* +0x16..+0x17 */
    void *key_table;                    /* +0x18 */
} SbServer;

typedef struct SbKeyValuePair {
    s32 key;                            /* +0x00 */
    s32 value;                          /* +0x04 */
} SbKeyValuePair;

typedef struct SbServerList {
    s32 state;                          /* +0x00 */
    void *servers;                      /* +0x04 */
    u8 _pad08[0x7d0];                   /* +0x08..+0x7d7 */
    void *dead_list;                    /* +0x7d8 (+2008) */
} SbServerList;

typedef struct ServerBrowser {
    SbQueryEngine query_engine;         /* +0x00..+0x4b */
    SbServerList server_list;           /* +0x4c.. */
} ServerBrowser;

typedef struct DwcAcStatusInfo {
    u8 _pad00[9];                       /* +0x00..+0x08 */
    u8 status;                          /* +0x09 */
    u8 _pad0a[13];                      /* +0x0a..+0x16 */
    u8 ap_type;                         /* +0x17 */
} DwcAcStatusInfo;

typedef struct DwcAcMainWork {
    u8 _pad00[10];                      /* +0x00..+0x09 */
    u8 last_state;                      /* +0x0a */
    u8 connect_flag;                    /* +0x0b */
    u32 error_code;                     /* +0x0c */
} DwcAcMainWork;

typedef struct DwcAcWepWorkA {
    u8 _pad00[0xd0b];                   /* +0x000..+0xd0a */
    u8 mode_low : 2;                    /* +0xd0b bits 0..1 */
} DwcAcWepWorkA;

typedef struct DwcAcWepWorkB {
    u8 _pad00[0xd0b];                   /* +0x000..+0xd0a */
    u8 mode_low : 2;                    /* +0xd0b bits 0..1 */
    u8 mode_mid : 2;                    /* +0xd0b bits 2..3 */
    u8 mode_high : 4;                   /* +0xd0b bits 4..7 */
} DwcAcWepWorkB;

typedef struct DwcAcSlotWork {
    u8 _pad00[0xd0d];                   /* +0x000..+0xd0c */
    u8 active_slot;                     /* +0xd0d */
    u8 _pad0e[8];                       /* +0xd0e..+0xd15 */
    u16 channel_flags;                  /* +0xd16 */
} DwcAcSlotWork;

typedef struct DwcBmWork {
    u8 _pad00[0x1a90];                  /* +0x0000..+0x1a8f */
    s32 load_state;                     /* +0x1a90 */
} DwcBmWork;

typedef struct DwcAccFriendData {
    u32 id_header;                      /* +0x00 */
    u32 low;                            /* +0x04 */
    u32 high;                           /* +0x08 */
} DwcAccFriendData;

typedef struct DwcUserData {
    u8 _pad00[0x10];                    /* +0x00..+0x0f */
    DwcAccFriendData login_id;          /* +0x10..+0x1b */
    s32 gs_profile_id;                  /* +0x1c */
    u32 _pad20;                         /* +0x20 */
    u32 gamecode;                       /* +0x24 */
} DwcUserData;

typedef struct DwcAuthWork {
    u8 _pad00[0x1004];                  /* +0x0000..+0x1003 */
    s32 result_code;                    /* +0x1004 */
    u8 _pad1008[0x3d0];                 /* +0x1008..+0x13d7 */
    u8 mutex[0x20];                     /* +0x13d8 */
} DwcAuthWork;

typedef void (*DwcHttpFreeFn)(const char *tag, s32 ptr, s32 unused);

typedef struct DwcHttpContext {
    u8 _pad00[0x1014];                  /* +0x0000..+0x1013 */
    DwcHttpFreeFn free_fn;              /* +0x1014 */
} DwcHttpContext;

typedef struct DwcNetcheckWork {
    u8 _pad00[0x1000];                  /* +0x0000..+0x0fff */
    s32 state;                          /* +0x1000 */
    u8 _pad1004[0x1d8];                 /* +0x1004..+0x11db */
    u8 mutex[0x20];                     /* +0x11dc */
} DwcNetcheckWork;

/* ---- Global data bridges (preserve exact twin relocation symbols) ---- */
#define g_GstatsConnState               DAT_020fe694
#define g_GstatsEmptyString             DAT_020fe700
#define g_GstatsGlobalState             DAT_0211d094
#define g_Gti2BufAssertFunc             D_020fe800
#define g_Gti2BufAssertExpr             D_020fe82c
#define g_Gti2BufAssertFile             D_020fe848
#define g_Gt2SetDataFuncName            DAT_020fea10
#define g_Gt2GetDataFuncName            DAT_020fea28
#define g_Gt2MainFileName               DAT_020fea7c
#define g_Gt2ConnAssertExpr             DAT_020fea88
#define g_Gt2CloseGuardFlag             D_0211d4c4
#define g_NatNegMagicBytes              DAT_020feb34
#define g_NatNegHostFormat              DAT_020feb3c
#define g_NatNegDomainName              DAT_0211cfc8
#define g_NatNegNegotiateList           DAT_0211d744
#define g_Qr2DefaultContext             DAT_020feb98
#define g_Qr2IntFormat                  DAT_020ff988
#define g_Qr2RegisteredKeyList          G_020FFB78
#define g_SbIntFormat                   DAT_020fffc8
#define g_SbKeyTablePtrs                D_0211dba0
#define g_SbKeyTableWords               data_0211dba0
#define g_DwcAcStateTable               DAT_0211dbb4
#define g_DwcAcWmChannelTable           D_020f5f58
#define g_DwcBmSharedApSsid             DAT_021001c0
#define g_DwcBmUsbApSsid                DAT_021001cc
#define g_DwcBmWorkPtr                  D_0211dbc8
#define g_DwcAccFriendKeyFmt            DAT_021001d8
#define g_DwcAuthWorkTable              D_0211dbd8
#define g_DwcHttpFreeTag                DAT_021005c0
#define g_DwcNetcheckWorkPtr            D_0211dbfc

extern u32 DAT_020fe694[];
extern char DAT_020fe700[];
extern GstatsGame *DAT_0211d094[];
extern const char D_020fe800[];
extern const char D_020fe82c[];
extern const char D_020fe848[];
extern const char DAT_020fea10[];
extern const char DAT_020fea28[];
extern const char DAT_020fea7c[];
extern const char DAT_020fea88[];
extern s32 D_0211d4c4;
extern const char DAT_020feb34[];
extern const char DAT_020feb3c[];
extern const char DAT_0211cfc8[];
extern void *DAT_0211d744;
extern Qr2Context *DAT_020feb98;
extern const char DAT_020ff988[];
extern u32 G_020FFB78[];
extern const char DAT_020fffc8[];
extern void *D_0211dba0[];
extern u32 data_0211dba0[];
extern void *DAT_0211dbb4[];
extern const u32 D_020f5f58[];
extern const char DAT_021001c0[];
extern const char DAT_021001cc[];
extern DwcBmWork *D_0211dbc8;
extern const char DAT_021001d8[];
extern DwcAuthWork * volatile D_0211dbd8[];
extern const char DAT_021005c0[];
extern DwcNetcheckWork *D_0211dbfc;

/* ---- External callee bridges ---- */
#define Upper_AssertFail                FUN_02000edc
#define Upper_MemCpy                    FUN_020014d4
#define Upper_MemCmp                    FUN_020015ac
#define Upper_StrToDouble               FUN_02005340
#define Upper_StrCaseCmp                FUN_020083f4
#define Upper_WmSetChannel              FUN_0202dbec
#define Upper_WcmLoadConfig             FUN_02054210
#define Upper_MiCpuCopy32               FUN_0206552c
#define Upper_MiCpuFill8                FUN_020656b8
#define Upper_SprintfInt                FUN_02066274
#define Upper_Snprintf                  FUN_020662b4
#define Upper_OsLockMutex               FUN_0206719c
#define Upper_OsUnlockMutex             FUN_02067220
#define GsArray_New                     FUN_020c6da8
#define GsArray_Free                    FUN_020c6de0
#define GsArray_GetLength               FUN_020c6e0c
#define GsArray_Nth                     FUN_020c6e10
#define GsTable_Free                    FUN_020c718c
#define GsTable_Count                   FUN_020c71d8
#define GsTable_Lookup                  FUN_020c72f8
#define GsTable_Map                     FUN_020c735c
#define GsSocket_Close                  FUN_020c7478
#define GsTime_CurrentMs                FUN_020c7824
#define GsMem_Alloc                     FUN_020c7bcc
#define GsMem_Free                      FUN_020c7bec
#define Gpi_SetErrorStringLen           FUN_020d183c
#define Gpi_ResumeTransfer              FUN_020d1f0c
#define Gpi_FindTransferByIndex         FUN_020d1f70
#define Gstats_FindValueForKey          FUN_020d2110
#define Gti2_IsSocketEmpty              FUN_020d2bec
#define Gti2_CloseConnectionCallback    FUN_020d36e0
#define Gti2_SendAppMessage             FUN_020d37d0
#define Gti2_ReceiveMessages            FUN_020d4430
#define Gti2_SendDatagramA              FUN_020d4698
#define Gti2_SendPingPacket             FUN_020d48bc
#define Gti2_SendDatagramB              FUN_020d48fc
#define Gti2_SocketSendRawTo            FUN_020d4ac0
#define Gti2_CreateSocketInternal       FUN_020d4be8
#define Gti2_FreeSocketInternal         FUN_020d4d60
#define Gti2_NewConnectionInternal      FUN_020d4da0
#define Gti2_FreeConnectionObject       FUN_020d4ee4
#define Gti2_ProcessConnections         FUN_020d50d8
#define NatNeg_FindNegotiator           FUN_020d5774
#define NatNeg_ResolveHostIp            FUN_020d5d34
#define Qr2_BufferAddString             FUN_020d6770
#define GoaCrypt_DecryptByte            FUN_020d7900
#define SbQueryQueue_Remove             FUN_020d7a08
#define SbQueryQueue_Clear              FUN_020d7a44
#define SbQueryEngine_Think             FUN_020d8004
#define SbServer_AddKeyValue            FUN_020d810c
#define SbServer_GetStringValue         FUN_020d8158
#define SbServer_SetNextLink            FUN_020d8294
#define ServerBrowser_AuxUpdateInternal FUN_020d8978
#define SbServerList_FindServer         FUN_020d8f44
#define SbServerList_RemoveServer       FUN_020d8ff0
#define SbServerList_Clear              FUN_020d9074
#define SbServer_ReleaseKeyString       FUN_020d910c
#define SbServerList_Halt               FUN_020d9840
#define SbServerList_Think              FUN_020da7d4
#define DwcAc_SaveNvramBlock            FUN_020dab88
#define DwcAc_GetSubBuffer              FUN_020dac74
#define DwcAc_SelectApSlotInternal      FUN_020dad3c
#define DwcAc_CheckConnectResult        FUN_020db71c
#define DwcBm_DecodeRecord              FUN_020dc740
#define DwcBm_EncodeRecord              FUN_020dc7d0
#define DwcAcc_SetDataPair              FUN_020dd228
#define DwcAcc_SetDataLow               FUN_020dd230
#define DwcAcc_GetFlags                 FUN_020dd234
#define DwcAcc_IsValidProfileBits       FUN_020dd270
#define DwcAcc_BuildFriendKey           FUN_020dd3a0
#define DwcAcc_VerifyFriendKeyCrc       FUN_020dd410
#define DwcNetcheck_IsComplete          FUN_020df4f8

extern void FUN_02000edc(const char *expr, const char *file, const char *func, u32 line);
extern void *FUN_020014d4(void *dst, const void *src, u32 len);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 len);
extern double FUN_02005340(const char *str);
extern s32 FUN_020083f4(const char *lhs, const char *rhs);
extern s32 FUN_0202dbec(s32 a0, s32 a1, u32 channel_mask);
extern s32 FUN_02054210(void *slot);
extern s32 FUN_02066274(char *dst, const char *fmt, s32 value);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern void *FUN_020c6da8(s32 elem_size, s32 elems_per_chunk, void (*free_fn)(void *));
extern void FUN_020c6de0(void *array);
extern s32 FUN_020c6e0c(void *array);
extern void *FUN_020c6e10(void *array, s32 index);
extern void FUN_020c718c(void *table);
extern s32 FUN_020c71d8(void *table);
extern void **FUN_020c72f8(void *table, void *key);
extern void FUN_020c735c(void *table, void (*map_fn)(void *), s32 ctx);
extern s32 FUN_020c7478(s32 sock);
extern u64 FUN_020c7824(void);
extern void *FUN_020c7bcc(u32 size);
extern void FUN_020c7bec(void *ptr);
extern void FUN_020d183c(void *conn, const char *message, u32 max_len);
extern s32 FUN_020d1f0c(GpiTransferEntry *entry, void *arg);
extern GpiTransferEntry *FUN_020d1f70(void *conn, s32 index);
extern char *FUN_020d2110(const char *input, const char *key);
extern s32 FUN_020d2bec(Gti2Socket *sock);
extern void FUN_020d36e0(void *conn);
extern s32 FUN_020d37d0(Gti2Connection *conn, s32 msg_type, s32 msg_len);
extern s32 FUN_020d4430(Gti2Socket *sock);
extern s32 FUN_020d4698(void *conn, const void *buf, s32 len);
extern s32 FUN_020d48bc(Gti2Connection *conn);
extern s32 FUN_020d48fc(void *conn, const void *buf, s32 len);
extern s32 FUN_020d4ac0(Gti2Socket *sock, u32 ip, u32 port);
extern u32 FUN_020d4be8(void *out_sock, const char *local_addr, u32 recv_size, u32 send_size, u32 user_data, u32 flags);
extern void FUN_020d4d60(Gti2Socket *sock);
extern u32 FUN_020d4da0(void *sock, Gti2Connection **out_conn, u32 ip, u32 port);
extern void FUN_020d4ee4(void *conn);
extern s32 FUN_020d50d8(Gti2Socket *sock);
extern NatNegNegotiator *FUN_020d5774(s32 cookie);
extern s32 FUN_020d5d34(const char *hostname);
extern void FUN_020d6770(void *buf, char *str);
extern u32 FUN_020d7900(void *state, u32 byte_val);
extern s32 FUN_020d7a08(SbQueryQueue *queue, void *node);
extern void FUN_020d7a44(SbQueryQueue *queue);
extern void FUN_020d8004(SbQueryEngine *engine);
extern s32 FUN_020d810c(void *server, s32 key, char *value);
extern const char *FUN_020d8158(void *server, const char *key, const char *default_val);
extern void FUN_020d8294(void *server, void *next_server);
extern s32 FUN_020d8978(void *browser, s32 ip, s32 port, const void *via_master, s32 async, s32 full_update, s32 flags, s32 user_data);
extern s32 FUN_020d8f44(SbServerList *list, void *server);
extern void FUN_020d8ff0(SbServerList *list, s32 index);
extern void FUN_020d9074(SbServerList *list);
extern void FUN_020d910c(s32 unused, s32 str_id);
extern void FUN_020d9840(SbServerList *list);
extern s32 FUN_020da7d4(SbServerList *list);
extern void FUN_020dab88(u32 block_id, void *data, u32 length);
extern void *FUN_020dac74(u32 subbuf_id);
extern void FUN_020dad3c(u32 slot_index);
extern s32 FUN_020db71c(u8 *state_ptr);
extern void FUN_020dc740(const void *src, void *dst);
extern void FUN_020dc7d0(const void *src, void *dst);
extern u32 FUN_020dd228(DwcAccFriendData *record, u32 low, u32 high);
extern u32 FUN_020dd230(DwcAccFriendData *record, u32 low);
extern u32 FUN_020dd234(const DwcAccFriendData *record);
extern u32 FUN_020dd270(const DwcAccFriendData *record);
extern u64 FUN_020dd3a0(u32 gs_profile_id, u32 gamecode, u32 flag);
extern u32 FUN_020dd410(u32 low, u32 high, u32 gamecode, u32 flag);
extern s32 FUN_020df4f8(void *netcheck_work);

/* ---- Batch 17C function symbol bridges (120 Thumb functions) ---- */

/* GameSpy GP / GPI */
#define Gpi_SetError                    FUN_020d1b58
#define Gpi_ResetAndStartTransfer       FUN_020d1c3c
#define Gpi_NormalizePathSlashes        FUN_020d1ee8
#define Gpi_GetTransferDataPtr          FUN_020d1f58

/* GameSpy GStats */
#define Gstats_IsConnected              FUN_020d1ff8
#define Gstats_ValueForKey              FUN_020d2198
#define Gstats_TranslatePlayerIndex     FUN_020d2648
#define Gstats_TranslateTeamIndex       FUN_020d2668

/* GameSpy GT2 Transport */
#define Gti2_CompareChallengeKey        FUN_020d2a70
#define Gti2_AllocateBuffer             FUN_020d2a98
#define Gti2_BufferWriteByte            FUN_020d2abc
#define Gti2_NewOutgoingConnection      FUN_020d3174
#define Gti2_NewIncomingConnection      FUN_020d3190
#define Gti2_CheckKeepAliveTimeout      FUN_020d3384
#define Gt2_CreateSocket                FUN_020d34b0
#define Gt2_CloseSocket                 FUN_020d34c4
#define Gt2_Think                       FUN_020d34d4
#define Gt2_CloseAllConnections         FUN_020d36ec
#define Gt2_GetConnectionState          FUN_020d3714
#define Gt2_SetConnectionDataChecked    FUN_020d3754
#define Gt2_GetConnectionDataChecked    FUN_020d377c
#define Gti2_ReadShortBE                FUN_020d37a4
#define Gti2_SendChallengeMessage       FUN_020d3834
#define Gti2_BeginAckTimer              FUN_020d3e84
#define Gti2_SendEndpointLookup         FUN_020d4ab0
#define Gti2_DispatchDatagramSend       FUN_020d4b70
#define Gti2_HashConnection             FUN_020d4b84
#define Gti2_CompareConnections         FUN_020d4b98
#define Gti2_FindConnection             FUN_020d4bc0
#define Gti2_FreeClosedConnections      FUN_020d5104
#define Gti2_CloseSocketInternal        FUN_020d5128

/* GameSpy NATNeg */
#define NatNeg_FreeNegotiateList        FUN_020d5848
#define NatNeg_IsMagicPacket            FUN_020d5864
#define NatNeg_ResolveMatchupServer     FUN_020d5d5c
#define NatNeg_CancelNegotiation        FUN_020d5e78

/* GameSpy QR2 */
#define Qr2_RegisterNatNegCallback      FUN_020d64e0
#define Qr2_RegisterClientMsgCallback   FUN_020d64f4
#define Qr2_RegisterPublicAddrCallback  FUN_020d6508
#define Qr2_BufferAddInt                FUN_020d6750
#define Qr2_InitPacketHeader            FUN_020d6a10
#define Qr2_RegisterKey                 FUN_020d77c0

/* GameSpy GOA Crypt & ServerBrowsing */
#define GoaCrypt_DecryptBuffer          FUN_020d7994
#define SbQueryQueue_PushBack           FUN_020d79b4
#define SbQueryQueue_PushFront          FUN_020d79d4
#define SbQueryQueue_PopFront           FUN_020d79ec
#define SbQueryEngine_Halt              FUN_020d7c38
#define SbQueryEngine_Shutdown          FUN_020d7c4c
#define SbQueryEngine_AddQueryKey       FUN_020d803c
#define SbQueryEngine_RemoveFromQueues  FUN_020d8050
#define SbServer_CleanupKeyTable        FUN_020d80cc
#define SbServer_Free                   FUN_020d80f4
#define SbServer_AddIntKeyValue         FUN_020d8134
#define SbServer_GetFloatValue          FUN_020d8224
#define SbServer_GetPublicQueryPort     FUN_020d8248
#define SbServer_HasPrivateAddress      FUN_020d8264
#define SbServer_GetPrivateQueryPort    FUN_020d827c
#define SbKeyValue_FreePair             FUN_020d8628
#define SbServer_CompareKeyNames        FUN_020d864c
#define SbServer_IsNullKeyString        FUN_020d86e4
#define ServerBrowser_Free              FUN_020d8960
#define ServerBrowser_AuxUpdateIP       FUN_020d8a2c
#define ServerBrowser_RemoveServer      FUN_020d8ab0
#define ServerBrowser_Think             FUN_020d8ad0
#define ServerBrowser_Halt              FUN_020d8ae4
#define ServerBrowser_Clear             FUN_020d8af8
#define ServerBrowser_State             FUN_020d8b0c
#define SbServerList_PushDeadServer     FUN_020d8fc8
#define SbServerList_GetServer          FUN_020d9030
#define SbServerList_InitArrays         FUN_020d90ac
#define SbServerList_FindNullTerm       FUN_020d915c
#define SbBuffer_WriteByte              FUN_020d943c
#define SbBuffer_WriteBytes             FUN_020d94c8
#define SbServerList_Cleanup            FUN_020d9890

/* DWC 3.1 Plus AC / BM / Account / Auth / HTTP / NetCheck */
#define DwcAc_GetApType                 FUN_020da9f4
#define DwcAc_CopyApConfigSlot          FUN_020dab44
#define DwcAc_GetStatus                 FUN_020dad04
#define DwcAc_SetErrorAndStatus         FUN_020dad18
#define DwcAc_MapApIndex                FUN_020dada0
#define DwcAc_SaveWorkBuffers           FUN_020dadac
#define DwcAc_GetWepFlagA               FUN_020db634
#define DwcAc_GetWepFlagB               FUN_020db650
#define DwcAc_CheckConnectStep          FUN_020db7f8
#define DwcAc_GetConnectErrorCode       FUN_020db884
#define DwcAc_SetChannelBit             FUN_020dbd68
#define DwcAc_SetWmChannelMask          FUN_020dc2ac
#define DwcAc_PollNetCheckState         FUN_020dc48c
#define DwcAc_SelectActiveSlot          FUN_020dc504
#define DwcBm_IsSharedApSsid            FUN_020dc6ac
#define DwcBm_DecodeAndStoreRecord      FUN_020dc6d4
#define DwcBm_IsUsbApSsid               FUN_020dc718
#define DwcBm_DecodeChannelValue        FUN_020dca24
#define DwcBm_LoadConfigSlot            FUN_020dcd68
#define DwcAcc_IsPrintableAscii10       FUN_020dd0fc
#define DwcAcc_SetBitField              FUN_020dd1b8
#define DwcAcc_GetUserId                FUN_020dd1dc
#define DwcAcc_GetFriendKeyRaw          FUN_020dd1f8
#define DwcAcc_SetUserId                FUN_020dd20c
#define DwcAcc_GetFriendType            FUN_020dd244
#define DwcAcc_IsGsProfileValid         FUN_020dd250
#define DwcAcc_IsLoginFlagSet           FUN_020dd298
#define DwcAcc_IsBuddyFlagSet           FUN_020dd2b0
#define DwcAcc_SetFlags                 FUN_020dd2d0
#define DwcAcc_SetFriendType            FUN_020dd2e0
#define DwcAcc_MarkGsProfileDirty       FUN_020dd2fc
#define DwcAcc_ClearStatusFlags         FUN_020dd31c
#define DwcAcc_SetLoginFlag             FUN_020dd334
#define DwcAcc_SetSyncFlag              FUN_020dd358
#define DwcAcc_SetBuddyFlag             FUN_020dd37c
#define DwcAcc_CheckFriendKeyCrc        FUN_020dd3fc
#define DwcAcc_FormatFriendKey          FUN_020dd468
#define DwcAcc_IsLoginIdValid           FUN_020dd6a4
#define DwcAcc_IsFriendDataValid        FUN_020dd6c4
#define DwcAcc_HasValidProfile          FUN_020dd724
#define DwcAcc_GetFriendKey             FUN_020dd820
#define DwcAcc_CreateFriendKey          FUN_020dd878
#define DwcAcc_SetFriendKeyData         FUN_020dd894
#define DwcAcc_SetGsProfileData         FUN_020dd8f0
#define DwcAuth_SetResultLocked         FUN_020de2d0
#define DwcHttp_FreeBuffer              FUN_020deff0
#define DwcNetcheck_GetStateLocked      FUN_020df674

/* ---- Internal cross-target prototypes ---- */
extern void FUN_020d36ec(Gti2Socket *sock);
extern s32 FUN_020d4ab0(Gti2Connection *conn);
extern void FUN_020d5104(Gti2Socket *sock);
extern void FUN_020d7c38(SbQueryEngine *engine);
extern void FUN_020d7c4c(SbQueryEngine *engine);
extern void FUN_020d80cc(void *receiver);
extern void FUN_020d8ae4(ServerBrowser *browser);
extern void FUN_020d9890(SbServerList *list);
extern u32 FUN_020dad04(void);
extern void FUN_020dad18(u32 error_code);
extern s32 FUN_020dd1b8(DwcAccFriendData *record, u32 field_val, u32 bit_shift, u32 bit_mask);
extern u64 FUN_020dd1f8(const DwcAccFriendData *record);
extern u32 FUN_020dd244(const DwcAccFriendData *record);
extern u32 FUN_020dd298(const DwcAccFriendData *record);
extern u32 FUN_020dd2d0(DwcAccFriendData *record, u32 flags_val);
extern void FUN_020dd2e0(DwcAccFriendData *record, u32 friend_type);
extern u32 FUN_020dd6a4(const DwcAccFriendData *record);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V3_H */
