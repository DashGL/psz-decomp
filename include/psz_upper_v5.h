/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 18B readable layer (0x020d16c4..0x020df62c):
 *   - GameSpy GP / GPI Presence & GBucket (0x020d16c4..0x020d1f70)
 *   - GameSpy GStats Persistent Storage (0x020d1fb0..0x020d286c)
 *   - GameSpy GT2 Transport (0x020d2af0..0x020d5334)
 *   - GameSpy NATNeg NAT Negotiation (0x020d5774..0x020d6054)
 *   - GameSpy QR2 Query & Reporting & GOA Crypt (0x020d651c..0x020d7848)
 *   - GameSpy ServerBrowsing (0x020d7a08..0x020da7d4)
 *   - DWC 3.1 Plus AC / BM / Account / Auth / HTTP / NetCheck (0x020daa14..0x020df62c)
 */
#ifndef PSZ_UPPER_V5_H
#define PSZ_UPPER_V5_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER5_TO_U8(val)               ((u8)(val))
#define UPPER5_TO_U16(val)              ((u16)(val))
#define UPPER5_TO_S32(val)              ((s32)(val))
#define UPPER5_TO_U32(val)              ((u32)(val))
#define UPPER5_TO_PTR(val)              ((void *)(val))
#define UPPER5_AS_CALLBACK(fn)          ((void *)(fn))
#define UPPER5_BSWAP16(val)             ((u16)((((val) >> 8) & 0xff) | (((val) << 8) & 0xff00)))
#define UPPER5_BSWAP32(val)             ((((val) >> 24) & 0x000000ffu) | (((val) >> 8) & 0x0000ff00u) | \
                                         (((val) << 8) & 0x00ff0000u) | (((val) << 24) & 0xff000000u))
#define UPPER5_HI32(val)                ((u32)((val) >> 32))
#define UPPER5_LO32(val)                ((u32)(val))
#define UPPER5_LO32_S32(val)            ((s32)((val) & 0xffffffffULL))
#define UPPER5_PTR_AS_S64(ptr)          ((s64 *)(ptr))
#define UPPER5_ADDR_TO_S32(ptr)         ((s32)(ptr))
#define UPPER5_DEREF_PTR(ptr)           (*(void **)(ptr))
#define UPPER5_DEREF_S32(ptr)           (*(s32 *)(ptr))
#define UPPER5_WRITE_U16_UNALIGNED(p, v) (*(u16 *)(p) = (v))
#define UPPER5_U32_BYTES(val)           ((const u8 *)&(val))
#define UPPER5_UPPER_NIBBLE(val)        (((u32)(u8)(val) << 24) >> 28)
#define UPPER5_AUTH_RELOAD_CTX()        ((DwcAuthWork *)(DAT_0211dbd8[2]))
#define UPPER5_NEXT_CLIENT_MSG_REC(rec) ((Qr2Rec *)((u8 *)(rec) + sizeof(Qr2ClientMsgEntry)))
#define UPPER5_NEXT_HEADER_WORK(http)   ((DwcHttpWork *)((u8 *)(http) + sizeof(DwcHttpHeaderPair)))

typedef u8 *volatile Upper5VolatileBytePtr;

/* ---- Constants ---- */
#define GPI_XFER_BUF_SIZE               0x40
#define GPI_XFER_FIELD_COUNT            3
#define GPI_XFER_MSG_KIND               2
#define GPI_STRZCPY_ASSERT_DEST_LINE    0x2f
#define GPI_STRZCPY_ASSERT_SRC_LINE     0x30
#define GBUCKET_DOFIND_ASSERT_LINE      0x150

#define GSTATS_SOCK_INVALID             (-1)
#define GSTATS_SHUTDOWN_BOTH            2
#define GSTATS_BUCKET_TYPE_INT          0
#define GSTATS_BUCKET_TYPE_DOUBLE       1
#define GSTATS_BUCKET_TYPE_STRING       2
#define GSTATS_KEY_BUF_SIZE             0x40

#define GTI2_WRITE_USHORT_ASSERT_LINE   0x2e
#define GTI2_CONN_STATE_AWAITING_ACCEPT 1
#define GTI2_CONN_STATE_AWAITING_REPLY  4
#define GTI2_CONN_STATE_CONNECTED       5
#define GTI2_CONN_STATE_CLOSING         6
#define GTI2_CONN_STATE_CLOSED          7
#define GTI2_APP_MSG_TYPE_DISCONNECT    2
#define GTI2_PKT_TYPE_ACCEPT            4
#define GTI2_PKT_TYPE_CLOSE             6
#define GTI2_PKT_TYPE_KEEPALIVE         7
#define GTI2_PKT_HEADER_OVERHEAD        7
#define GTI2_RESEND_TIMEOUT_MS          1000u
#define GTI2_PENDING_ACK_TIMEOUT_MS     100u
#define GTI2_SOCKADDR_LEN               8
#define GTI2_LOOPBACK_IPV4              0x0100007f

#define NATNEG_AF_INET                  2
#define NATNEG_SOCKADDR_LEN             8
#define NATNEG_SOCK_ERROR               (-1)

#define QR2_STATE_CHANGE_INTERVAL_MS    10000u
#define QR2_KEY_LIST_MAX                254
#define QR2_KEY_VALUE_MIN               1
#define QR2_KEY_VALUE_MAX               254
#define QR2_BUFFER_CAPACITY             0x578
#define QR2_LOCAL_IP_CACHE_MAX          5
#define QR2_BASE64_UPPER_END            26u
#define QR2_BASE64_LOWER_END            52u
#define QR2_BASE64_DIGIT_END            62u
#define QR2_BASE64_PLUS_VAL             62u
#define QR2_BASE64_SLASH_VAL            63u
#define QR2_KEY_TYPE_SERVER             0
#define QR2_KEY_TYPE_PLAYER             1
#define QR2_KEY_TYPE_TEAM               2
#define QR2_CLIENT_MSG_SLOTS            200
#define QR2_CLIENT_MSG_TIMEOUT_MS       4000u
#define QR2_COUNTRY_KEY_INDEX           0x1f

#define GOA_SBOX_SIZE                   256
#define GOA_INIT_ROTOR                  1
#define GOA_INIT_RATCHET                3
#define GOA_INIT_AVALANCHE              5
#define GOA_INIT_LAST_PLAIN             7
#define GOA_INIT_LAST_CIPHER            11

#define SB_QUERY_EVENT_DONE             2
#define SB_STR_TABLE_ELEM_SIZE          8
#define SB_STR_TABLE_BUCKETS            100
#define SB_STR_TABLE_CHAINS             2
#define SB_EXCLUDED_KEY_COUNT           2u
#define SB_LIST_EVENT_ADDED             0
#define SB_LIST_EVENT_REMOVED           2
#define SB_RELEASE_STR_ASSERT_LINE      0x13e
#define SB_HASH_ASCII_LIMIT             0x80
#define SB_HASH_MULTIPLIER              0x9ccf9319u
#define SB_PKT_FLAG_PRIVATE_IP          2u
#define SB_PKT_FLAG_ICMP_IP             8u
#define SB_PKT_FLAG_NONSTANDARD_PORT    16u
#define SB_PKT_FLAG_PRIVATE_PORT        32u
#define SB_PKT_MIN_LEN                  5
#define SB_PKT_PORT_LEN                 2
#define SB_LIST_STATE_IDLE              0
#define SB_LIST_STATE_CONNECTING        1
#define SB_LIST_STATE_RECEIVING         2
#define SB_LIST_STATE_WAITING           3

#define DWC_AC_SUBBUF_WORK              1u
#define DWC_AC_SUBBUF_SLOT0             2u
#define DWC_AC_SUBBUF_WCM               4u
#define DWC_AC_SUBBUF_SLOT2             8u
#define DWC_AC_SUBBUF_SCAN              16u
#define DWC_AC_STATE_IDLE               0
#define DWC_AC_STATE_SCAN_INIT          3
#define DWC_AC_STATE_SCAN_FOUND         5
#define DWC_AC_STATE_SCAN_FAILED        6
#define DWC_AC_STATE_CONNECT_STEP7      7
#define DWC_AC_STATE_CONNECT_STEP8      8
#define DWC_AC_STATE_DISCONN_OK         9
#define DWC_AC_STATE_CONNECTED_MIN      10
#define DWC_AC_STATE_DISCONN_FAIL       11
#define DWC_AC_STATE_CONNECT_WAIT       12
#define DWC_AC_STATE_CONNECTED_MAX      16
#define DWC_AC_STATE_CONNECT_ERR        17
#define DWC_AC_STATE_ERROR              18
#define DWC_AC_AP_TYPE_A                4
#define DWC_AC_AP_TYPE_B                8
#define DWC_AC_AP_KEY_LEN               10
#define DWC_AC_WCM_ERR_ALREADY          (-39)
#define DWC_AC_ERR_INIT_0               (-10)
#define DWC_AC_ERR_INIT_1               (-9)
#define DWC_AC_ERR_INIT_2               (-8)
#define DWC_AC_ERR_INIT_3               (-7)
#define DWC_AC_FREESPOT_MODE_A          0
#define DWC_AC_FREESPOT_MODE_B          6
#define DWC_AC_FREESPOT_PREFIX_LEN      8
#define DWC_AC_CHANNEL_SCAN_FLAG        0x200000
#define DWC_AC_AP_CONNECT_STATUS_CODE   4
#define DWC_AC_ERR_CONNECT_START        2

#define DWC_BM_NETMASK_BITS             32
#define DWC_BM_ALL_ONES                 0xffffffffu
#define DWC_BM_SHARED_HDR_LEN           8u
#define DWC_BM_SHARED_KEY_LEN           10u
#define DWC_BM_SHA1_INPUT_LEN           24u
#define DWC_BM_SHA1_SLICE_OFFSET        3
#define DWC_BM_SHA1_SLICE_LEN           13u
#define DWC_BM_WCM_STATE_CLEANUP        3
#define DWC_BM_WCM_RESULT_BUSY          2
#define DWC_BM_ALLOC_TYPE               1
#define DWC_BM_CONFIG_BUF_SIZE          0x790

#define DWC_ACC_FRIEND_TYPE_EMPTY       1u
#define DWC_ACC_FRIEND_TYPE_KEY         2u
#define DWC_ACC_FRIEND_TYPE_GS          3u
#define DWC_ACC_PROFILE_BIT_VALID       4u
#define DWC_ACC_KEY_METHOD_COUNT        2
#define DWC_ACC_BASE32_BITS_PER_CHAR    5
#define DWC_ACC_BASE32_MASK             31u
#define DWC_ACC_CRC32_POLY              0xedb88320u
#define DWC_ACC_USERDATA_CRC_LEN        0x3cu
#define DWC_ACC_USERDATA_FLAG_DIRTY     1u
#define DWC_ACC_FRIEND_DATA_BYTES       12u

#define DWC_AUTH_STATE_UNINIT           22u
#define DWC_HTTP_STATE_ACTIVE           0xffu
#define DWC_HTTP_SSL_CFG_SIZE           0x64
#define DWC_HTTP_CERT_A_SIZE            0xb68u
#define DWC_HTTP_CERT_B_SIZE            0x5eau
#define DWC_HTTP_MAX_HEADERS            32
#define DWC_NETCHECK_ERR_ABORTED        (-7)

/* ---- Shared struct layouts ---- */

typedef struct GbucketLookupKey {
    s32 key;                            /* +0x00 */
    u8 _pad04[0x10];                    /* +0x04..+0x13 */
} GbucketLookupKey;

typedef struct GbucketSet {
    void *table;                        /* +0x00 */
} GbucketSet;

typedef struct GstatsSocketGlobals {
    s32 secret_key;                     /* +0x00 */
    s32 init_timeout;                   /* +0x04 */
    s32 sock;                           /* +0x08 */
} GstatsSocketGlobals;

typedef struct GstatsGame {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    void *buckets;                      /* +0x0c */
} GstatsGame;

typedef struct GstatsGlobalState {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    s32 init_state;                     /* +0x0c */
    GstatsGame *current_game;           /* +0x10 */
    s32 connected;                      /* +0x14 */
    u8 _pad18[0x10];                    /* +0x18..+0x27 */
    void *game_list;                    /* +0x28 */
} GstatsGlobalState;

typedef s32 *(*GstatsBucketIntFn)(void *buckets, const char *name, void *value_ptr);
typedef s64 *(*GstatsBucketDoubleFn)(void *buckets, const char *name, void *value_ptr);
typedef const char *(*GstatsBucketStrFn)(void *buckets, const char *name, const char *value);

typedef struct Gti2Buffer {
    u8 *buffer;                         /* +0x00 */
    s32 size;                           /* +0x04 */
    s32 len;                            /* +0x08 */
} Gti2Buffer;

typedef struct Gti2Callbacks {
    void *entries[4];                   /* +0x00..+0x0f */
} Gti2Callbacks;

typedef struct Gti2Socket {
    s32 sock;                           /* +0x00 */
    u32 ip;                             /* +0x04 */
    u32 port;                           /* +0x08 */
    void *connections;                  /* +0x0c */
    void *closed_connections;           /* +0x10 */
    s32 close_pending;                  /* +0x14 */
    s32 error;                          /* +0x18 */
    s32 callback_level;                 /* +0x1c */
    u8 _pad20[0x24];                    /* +0x20..+0x43 */
    s32 magic_header_len;               /* +0x44 */
} Gti2Socket;

typedef struct Gti2OutgoingMsg {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    u32 last_send_time;                 /* +0x0c */
} Gti2OutgoingMsg;

typedef struct Gti2Connection {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    Gti2Socket *socket;                 /* +0x08 */
    s32 state;                          /* +0x0c */
    s32 initiated;                      /* +0x10 */
    s32 free_at_accept;                 /* +0x14 */
    u8 _pad18[0x0c];                    /* +0x18..+0x23 */
    s32 callback_level;                 /* +0x24 */
    Gti2Callbacks callbacks;            /* +0x28..+0x37 */
    u8 _pad38[0x28];                    /* +0x38..+0x5f */
    void *outgoing_messages;            /* +0x60 */
    u8 _pad64[0x24];                    /* +0x64..+0x87 */
    u32 last_send_time;                 /* +0x88 */
    u32 _pad8c;                         /* +0x8c */
    s32 pending_ack;                    /* +0x90 */
    u32 pending_ack_time;               /* +0x94 */
} Gti2Connection;

typedef struct GsSockAddrIn {
    u8 len;                             /* +0x00 */
    u8 family;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    u32 addr;                           /* +0x04 */
} GsSockAddrIn;

typedef struct GsIpv4Bytes {
    u8 octets[4];                       /* +0x00..+0x03 */
} GsIpv4Bytes;

typedef union GsIpv4Addr {
    s32 word;                           /* +0x00 */
    GsIpv4Bytes bytes;                  /* +0x00..+0x03 */
} GsIpv4Addr;

typedef struct GsHostent {
    void *reserved[3];                  /* +0x00..+0x0b */
    GsIpv4Addr **addr_list;             /* +0x0c */
} GsHostent;

typedef struct NatNegNegotiator {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    s32 cookie;                         /* +0x08 */
} NatNegNegotiator;

typedef struct Qr2ClientMsgEntry {
    s32 active;                         /* +0x00 */
    u32 _pad04;                         /* +0x04 */
    u32 timestamp;                      /* +0x08 */
    u32 _pad0c;                         /* +0x0c */
} Qr2ClientMsgEntry;

typedef struct Qr2Rec {
    u8 _pad000[0xac];                   /* +0x000..+0x0ab */
    u32 last_heartbeat;                 /* +0x0ac */
    u32 _pad0b0;                        /* +0x0b0 */
    s32 user_state_changed;             /* +0x0b4 */
    u32 _pad0b8;                        /* +0x0b8 */
    s32 listed_state;                   /* +0x0bc */
    u8 _pad0c0[0x58];                   /* +0x0c0..+0x117 */
    Qr2ClientMsgEntry client_msgs[200]; /* +0x118..+0xd97 */
} Qr2Rec;

typedef struct Qr2KeyBuffer {
    u8 keys[256];                       /* +0x000..+0x0ff */
    s32 num_keys;                       /* +0x100 */
} Qr2KeyBuffer;

typedef struct Qr2Buffer {
    char data[0x578];                   /* +0x000..+0x577 */
    s32 len;                            /* +0x578 */
} Qr2Buffer;

typedef struct GoaCryptState {
    u8 cards[256];                      /* +0x000..+0x0ff */
    u8 rotor;                           /* +0x100 */
    u8 ratchet;                         /* +0x101 */
    u8 avalanche;                       /* +0x102 */
    u8 last_plain;                      /* +0x103 */
    u8 last_cipher;                     /* +0x104 */
} GoaCryptState;

typedef struct SbQueryNode {
    u8 _pad00[0x24];                    /* +0x00..+0x23 */
    struct SbQueryNode *next;           /* +0x24 */
} SbQueryNode;

typedef struct SbQueryQueue {
    SbQueryNode *head;                  /* +0x00 */
    SbQueryNode *tail;                  /* +0x04 */
    s32 count;                          /* +0x08 */
} SbQueryQueue;

typedef struct SbQueryEngine {
    u32 _pad00;                         /* +0x00 */
    s32 max_updates;                    /* +0x04 */
    u32 _pad08[2];                      /* +0x08..+0x0f */
    s32 active_count;                   /* +0x10 */
    SbQueryQueue pending_list;          /* +0x14..+0x1f */
    u32 _pad20[9];                      /* +0x20..+0x43 */
    void (*list_callback)(struct SbQueryEngine *, s32, void *, void *); /* +0x44 */
    void *instance;                     /* +0x48 */
} SbQueryEngine;

typedef struct SbStringEntry {
    const char *text;                   /* +0x00 */
    s32 ref_count;                      /* +0x04 */
} SbStringEntry;

typedef struct SbServer {
    u32 _pad00[6];                      /* +0x00..+0x17 */
    void *key_table;                    /* +0x18 */
} SbServer;

typedef struct SbExcludedKeyTable {
    const char *names[2];               /* +0x00..+0x07 */
} SbExcludedKeyTable;

typedef struct SbServerBrowser {
    u8 _pad00[0x4c];                    /* +0x00..+0x4b */
    u8 server_list_embed[4];            /* +0x4c */
} SbServerBrowser;

typedef struct SbKeyUpdateMsg {
    char text[256];                     /* +0x000..+0x0ff */
    s32 key_type;                       /* +0x100 */
} SbKeyUpdateMsg;

typedef struct SbServerList {
    s32 state;                          /* +0x000 */
    void *servers;                      /* +0x004 */
    void *popular_values;               /* +0x008 */
    u8 _pad00c[0x78];                   /* +0x00c..+0x083 */
    const char *key_list[0xff];         /* +0x084..+0x47f */
    s32 num_keys;                       /* +0x480 */
    u8 _pad484[4];                      /* +0x484..+0x487 */
    void (*list_callback)(struct SbServerList *, s32, void *, void *); /* +0x488 */
    u8 _pad48c[8];                      /* +0x48c..+0x493 */
    void *instance;                     /* +0x494 */
    u8 _pad498[0x214];                  /* +0x498..+0x6ab */
    u16 default_query_port;             /* +0x6ac */
    u8 _pad6ae[0x12a];                  /* +0x6ae..+0x7d7 */
    void *dead_list;                    /* +0x7d8 */
} SbServerList;

typedef struct DwcAcWork {
    u32 (*alloc_fn)(u32 mask, void *ctx);                    /* +0x00 */
    void (*free_fn)(u32 mask, void *ptr, u32 size);          /* +0x04 */
    u8 alloc_mask;                                           /* +0x08 */
    u8 state;                                                /* +0x09 */
    u8 _pad0a[0x0a];                                         /* +0x0a..+0x13 */
    u8 active_slot_info;                                     /* +0x14 */
    u8 mapped_ap_index;                                      /* +0x15 */
    u8 max_state;                                            /* +0x16 */
    u8 ap_type;                                              /* +0x17 */
    u8 ap_key[10];                                           /* +0x18..+0x21 */
    u8 option_flag;                                          /* +0x22 */
} DwcAcWork;

typedef struct DwcAcBeaconInfo {
    u8 _pad00[0x0c];                    /* +0x00..+0x0b */
    char ssid[0x20];                    /* +0x0c..+0x2b */
} DwcAcBeaconInfo;

typedef struct DwcAcApEntry {
    u8 bssid_flag;                      /* +0x00 */
    u8 ssid_len_b;                      /* +0x01 */
    u8 channel;                         /* +0x02 */
    u8 ssid_len;                        /* +0x03 */
    char ssid[0x20];                    /* +0x04..+0x23 */
} DwcAcApEntry;

typedef struct DwcAcScanFlagEntry {
    u8 info;                            /* +0x00 */
    u8 _unk01[2];                       /* +0x01..+0x02 */
    u8 _pad_bits : 7;                   /* +0x03 bits 0..6 */
    u8 checked : 1;                     /* +0x03 bit 7 */
} DwcAcScanFlagEntry;

typedef struct DwcAcScanWork {
    u8 _pad000[0x300];                  /* +0x000..+0x2ff */
    DwcAcApEntry ap_entries[1];         /* +0x300..+0x323 */
    u8 _pad324[0x120];                  /* +0x324..+0x443 */
    DwcAcScanFlagEntry scan_flags[0x200]; /* +0x444..+0xc43 */
    u8 _padc44[0x6c];                   /* +0xc44..+0xcaf */
    u32 scan_tick_lo;                   /* +0xcb0 */
    u32 scan_tick_hi;                   /* +0xcb4 */
    u8 _padcb8[0x53];                   /* +0xcb8..+0xd0a */
    u8 retry_lo : 4;                    /* +0xd0b bits 0..3 */
    u8 retry_count : 4;                 /* +0xd0b bits 4..7 */
    u8 mode : 4;                        /* +0xd0c bits 0..3 */
    u8 _mode_hi : 4;                    /* +0xd0c bits 4..7 */
    u8 ap_index;                        /* +0xd0d */
    u8 _pad_d0e[3];                     /* +0xd0e..+0xd10 */
    s8 scan_channel;                    /* +0xd11 */
    u8 ap_count;                        /* +0xd12 */
    u8 selected_idx;                    /* +0xd13 */
    u8 _pad_d14;                        /* +0xd14 */
    u8 scan_done_flag;                  /* +0xd15 */
    u16 found_ap_mask;                  /* +0xd16 */
} DwcAcScanWork;

typedef struct DwcBmSha1Work {
    u8 digest[20];                      /* +0x00..+0x13 */
    u32 context[22];                    /* +0x14..+0x6b */
} DwcBmSha1Work;

typedef struct DwcBmWcmWork {
    u8 _pad0000[0x1a90];                /* +0x0000..+0x1a8f */
    s32 state;                          /* +0x1a90 */
} DwcBmWcmWork;

typedef struct DwcBmWorkState {
    s32 *config_buf;                    /* +0x00 */
    void *wcm_buf;                      /* +0x04 */
    s32 active_flag;                    /* +0x08 */
} DwcBmWorkState;

typedef struct DwcAccLoginId {
    u32 words[3];                       /* +0x00..+0x0b */
} DwcAccLoginId;

typedef struct DwcAccFriendData {
    u32 words[3];                       /* +0x00..+0x0b */
} DwcAccFriendData;

typedef struct DwcAccUserData {
    s32 size;                           /* +0x00 */
    DwcAccFriendData pseudo_id;         /* +0x04..+0x0f */
    DwcAccLoginId authentic_id;         /* +0x10..+0x1b */
    u32 gs_profile_id;                  /* +0x1c */
    u32 flag;                           /* +0x20 */
    u32 gamecode;                       /* +0x24 */
    u8 _pad28[0x14];                    /* +0x28..+0x3b */
    u32 crc32;                          /* +0x3c */
} DwcAccUserData;

typedef struct DwcAuthWork {
    u8 _pad0000[0x1004];                /* +0x0000..+0x1003 */
    u32 state;                          /* +0x1004 */
    u8 _pad1008[0x208];                 /* +0x1008..+0x120f */
    void (*free_fn)(const char *tag, void *ptr, u32 size); /* +0x1210 */
    u8 _pad1214[0x100];                 /* +0x1214..+0x1313 */
    void *http_ctx;                     /* +0x1314 */
    u8 _pad1318[0xc0];                  /* +0x1318..+0x13d7 */
    u8 mutex[0x18];                     /* +0x13d8..+0x13ef */
} DwcAuthWork;

typedef struct DwcHttpHeaderPair {
    char *label;                        /* +0x00 */
    char *value;                        /* +0x04 */
} DwcHttpHeaderPair;

typedef struct DwcHttpBuffer {
    char *base;                         /* +0x00 */
    char *cursor;                       /* +0x04 */
    char *end;                          /* +0x08 */
    u32 size;                           /* +0x0c */
} DwcHttpBuffer;

typedef struct DwcHttpWork {
    u8 _pad0000[0x1000];                /* +0x0000..+0x0fff */
    u8 state;                           /* +0x1000 */
    u8 _pad1001[0x0f];                  /* +0x1001..+0x100f */
    void *(*alloc_fn)(const char *tag, u32 size);          /* +0x1010 */
    void (*free_fn)(const char *tag, void *ptr, u32 size); /* +0x1014 */
    u8 _pad1018[0x120];                 /* +0x1018..+0x1137 */
    u8 ssl_cfg[0x3c];                   /* +0x1138..+0x1173 */
    u32 cert_a_size;                    /* +0x1174 */
    void *cert_a_ptr;                   /* +0x1178 */
    u32 _pad117c;                       /* +0x117c */
    u32 cert_b_size;                    /* +0x1180 */
    void *cert_b_ptr;                   /* +0x1184 */
    u8 _pad1188[0x844];                 /* +0x1188..+0x19cb */
    void *src_cert_a;                   /* +0x19cc */
    void *src_cert_b;                   /* +0x19d0 */
    u8 _pad19d4[0x64];                  /* +0x19d4..+0x1a37 */
    DwcHttpHeaderPair headers[32];      /* +0x1a38..+0x1b37 */
    u8 thread_obj[0x6c];                /* +0x1b38..+0x1ba3 */
    s32 thread_active;                  /* +0x1ba4 */
    u8 _pad1ba8[0x50];                  /* +0x1ba8..+0x1bf7 */
    u8 mutex[0x18];                     /* +0x1bf8..+0x1c0f */
    s32 abort_flag;                     /* +0x1c10 */
} DwcHttpWork;

typedef struct DwcNetcheckCtrl {
    u8 _pad0000[0x1004];                /* +0x0000..+0x1003 */
    s32 result;                         /* +0x1004 */
    u8 _pad1008[0x114];                 /* +0x1008..+0x111b */
    u8 thread_obj[0x6c];                /* +0x111c..+0x1187 */
    s32 thread_active;                  /* +0x1188 */
} DwcNetcheckCtrl;

typedef struct DwcNetcheckGlobals {
    DwcNetcheckCtrl *ctrl;              /* +0x00 */
    u32 _pad04[4];                      /* +0x04..+0x13 */
    DwcHttpWork *http;                  /* +0x14 */
} DwcNetcheckGlobals;

/* ---- Global symbol bridges ---- */
#define g_GpiXferKeyStr                 D_020fe4d8
#define g_GpiXferScanFmt                D_020fe4e0
#define g_GpiAssertDestExpr             D_020fe568
#define g_GpiAssertUtilFile             D_020fe578
#define g_GpiAssertStrzcpyFunc          D_020fe53c
#define g_GpiAssertSrcExpr              D_020fe588
#define g_GbucketDefaultSets            D_0211d084
#define g_GbucketAssertSetExpr          D_020fe668
#define g_GbucketAssertFile             D_020fe66c
#define g_GbucketAssertDoFindFunc       D_020fe644
#define g_GstatsSocketState             D_020fe694
#define g_GstatsXorKey                  DAT_020fe694
#define g_GstatsState                   D_0211d094
#define g_GstatsTeamKeyFmt              D_020fe77c
#define g_GstatsPlayerKeyFmt            D_020fe784
#define g_Gti2AssertBufExpr             D_020fe854
#define g_Gti2AssertBufFile             D_020fe848
#define g_Gti2AssertWriteUShortFunc     D_020fe814
#define g_Gti2EmptyString               D_020feb24
#define g_NatNegArray                   DAT_0211d744
#define g_NatNegList                    D_0211d744
#define g_Qr2DefaultRec                 D_020feb98
#define g_Qr2LocalIpCount               DAT_0211da48
#define g_Qr2LocalIpCache               DAT_0211da4c
#define g_Qr2RegisteredKeys             D_020ffb78
#define g_Qr2RegionKeyName              D_020ffbf8
#define g_SbStringTableSlots            D_0211dba0
#define g_SbStrTokCursor                DAT_0211dba0
#define g_SbExcludedKeys                D_020f5f34
#define g_SbAssertValExpr               D_02100094
#define g_SbAssertListFile              D_021000a0
#define g_SbAssertReleaseStrFunc        D_02100008
#define g_SbEmptyString                 D_02100090
#define g_SbLowerAsciiTable             D_020eb958
#define g_DwcAcWorkPtrs                 D_0211dbb4
#define g_DwcAcSubBuffers               DAT_0211dbb4
#define g_DwcAcFreespotPrefix           D_020f5f44
#define g_DwcAcBroadcastMac             D_020ec174
#define g_DwcAcWildcardSsid             D_020ec17c
#define g_DwcAcConnectStage             D_02108880
#define g_DwcBmSharedApMagic            DAT_021001c0
#define g_DwcBmWcmWork                  D_0211dbc8
#define g_DwcBmState                    D_0211dbcc
#define g_DwcBmPtrs                     DAT_0211dbcc
#define g_DwcAccBase32Alphabet          DAT_021001e0
#define g_DwcAuthPtrs                   D_0211dbd8
#define g_DwcAuthSlots                  DAT_0211dbd8
#define g_DwcAuthFreeTag                D_02100268
#define g_DwcHttpAllocBufTag            DAT_021005ac
#define g_DwcHttpFreeLabelTag           DAT_02100698
#define g_DwcHttpFreeValueTag           DAT_021006b4
#define g_DwcNetcheckGlobals            D_0211dbfc

extern const char D_020fe4d8[];
extern const char D_020fe4e0[];
extern const char D_020fe568[];
extern const char D_020fe578[];
extern const char D_020fe53c[];
extern const char D_020fe588[];
extern GbucketSet *D_0211d084[];
extern const char D_020fe668[];
extern const char D_020fe66c[];
extern const char D_020fe644[];
extern GstatsSocketGlobals D_020fe694;
extern s8 *DAT_020fe694;
extern GstatsGlobalState D_0211d094;
extern const char D_020fe77c[];
extern const char D_020fe784[];
extern const char D_020fe854[];
extern const char D_020fe848[];
extern const char D_020fe814[];
extern const char D_020feb24[];
extern void *DAT_0211d744;
extern void *D_0211d744;
extern Qr2Rec *D_020feb98;
extern s32 DAT_0211da48;
extern GsIpv4Bytes DAT_0211da4c[];
extern const char *D_020ffb78[];
extern const char *D_020ffbf8;
extern void *D_0211dba0[];
extern s8 *DAT_0211dba0;
extern const SbExcludedKeyTable D_020f5f34;
extern const char D_02100094[];
extern const char D_021000a0[];
extern const char D_02100008[];
extern const char D_02100090[];
extern const u8 D_020eb958[];
extern DwcAcWork *D_0211dbb4[];
extern void *DAT_0211dbb4[];
extern const char D_020f5f44[];
extern const u32 D_020ec174;
extern const u32 D_020ec17c;
extern s32 D_02108880;
extern const u8 DAT_021001c0[];
extern DwcBmWcmWork *D_0211dbc8;
extern DwcBmWorkState D_0211dbcc;
extern void *DAT_0211dbcc[];
extern const char DAT_021001e0[];
extern DwcAuthWork * volatile D_0211dbd8[];
extern u32 DAT_0211dbd8[];
extern const char D_02100268[];
extern const char DAT_021005ac[];
extern const char DAT_02100698[];
extern const char DAT_021006b4[];
extern DwcNetcheckGlobals D_0211dbfc;

/* ---- External callee bridges ---- */
#define Upper5_AssertFail               FUN_02000edc
#define Upper5_MemCpy                   FUN_020014d4
#define Upper5_MemCmp                   FUN_020015ac
#define Upper5_StrLen                   FUN_02003c70
#define Upper5_StrCpy                   FUN_02003c8c
#define Upper5_StrNCpy                  FUN_02003d54
#define Upper5_StrCmp                   FUN_02003e24
#define Upper5_StrNCmp                  FUN_02003f38
#define Upper5_SslConfigure             FUN_02023f70
#define Upper5_WcmIsBusy                FUN_02027b9c
#define Upper5_GetHostByName            FUN_0202820c
#define Upper5_WcmConnectAsync          FUN_020284ac
#define Upper5_WcmGetPhase              FUN_02028620
#define Upper5_WcmCleanup               FUN_02053dbc
#define Upper5_Sha1Init                 FUN_020577bc
#define Upper5_Sha1Update               FUN_020577fc
#define Upper5_Sha1Finish               FUN_020578c4
#define Upper5_Crc32InitTable           FUN_0205fdd8
#define Upper5_Crc32Calc                FUN_0205fea4
#define Upper5_MiCpuFill8               FUN_020656b8
#define Upper5_MiCpuCopy8               FUN_02065774
#define Upper5_SprintfStrInt            FUN_02066274
#define Upper5_OsWakeupOrKillThread     FUN_02066998
#define Upper5_OsLockMutex              FUN_0206719c
#define Upper5_OsUnlockMutex            FUN_02067220
#define Upper5_OsGetTick                FUN_02067e0c
#define Upper5_Sscanf3                  FUN_0206bfa0
#define GsArray_Free                    FUN_020c6de0
#define GsArray_GetLength               FUN_020c6e0c
#define GsArray_Nth                     FUN_020c6e10
#define GsArray_Append                  FUN_020c6e28
#define GsArray_DeleteAt                FUN_020c6eb8
#define GsArray_RemoveAt                FUN_020c6eec
#define GsArray_Clear                   FUN_020c6ff4
#define GsTable_New                     FUN_020c70b8
#define GsTable_Free                    FUN_020c718c
#define GsTable_Enter                   FUN_020c7228
#define GsTable_Remove                  FUN_020c7290
#define GsTable_Lookup                  FUN_020c72f8
#define GsTable_Map2                    FUN_020c73a0
#define GsSocket_Close                  FUN_020c7478
#define GsSocket_Shutdown               FUN_020c7488
#define GsSocket_SendTo                 FUN_020c7540
#define GsSocket_GetSockName            FUN_020c7574
#define GsSocket_InetAddr               FUN_020c7590
#define GsSocket_GetLocalHost           FUN_020c76cc
#define GsSocket_IsPublicIp             FUN_020c7724
#define GsSocket_ShutdownSystem         FUN_020c7820
#define GsTime_CurrentMs                FUN_020c7824
#define GsMem_Free                      FUN_020c7bec
#define Gpi_HandleTransferOp            FUN_020d1664
#define Gpi_ValueForKey                 FUN_020d191c
#define Gbucket_SetValue                FUN_020d1bd4
#define Gstats_CloseGameInternal        FUN_020d25c8
#define Gstats_TranslatePlayerIndex     FUN_020d2648
#define Gstats_TranslateTeamIndex       FUN_020d2668
#define Gti2_SendConnectedCallback      FUN_020d2cf0
#define Gti2_SendClosedCallback         FUN_020d2e00
#define Gti2_ConnectionThink            FUN_020d33a8
#define Gti2_ReadShortBE                FUN_020d37a4
#define Gti2_SendAppMessage             FUN_020d37d0
#define Gti2_HandleUnrecognizedMsg      FUN_020d3828
#define Gti2_SendPingCallback           FUN_020d3850
#define Gti2_SendControlPacket          FUN_020d4584
#define Gti2_SendEmptyAck               FUN_020d4640
#define Gti2_SendRejectPacket           FUN_020d4828
#define Gti2_SendPendingAck             FUN_020d49b4
#define Gti2_SendEndpointLookup         FUN_020d4ab0
#define Gti2_ResendMessage              FUN_020d4b14
#define Gti2_FreeConnectionObject       FUN_020d4ee4
#define Gti2_SocketSendRaw              FUN_020d4f50
#define NatNeg_ThinkNegotiator          FUN_020d5e9c
#define Qr2_CheckSendHeartbeat          FUN_020d6548
#define Qr2_CheckSendKeepAlive          FUN_020d65a8
#define Qr2_AppendKeyGroup              FUN_020d6b08
#define Qr2_SendHeartbeat               FUN_020d7568
#define SbQueryQueue_PopFront           FUN_020d79ec
#define SbQueryEngine_BeginUpdate       FUN_020d7a50
#define SbQueryEngine_ProcessSockets    FUN_020d7e90
#define SbQueryEngine_CheckTimeouts     FUN_020d7f88
#define SbStringEntry_Compare           FUN_020d8078
#define SbStringEntry_Free              FUN_020d8084
#define SbServer_Free                   FUN_020d80f4
#define SbServer_GetNextLink            FUN_020d8298
#define SbString_Hash                   FUN_020d85e8
#define SbServerList_SendKeyUpdate      FUN_020d8e54
#define SbServerList_PushDeadServer     FUN_020d8fc8
#define SbString_Intern                 FUN_020d90c8
#define SbServerList_ThinkReceiving     FUN_020da518
#define SbServerList_SendMessage        FUN_020da5c4
#define SbServerList_SendNatNegCookie   FUN_020da680
#define SbServerList_ThinkIdle          FUN_020da6f8
#define DwcAc_StartConnectInternal      FUN_020daab8
#define DwcAc_CleanupWork               FUN_020dabc4
#define DwcAc_GetStatus                 FUN_020dad04
#define DwcAc_SetErrorAndStatus         FUN_020dad18
#define DwcAc_GetInitSubState           FUN_020dad30
#define DwcAc_MapApIndex                FUN_020dada0
#define DwcAc_ScanStep7                 FUN_020db324
#define DwcAc_ScanStep8                 FUN_020db3f0
#define DwcAc_CheckConnectResult        FUN_020db71c
#define DwcAc_GetStep4Status            FUN_020db87c
#define DwcAc_GetConnectErrorCode       FUN_020db884
#define DwcAc_GetFinalStatus            FUN_020db89c
#define DwcAc_AdvanceScanStep           FUN_020db958
#define DwcAc_BuildApList               FUN_020dbaf4
#define DwcAc_SelectNextChannel         FUN_020dbd90
#define DwcAc_SetWmChannelMask          FUN_020dc2ac
#define DwcAc_PrepareConnectParams      FUN_020dc540
#define DwcBm_DecodeRecord              FUN_020dc740
#define DwcBm_GetWcmWorkSize            FUN_020dcc3c
#define DwcAcc_GetFriendKeyRaw          FUN_020dd1f8
#define DwcAcc_GetGsProfileId           FUN_020dd208
#define DwcAcc_SetDataLow               FUN_020dd230
#define DwcAcc_GetFlags                 FUN_020dd234
#define DwcAcc_GetFriendType            FUN_020dd244
#define DwcAcc_SetFriendType            FUN_020dd2e0
#define DwcAcc_BuildFriendKey           FUN_020dd3a0
#define DwcAcc_HasAuthenticId           FUN_020dd6b8
#define DwcAuth_Abort                   FUN_020ddaf4
#define DwcHttp_Destroy                 FUN_020decec
#define DwcHttp_Base64Decode            FUN_020e03ac
#define DwcMem_Alloc                    FUN_020e05ac
#define DwcMem_Free                     FUN_020e05d8

extern void FUN_02000edc(const void *expr, const void *file, const void *func, s32 line);
extern void *FUN_020014d4(void *dst, const void *src, s32 len);
extern s32 FUN_020015ac(const void *lhs, const void *rhs, u32 len);
extern s32 FUN_02003c70(const char *str);
extern char *FUN_02003c8c(char *dst, const char *src);
extern s32 FUN_02003e24(const char *lhs, const char *rhs);
extern void FUN_02023f70(void *ssl_cfg);
extern s32 FUN_02027b9c(void);
extern GsHostent *FUN_0202820c(const char *hostname);
extern s32 FUN_020284ac(void *wcm_buf);
extern s32 FUN_02028620(void);
extern s32 FUN_02053dbc(void *wcm_buf);
extern void FUN_020577bc(void *ctx);
extern void FUN_020577fc(void *ctx, const void *data, u32 len);
extern void FUN_020578c4(void *digest, void *ctx);
extern void FUN_0205fdd8(u32 *table, u32 poly);
extern u32 FUN_0205fea4(u32 *table, const void *data, u32 len);
extern s32 FUN_02066274(char *dst, const char *fmt, const char *name, s32 idx);
extern void FUN_02066998(void *thread);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern u64 FUN_02067e0c(void);
extern s32 FUN_0206bfa0(const char *src, const char *fmt, s32 *a0, s32 *a1, s32 *a2);
extern void FUN_020c6de0(void *array);
extern s32 FUN_020c6e0c(void *array);
extern void *FUN_020c6e10(void *array, s32 index);
extern void FUN_020c6e28(void *array, const void *elem);
extern void FUN_020c6eb8(void *array, s32 index);
extern void FUN_020c6eec(void *array, s32 index);
extern void FUN_020c6ff4(void *array);
extern void *FUN_020c70b8(s32 elem_size, s32 num_buckets, s32 num_chains, void *hash_fn, void *cmp_fn, void *free_fn);
extern void FUN_020c718c(void *table);
extern s32 FUN_020c7228(void *table, const void *elem);
extern void FUN_020c7290(void *table, const void *elem);
extern void *FUN_020c72f8(void *table, const void *key);
extern s32 FUN_020c73a0(void *table, void *map_fn, void *arg);
extern void FUN_020c7478(s32 sock);
extern void FUN_020c7488(s32 sock, s32 how);
extern s32 FUN_020c7540(s32 sock, const void *data, s32 len, s32 flags, const void *addr, s32 addr_len);
extern s32 FUN_020c7574(s32 sock, void *addr, s32 *addr_len);
extern s32 FUN_020c7590(const char *addr_str);
extern GsHostent *FUN_020c76cc(void);
extern s32 FUN_020c7724(const void *ip_ptr);
extern void FUN_020c7820(void);
extern u64 FUN_020c7824(void);
extern void FUN_020c7bec(void *ptr);
extern s32 FUN_020d1664(void *conn, s32 *xfer_info, s32 profile, s32 kind, s32 arg4);
extern s32 FUN_020d191c(const char *input, const char *key, char *out_buf, s32 max_len);
extern void *FUN_020d1bd4(void *buckets, const char *name, s32 type, const void *value);
extern void FUN_020d25c8(void);
extern s32 FUN_020d2648(GstatsGame *game, s32 team_index);
extern s32 FUN_020d2668(GstatsGame *game, s32 player_index);
extern s32 FUN_020d2cf0(Gti2Connection *conn, s32 result, const void *msg, s32 len);
extern void FUN_020d2e00(Gti2Connection *conn, s32 reason);
extern s32 FUN_020d33a8(Gti2Connection *conn, u32 now);
extern s32 FUN_020d37a4(const void *buf, s32 offset);
extern s32 FUN_020d37d0(Gti2Connection *conn, s32 msg_type, s32 msg_arg);
extern s32 FUN_020d3828(Gti2Connection *conn);
extern s32 FUN_020d3850(Gti2Connection *conn, s32 ping_time);
extern s32 FUN_020d4584(Gti2Connection *conn, s32 pkt_type, s32 payload_len, s32 *out_sent);
extern s32 FUN_020d4640(Gti2Connection *conn);
extern void FUN_020d4828(Gti2Connection *conn, const char *msg, s32 len);
extern s32 FUN_020d49b4(Gti2Connection *conn, u32 elapsed);
extern s32 FUN_020d4ab0(Gti2Connection *conn);
extern s32 FUN_020d4b14(Gti2Connection *conn, Gti2OutgoingMsg *msg);
extern void FUN_020d4ee4(Gti2Connection *conn);
extern s32 FUN_020d4f50(Gti2Socket *sock, u32 ip, u16 port, const void *data, s32 len);
extern void FUN_020d5e9c(NatNegNegotiator *neg);
extern void FUN_020d6548(Qr2Rec *rec);
extern void FUN_020d65a8(Qr2Rec *rec);
extern void FUN_020d6b08(void *rec, void *buf, s32 key_type, s32 a3, s32 a4);
extern void FUN_020d7568(Qr2Rec *rec, s32 state_changed);
extern void *FUN_020d79ec(SbQueryQueue *queue);
extern void FUN_020d7a50(SbQueryEngine *engine, void *server);
extern void FUN_020d7e90(SbQueryEngine *engine, s32 max_ms);
extern void FUN_020d7f88(SbQueryEngine *engine);
extern s32 FUN_020d8078(const void *lhs, const void *rhs);
extern void FUN_020d8084(void *entry);
extern void FUN_020d80f4(void **server_ptr);
extern void *FUN_020d8298(void *server);
extern s32 FUN_020d85e8(const char *str);
extern void FUN_020d8e54(void *list, s32 key_id, SbKeyUpdateMsg msg);
extern void FUN_020d8fc8(SbServerList *list, void *server);
extern const char *FUN_020d90c8(void *unused_list, const char *str);
extern s32 FUN_020da518(SbServerList *list);
extern s32 FUN_020da5c4(void *list, s32 ip, u16 port, const void *data, s32 len);
extern s32 FUN_020da680(void *list, s32 ip, u16 port, s32 cookie);
extern s32 FUN_020da6f8(SbServerList *list);
extern s32 FUN_020daab8(s32 a0, s32 a1, s32 a2);
extern void FUN_020dabc4(void);
extern u8 FUN_020dad04(void);
extern void FUN_020dad18(s32 err_code);
extern s32 FUN_020dad30(void);
extern u8 FUN_020dada0(u32 ap_idx);
extern s32 FUN_020db324(void *scan_work);
extern s32 FUN_020db3f0(void *scan_work);
extern void FUN_020db71c(u8 *state_ptr);
extern s32 FUN_020db87c(void);
extern s32 FUN_020db884(void *ac_work);
extern s32 FUN_020db89c(void *ac_work);
extern s32 FUN_020db958(s32 step);
extern s32 FUN_020dbaf4(DwcAcScanWork *scan_work);
extern s8 FUN_020dbd90(s32 arg);
extern void FUN_020dc2ac(const void *bssid, const void *ssid, s32 channel, s32 flag);
extern void FUN_020dc540(void *ac_work, s32 ap_slot, void *wcm_buf);
extern void FUN_020dc740(const void *src, void *dst);
extern s32 FUN_020dcc3c(void);
extern u64 FUN_020dd1f8(const DwcAccFriendData *record);
extern u32 FUN_020dd208(const DwcAccFriendData *record);
extern void FUN_020dd230(DwcAccFriendData *record, u32 value);
extern u32 FUN_020dd234(const DwcAccFriendData *record);
extern u32 FUN_020dd244(const DwcAccFriendData *record);
extern void FUN_020dd2e0(DwcAccFriendData *record, s32 friend_type);
extern u64 FUN_020dd3a0(s32 pid, u32 salt, u32 method);
extern s32 FUN_020dd6b8(const DwcAccUserData *user_data);
extern void FUN_020ddaf4(void);
extern void FUN_020decec(void *http_ctx);
extern u32 FUN_020e03ac(const char *src, s32 src_len, char *dst, u32 dst_cap);
extern void *FUN_020e05ac(s32 alloc_type, s32 size);
extern void FUN_020e05d8(s32 alloc_type, void *ptr, u32 size);

/* ---- Batch 18B function symbol bridges (120 Thumb functions) ---- */

/* GameSpy GP / GPI & GBucket */
#define Gpi_HandleXferMessage           FUN_020d16c4
#define Gpi_StrZCpy                     FUN_020d183c
#define Gbucket_DoFind                  FUN_020d1f70

/* GameSpy GStats */
#define Gstats_CloseConnection          FUN_020d1fb0
#define Gstats_XorEncode                FUN_020d20e0
#define Gstats_BucketIntOp              FUN_020d2688
#define Gstats_BucketDoubleOp           FUN_020d26c8
#define Gstats_BucketStringOp           FUN_020d270c
#define Gstats_TeamIntOp                FUN_020d2744
#define Gstats_TeamDoubleOp             FUN_020d277c
#define Gstats_TeamStringOp             FUN_020d27bc
#define Gstats_PlayerIntOp              FUN_020d27f4
#define Gstats_PlayerDoubleOp           FUN_020d282c
#define Gstats_PlayerStringOp           FUN_020d286c

/* GameSpy GT2 Transport */
#define Gti2_BufferWriteUShort          FUN_020d2af0
#define Gti2_AcceptConnection           FUN_020d321c
#define Gti2_RejectConnection           FUN_020d3258
#define Gti2_ConnectionSendData         FUN_020d3288
#define Gti2_ResendUnackedMessages      FUN_020d3314
#define Gti2_CheckPendingAck            FUN_020d3358
#define Gti2_CloseConnection            FUN_020d33f0
#define Gti2_ConnectionCleanup          FUN_020d3424
#define Gti2_HandleAcceptMessage        FUN_020d3b78
#define Gti2_HandleCloseMessage         FUN_020d3bf4
#define Gti2_HandlePingResponse         FUN_020d3fb0
#define Gti2_HandleRejectMessage        FUN_020d40dc
#define Gti2_SendAcceptPacket           FUN_020d47e8
#define Gti2_SendClosePacket            FUN_020d487c
#define Gti2_SendKeepAlivePacket        FUN_020d48bc
#define Gti2_FreeSocketInternal         FUN_020d4d60
#define Gti2_ConnectionThinkCallback    FUN_020d50a0
#define Gti2_ProcessConnections         FUN_020d50d8
#define Gti2_NormalizeMessageArgs       FUN_020d52c8
#define Gti2_GetLocalIp                 FUN_020d52f8
#define Gti2_GetSocketPort              FUN_020d5334

/* GameSpy NATNeg */
#define NatNeg_FindNegotiator           FUN_020d5774
#define NatNeg_RemoveNegotiator         FUN_020d5808
#define NatNeg_SendPacket               FUN_020d5880
#define NatNeg_GetLocalIp               FUN_020d58b4
#define NatNeg_GetSocketPort            FUN_020d58f0
#define NatNeg_ResolveHostIp            FUN_020d5d34
#define NatNeg_ThinkAll                 FUN_020d6054

/* GameSpy QR2 & GOA Crypt */
#define Qr2_Think                       FUN_020d651c
#define Qr2_SendStateChanged            FUN_020d6674
#define Qr2_KeyBufferAdd                FUN_020d6724
#define Qr2_BufferAddString             FUN_020d6770
#define Qr2_CacheLocalIps               FUN_020d67b4
#define Qr2_EncodeBase64Char            FUN_020d686c
#define Qr2_BuildFullKeyList            FUN_020d6cb0
#define Qr2_ExpireClientMessages        FUN_020d7250
#define Qr2_IsReservedKeyName           FUN_020d7790
#define GoaCrypt_InitDefaultState       FUN_020d7848

/* GameSpy ServerBrowsing */
#define SbQueryQueue_Remove             FUN_020d7a08
#define SbQueryEngine_PumpPending       FUN_020d7fdc
#define SbQueryEngine_Think             FUN_020d8004
#define SbStringEntry_Hash              FUN_020d806c
#define SbStringTable_GetOrCreate       FUN_020d8090
#define SbServer_AddKeyValue            FUN_020d810c
#define SbServer_IsValidKey             FUN_020d829c
#define SbStrTok_Next                   FUN_020d82d4
#define ServerBrowser_SendMessageToIp   FUN_020d8a48
#define ServerBrowser_SendNatNegToIp    FUN_020d8a80
#define ServerBrowser_SendKeyUpdate     FUN_020d8b48
#define SbServerList_AppendServer       FUN_020d8f18
#define SbServerList_FindServer         FUN_020d8f44
#define SbServerList_RemoveServer       FUN_020d8ff0
#define SbServerList_FreeDeadServers    FUN_020d903c
#define SbServerList_Clear              FUN_020d9074
#define SbServer_ReleaseKeyString       FUN_020d910c
#define SbString_HashCaseInsensitive    FUN_020d92fc
#define SbBuffer_WriteString            FUN_020d9408
#define SbBuffer_WriteU32               FUN_020d9450
#define SbServerList_ReleaseKeyList     FUN_020d97c8
#define SbServerList_FreePopularValues  FUN_020d9800
#define SbServer_CalcPacketSize         FUN_020d9930
#define SbServer_ParseAddressAndPort    FUN_020d9a44
#define SbServerList_Think              FUN_020da7d4

/* DWC 3.1 Plus AC */
#define DwcAc_GetApInfo                 FUN_020daa14
#define DwcAc_ProcessState              FUN_020daa48
#define DwcAc_StartConnect              FUN_020daa78
#define DwcAc_AllocSubBuffer            FUN_020dab60
#define DwcAc_FreeSubBuffer             FUN_020dab88
#define DwcAc_GetSubBuffer              FUN_020dac74
#define DwcAc_UpdateState               FUN_020dacb8
#define DwcAc_ProcessScanStep           FUN_020db2f8
#define DwcAc_IsWcmIdle                 FUN_020db7d0
#define DwcAc_GetConnectStatus          FUN_020db814
#define DwcAc_MapInitStateError         FUN_020db848
#define DwcAc_CheckFreespotSsid         FUN_020db9d4
#define DwcAc_AppendFreespotEntry       FUN_020dba0c
#define DwcAc_FindUncheckedApIndex      FUN_020dbc1c
#define DwcAc_StartChannelScan          FUN_020dbe88
#define DwcAc_AdvanceScanRetry          FUN_020dbf48
#define DwcAc_CheckScanComplete         FUN_020dc264
#define DwcAc_StartApConnect            FUN_020dc3d4
#define DwcAc_PollDisconnectState       FUN_020dc518

/* DWC 3.1 Plus BM */
#define DwcBm_PrefixToNetmaskBE         FUN_020dc60c
#define DwcBm_DecodeSharedApKey         FUN_020dc6ec
#define DwcBm_ComputeSha1Slice          FUN_020dc7d0
#define DwcBm_CleanupWcm                FUN_020dcca4
#define DwcBm_AllocWorkBuffers          FUN_020dce70
#define DwcBm_FreeWorkBuffers           FUN_020dd0c8

/* DWC 3.1 Plus Account */
#define DwcAcc_IsValidProfileBits       FUN_020dd270
#define DwcAcc_VerifyFriendKeyCrc       FUN_020dd410
#define DwcAcc_ExtractFriendKeyPid      FUN_020dd43c
#define DwcAcc_EncodeBase32             FUN_020dd4e4
#define DwcAcc_VerifyUserDataCrc        FUN_020dd6e8
#define DwcAcc_CommitUserData           FUN_020dd788
#define DwcAcc_GetFriendPid             FUN_020dd83c
#define DwcAcc_ExportFriendData         FUN_020dd8b8

/* DWC 3.1 Plus Auth / HTTP / NetCheck */
#define DwcAuth_Destroy                 FUN_020ddb54
#define DwcAuth_GetStateLocked          FUN_020ddbb0
#define DwcHttp_AbortRequest            FUN_020de90c
#define DwcHttp_InitSslConfig           FUN_020de9ac
#define DwcHttp_AllocBuffer             FUN_020defb8
#define DwcHttp_FindHeaderValue         FUN_020df414
#define DwcHttp_DecodeHeaderValue       FUN_020df450
#define DwcHttp_CopyHeaderValue         FUN_020df484
#define DwcHttp_FreeHeaderPairs         FUN_020df4b0
#define DwcNetcheck_Abort               FUN_020df62c

/* ---- Internal cross-target prototypes ---- */
extern s32 FUN_020d2688(GstatsGame *game, const char *name, GstatsBucketIntFn op, s32 value, ...);
extern s64 FUN_020d26c8(GstatsGame *game, const char *name, GstatsBucketDoubleFn op, s64 value, s32 extra);
extern const char *FUN_020d270c(GstatsGame *game, const char *name, GstatsBucketStrFn op, const char *value, s32 extra);
extern void FUN_020d3424(Gti2Connection *conn, ...);
extern s32 FUN_020d47e8(Gti2Connection *conn);
extern s32 FUN_020d487c(Gti2Connection *conn);
extern s32 FUN_020d50a0(Gti2Connection **conn_ptr, const u32 *now_ptr);
extern void FUN_020d52c8(const char **msg_ptr, s32 *len_ptr);
extern void FUN_020d7250(Qr2Rec *rec);
extern void FUN_020d7fdc(SbQueryEngine *engine);
extern void FUN_020d806c(SbStringEntry *entry);
extern void *FUN_020d8090(void *unused_list);
extern void FUN_020d903c(SbServerList *list);
extern void FUN_020d910c(void *unused_list, const char *str);
extern void *FUN_020dac74(u32 mask);
extern void FUN_020dacb8(u8 new_state);
extern s32 FUN_020db848(u32 init_state);
extern s32 FUN_020dbf48(DwcAcScanWork *scan_work);
extern s32 FUN_020dd410(u64 friend_key, u32 gamecode, u32 method);
extern s32 FUN_020dd43c(u64 friend_key, u32 gamecode);
extern void FUN_020de90c(DwcHttpWork *http);
extern const char *FUN_020df414(DwcHttpWork *http, const char *header_name);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V5_H */
