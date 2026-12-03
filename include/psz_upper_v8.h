/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 19D readable layer (0x020d1664..0x020df6b4):
 *   - GameSpy GP / GPI Presence & GBucket (0x020d1664..0x020d1f0c)
 *   - GameSpy GStats Persistent Storage (0x020d2110..0x020d28a4)
 *   - GameSpy GT2 Transport (0x020d2b30..0x020d514c)
 *   - GameSpy NATNeg NAT Negotiation (0x020d57b4..0x020d5d84)
 *   - GameSpy QR2 Query & Reporting & GOA Crypt (0x020d6548..0x020d7900)
 *   - GameSpy ServerBrowsing (0x020d7be8..0x020da680)
 *   - DWC 3.1 Plus AC / BM / Account / Auth / HTTP / NetCheck (0x020da9a8..0x020df6b4)
 */
#ifndef PSZ_UPPER_V8_H
#define PSZ_UPPER_V8_H

#include <psz_core.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER8_TO_S8(val)               ((s8)(val))
#define UPPER8_TO_U8(val)               ((u8)(val))
#define UPPER8_TO_U16(val)              ((u16)(val))
#define UPPER8_TO_S32(val)              ((s32)(val))
#define UPPER8_TO_U32(val)              ((u32)(val))
#define UPPER8_TO_DOUBLE(val)           ((double)(val))
#define UPPER8_TO_FLOAT(val)            ((float)(val))
#define UPPER8_AS_S8_PTR(ptr)           ((s8 *)(ptr))
#define UPPER8_AS_CHAR_PTR(ptr)         ((char *)(ptr))
#define UPPER8_AS_S32_PTR(ptr)          ((s32 *)(ptr))
#define UPPER8_AS_U8_PTR(ptr)           ((u8 *)(ptr))
#define UPPER8_AS_DOUBLE_PTR(ptr)       ((double *)(ptr))
#define UPPER8_AS_VOID_PTR(val)         ((void *)(val))
#define UPPER8_PTR_TO_S32(ptr)          ((s32)(ptr))
#define UPPER8_AS_SCANNED_AP_REC(ptr)   ((DwcAcScannedApRecord *)(ptr))
#define UPPER8_BOOL_SELECT(cond)        ((cond) ? 1 : 0)
#define UPPER8_IS_DIGIT_ASCII(ch) \
    (((ch) < 0 || (ch) >= 0x80) ? 0 : (g_Upper8CtypeTable[(ch)] & UPPER8_CTYPE_DIGIT))
#define UPPER8_BSWAP32_U32(val) \
    ((((val) >> 24) & 0x000000ffu) | (((val) >> 8) & 0x0000ff00u) | \
     (((val) << 8) & 0x00ff0000u) | (((val) << 24) & 0xff000000u))
#define UPPER8_BSWAP32_BYTE_U32(val) \
    ((u8)((val) >> 24) | (((val) >> 8) & 0xff00u) | \
     (((val) << 8) & 0xff0000u) | (((val) << 24) & 0xff000000u))
#define UPPER8_COPY_U32_BYTES(dst_ptr, src_ptr) \
    do { \
        u8 *_d = (u8 *)(dst_ptr); \
        const u8 *_s = (const u8 *)(src_ptr); \
        _d[0] = _s[0]; _d[1] = _s[1]; _d[2] = _s[2]; _d[3] = _s[3]; \
    } while (0)
#define UPPER8_COPY_U16_BYTES(dst_ptr, src_ptr) \
    do { \
        u8 *_d = (u8 *)(dst_ptr); \
        const u8 *_s = (const u8 *)(src_ptr); \
        _d[0] = _s[0]; _d[1] = _s[1]; \
    } while (0)
#define UPPER8_BASE64_OFFSET(ch, base, off) \
    ((s32)(((ch) - (base)) & 0xffffffffffffffffULL) + (off))
#define UPPER8_TICKS_TO_MS(ticks) \
    (((ticks) << 6) / 0x82eaULL)
#define UPPER8_TICKS_TO_SEC(ticks) \
    (((ticks) << 6) / 0x01ff6210ULL)
#define UPPER8_AC_SCAN_FLAG_AT(work, idx) \
    (((DwcAcScanWork *)((char *)(work) + (idx) * 4))->scan_flags[0].info)
#define UPPER8_AC_RSSI_SCORE(hdr) \
    (((hdr)->rssi_flags & 2) ? (u32)(u8)((hdr)->rssi_flags >> 2) \
                             : (u32)(u8)(((s32)(hdr)->rssi_flags >> 2) + 25))
#define UPPER8_QR2_RECENT_KEY_AT(rec, off) \
    (*(s32 *)((char *)(rec) + (off) + 216))
#define UPPER8_QR2_REC_BYTE_PTR(rec)    ((char *)(rec))
#define UPPER8_QR2_DEREF_KEY216(ptr)    (*(s32 *)((ptr) + 216))
#define UPPER8_AC_AP_FIRST_SSID(scan_ptr) \
    ((char *)(scan_ptr) + 0x47c)
#define UPPER8_AC_AP_SSID_LEN(scan_ptr) \
    (((DwcAcScannedApRecord *)((scan_ptr)->ap_bss))->ssid_len)
#define UPPER8_AC_AP_NEXT_VIEW(scan_ptr) \
    ((DwcAcScanWork *)((char *)(scan_ptr) + DWC_AC_BSS_DESC_SIZE))
#define UPPER8_SB_SORT_KEY(list_ptr)    ((list_ptr)->sort_key)

/* ---- Constants ---- */
#define UPPER8_CTYPE_DIGIT              8

/* GP / GPI & GBucket */
#define GPI_XFER_REPLY_BUF_SIZE         0x20
#define GPI_XFER_REPLY_CMD              0xc9
#define GPI_XFER_PROTO_VERSION          1
#define GPI_CONNECT_ERR_CODE            5
#define GPI_CONNECT_ERR_RESULT          3
#define GPI_CONNECT_STATUS_PENDING      0
#define GPI_CONNECT_STATUS_FAILED       3
#define GPI_CONNECT_STATUS_CONNECTED    4
#define GPI_PASS_BUF_SIZE               0x20
#define GPI_PASS_XOR_SEED               0x79707367
#define GPI_PASS_RAND_MAX               0xff
#define GBUCKET_ASSERT_NEW_LINE         0x75
#define GBUCKET_TYPE_INT                0
#define GBUCKET_TYPE_DOUBLE             1
#define GBUCKET_TYPE_STRING             2

/* GStats */
#define GSTATS_KEY_TMP_BUF_SIZE         256
#define GSTATS_KEY_VAL_STRIDE_SHIFT     8
#define GSTATS_DELIM_BACKSLASH          '\\'
#define GSTATS_FINAL_TAG_LEN            7
#define GSTATS_FINAL_MIN_TAIL           6
#define GSTATS_TAG_PAUTHR_LEN           8
#define GSTATS_TAG_GETPIDR_LEN          9
#define GSTATS_TAG_GETPDR_LEN           8
#define GSTATS_TAG_SETPDR_LEN           8
#define GSTATS_ABORT_MSG_LEN            15
#define GSTATS_TOKEN_LEN                0x20
#define GSTATS_TOKEN_PIVOT_CHAR         0x4f

/* GT2 Transport */
#define GTI2_BUF_ASSERT_WRITE_LINE      0x40
#define GTI2_BUF_ASSERT_START_LINE      0x4f
#define GTI2_BUF_ASSERT_SHORTEN_LINE    0x50
#define GTI2_CB_ASSERT_SOCKERR_LINE     0x1b
#define GTI2_CB_ASSERT_CLOSED_LINE      0xba
#define GTI2_CB_ASSERT_PING_LINE        0xd9
#define GTI2_MSG_ASSERT_END_LINE        0x536
#define GTI2_CHALLENGE_LEN              0x20
#define GTI2_STATE_AWAITING_SRV_CHAL    0
#define GTI2_STATE_AWAITING_ACCEPT      1
#define GTI2_STATE_AWAITING_CLI_CHAL    2
#define GTI2_STATE_AWAITING_CLI_RESP    3
#define GTI2_STATE_AWAITING_REPLY       4
#define GTI2_STATE_CONNECTED            5
#define GTI2_STATE_CLOSING              6
#define GTI2_STATE_CLOSED               7
#define GTI2_CONNECT_RESULT_REJECTED    2
#define GTI2_CONNECT_RESULT_TIMED_OUT   6
#define GTI2_INCOMING_TIMEOUT_MS        60000u
#define GTI2_PING_PACKET_LEN            8
#define GTI2_PING_TAG_LEN               4
#define GTI2_MSG_APP_RELIABLE           0
#define GTI2_MSG_CLIENT_CHALLENGE       1
#define GTI2_MSG_SERVER_CHALLENGE       2
#define GTI2_MSG_CLIENT_RESPONSE        3
#define GTI2_MSG_REJECT                 5
#define GTI2_REL_HDR_OVERHEAD           7
#define GTI2_CHALLENGE_OVERHEAD         0x27
#define GTI2_SRV_CHAL_OVERHEAD          0x47
#define GTI2_PROTO_VDP                  2
#define GTI2_VDP_HDR_ACK                5
#define GTI2_VDP_HDR_NACK               7
#define GTI2_VDP_HDR_CLOSED             3
#define GTI2_MAGIC_LEN                  2
#define GTI2_PKT_ACK                    0x64
#define GTI2_PKT_NACK                   0x65
#define GTI2_PKT_CLOSED                 0x68
#define GTI2_ADDR_STR_BUF_STRIDE        0x16

/* NATNeg */
#define NATNEG_REC_SIZE                 0x54
#define NATNEG_ARRAY_GROW               4
#define NATNEG_STATE_COMPLETED          3
#define NATNEG_STATE_CONNECT_ACK        5
#define NATNEG_ACK_RETRY_MS             1000
#define NATNEG_ACK_MAX_RETRIES          5

/* QR2 & GOA Crypt */
#define QR2_RECV_BUF_MAX                0xff
#define QR2_SOCKADDR_LEN                8
#define QR2_SHUTDOWN_STATE_VAL          2
#define QR2_SOCK_INVALID                (-1)
#define QR2_CHALLENGE_BUF_SIZE          0x44
#define QR2_CHALLENGE_MAX_LEN           0x41
#define QR2_RC4_SBOX_SIZE               256
#define QR2_RECENT_KEY_COUNT            10
#define QR2_CLIENT_MSG_SLOTS            200
#define QR2_KEEPALIVE_PKT_TYPE          8
#define QR2_BUFFER_CAPACITY             0x578
#define GOA_SBOX_SIZE                   0x100
#define GOA_KEYRAND_MAX_TRIES           11

/* ServerBrowsing */
#define SB_QUERY_TIMEOUT_MS             2500u
#define SB_FLAG_HAS_FULL_RULES          0x04
#define SB_FLAG_FINAL_FULL              0x41
#define SB_FLAG_FINAL_BASIC             0x42
#define SB_FLAG_CLEAR_QUERYING          0xf3
#define SB_FLAG_TIMED_OUT               0x10
#define SB_FLAG_CLEAR_TIMEOUT_BITS      0xd3
#define SB_ASSERT_GETSTR_LINE           0x99
#define SB_KEY_DELIM                    '\\'
#define SB_BROWSER_STRUCT_SIZE          0x840
#define SB_CHALLENGE_LEN                8
#define SB_CHALLENGE_CHAR_MOD           0x5d
#define SB_CHALLENGE_CHAR_BASE          0x21
#define SB_CHALLENGE_PIVOT              0x4f
#define SB_SLIST_STATE_DISCONNECTED     1
#define SB_SEND_ERR_SOCKET              3
#define SB_DELETE_SERVER_MIN_LEN        6
#define SB_DELETE_SERVER_ERR_SHORT      4
#define SB_NATNEG_PACKET_LEN            10

/* DWC AC / BM / Account / Auth / HTTP / NetCheck */
#define DWC_AC_SUBBUF_WORK              0x01
#define DWC_AC_SUBBUF_SLOT0             0x02
#define DWC_AC_SUBBUF_WCM               0x04
#define DWC_AC_SUBBUF_SLOT2             0x08
#define DWC_AC_SUBBUF_SCAN              0x10
#define DWC_AC_WORK_SIZE                0x24
#define DWC_AC_SLOT0_SIZE               0x2300
#define DWC_AC_WCM_SIZE                 0x58
#define DWC_AC_SLOT2_SIZE               0x0c
#define DWC_AC_SCAN_SIZE                0xd18
#define DWC_AC_MANUAL_CFG_SIZE          0xf0
#define DWC_AC_SSID_MAX_LEN             0x20
#define DWC_AC_WEP_KEY_40_LEN           5
#define DWC_AC_WEP_KEY_104_LEN          13
#define DWC_AC_WEP_KEY_128_LEN          16
#define DWC_AC_AP_HOTSPOT_TYPE          6
#define DWC_AC_AP_FREESPOT_TYPE         7
#define DWC_AC_BSS_DESC_SIZE            0xc0
#define DWC_AC_WCM_EVENT_DISCONNECT     5
#define DWC_AC_WCM_EVENT_SCAN           7
#define DWC_AC_CHANNEL_MAX              13
#define DWC_AC_SCAN_INTERVAL_MS         300ULL
#define DWC_AC_SCAN_FLAG_ACTIVE         0x200000
#define DWC_AC_DHCP_TIMEOUT_SEC         10
#define DWC_AC_NETCHECK_OK_CODE         0x0b
#define DWC_AC_ERR_BASE_PHASE_LT10_3    0xffff3864u
#define DWC_AC_ERR_BASE_PHASE_LT10_4    0xffff3800u
#define DWC_AC_ERR_BASE_PHASE_LT10_OTH  0xffff379cu
#define DWC_AC_ERR_BASE_PHASE_LT13      0xffff34e0u
#define DWC_AC_ERR_BASE_STATUS_0        0xffff3cb0u
#define DWC_AC_ERR_BASE_STATUS_NEG1     0xffff347cu
#define DWC_AC_ERR_BASE_STATUS_NEG2     0xffff3418u
#define DWC_AC_ERR_BASE_STATUS_NEG3     0xffff33b4u
#define DWC_AC_ERR_BASE_STATUS_NEG4     0xffff30f8u
#define DWC_AC_ERR_BASE_STATUS_NEG5     0xffff3094u
#define DWC_AC_ERR_BASE_STATUS_NEG6     0xffff3030u

#define DWC_BM_CRC16_POLY               0xa001
#define DWC_BM_WCM_STATE_READY          2
#define DWC_BM_SCAN_ENTRY_SIZE          0x78
#define DWC_BM_SCAN_BSS_SIZE            0x70
#define DWC_BM_SCAN_MAX_ENTRIES         0x10
#define DWC_BM_SCAN_ALL_BYTES           0x780

#define DWC_ACC_FRIEND_CODE_DIGITS      12
#define DWC_ACC_USERDATA_SIZE           0x40
#define DWC_ACC_USERDATA_CRC_LEN        0x3c
#define DWC_ACC_CRC32_POLY              0xedb88320u
#define DWC_ACC_CRC32_TABLE_BYTES       0x400

#define DWC_AUTH_THREAD_STACK_SIZE      0x1000
#define DWC_AUTH_THREAD_PRIO            16
#define DWC_AUTH_RESULT_BYTES           452
#define DWC_AUTH_STATUS_MIN             20000
#define DWC_AUTH_STATUS_MAX             30000
#define DWC_AUTH_STATUS_FALLBACK        0x5206u
#define DWC_AUTH_STATUS_ERR_THRESHOLD   20100

#define DWC_HTTP_CONTENT_LEN_BUF        8
#define DWC_HTTP_CONTENT_LEN_MAX        7
#define DWC_HTTP_CRLFCRLF_LEN           4
#define DWC_HTTP_THREAD_STACK_SIZE      0x1000
#define DWC_HTTP_HEADER_SLOTS           0x20
#define DWC_HTTP_WORK_SIZE              0x1c14
#define DWC_HTTP_REQ_HEADROOM           0x400

#define DWC_NETCHECK_STACK_SIZE         0x1000
#define DWC_NETCHECK_THREAD_PRIO        0x10

/* ---- Shared struct layouts ---- */

/* GBucket */
typedef struct GbucketSet {
    void *table;                        /* +0x00 */
} GbucketSet;

typedef struct GbucketGlobals {
    s32 initialized;                    /* +0x00 */
    GbucketSet *current_set;            /* +0x04 */
} GbucketGlobals;

typedef struct GbucketDoubleWords {
    s32 lo;                             /* +0x00 */
    s32 hi;                             /* +0x04 */
} GbucketDoubleWords;

typedef struct Gbucket {
    char *name;                         /* +0x00 */
    s32 type;                           /* +0x04 */
    s32 sample_count;                   /* +0x08 */
    union {
        s32 int_val;                    /* +0x0c */
        void *ptr_val;                  /* +0x0c */
        GbucketDoubleWords dbl_words;   /* +0x0c..+0x13 */
    } value;
} Gbucket;                              /* 0x14 (20) bytes */

/* GStats */
typedef struct GstatsGlobalState {
    void *persist_callbacks;            /* +0x00 */
    u8 _pad04[0x1c];                    /* +0x04..+0x1f */
    s32 key_buf_toggle;                 /* +0x20 */
} GstatsGlobalState;

typedef struct GstatsPersistCbEntry {
    s32 profile_id;                     /* +0x00 */
    s32 data_type;                      /* +0x04 */
    s32 index;                          /* +0x08 */
} GstatsPersistCbEntry;

typedef struct GstatsAbortMsg {
    char bytes[16];                     /* +0x00..+0x0f */
} GstatsAbortMsg;

/* GT2 Transport */
typedef struct Gti2Buffer {
    u8 *buffer;                         /* +0x00 */
    s32 size;                           /* +0x04 */
    s32 len;                            /* +0x08 */
} Gti2Buffer;

typedef struct Gti2Connection Gti2Connection;
typedef struct Gti2Socket Gti2Socket;

typedef struct Gti2ConnCallbacks {
    void *connected;                                        /* +0x00 */
    void *received;                                         /* +0x04 */
    void (*closed)(Gti2Connection *conn, void *reason);     /* +0x08 */
    void (*ping)(Gti2Connection *conn, s32 latency);        /* +0x0c */
} Gti2ConnCallbacks;

struct Gti2Socket {
    s32 sock;                           /* +0x00 */
    u32 ip;                             /* +0x04 */
    u32 port;                           /* +0x08 */
    void *connections;                  /* +0x0c */
    void *closed_connections;           /* +0x10 */
    s32 close_pending;                  /* +0x14 */
    s32 error;                          /* +0x18 */
    s32 callback_level;                 /* +0x1c */
    void *connect_attempt_cb;           /* +0x20 */
    void (*socket_error_cb)(Gti2Socket *sock); /* +0x24 */
    void *send_dump_cb;                 /* +0x28 */
    void *unrecognized_msg_cb;          /* +0x2c */
    u8 _pad30[0x10];                    /* +0x30..+0x3f */
    s32 protocol_type;                  /* +0x40 */
    s32 magic_header_len;               /* +0x44 */
};

typedef struct Gti2IncomingMsg {
    s32 start;                          /* +0x00 */
    s32 len;                            /* +0x04 */
} Gti2IncomingMsg;

typedef struct Gti2OutgoingMsg {
    s32 start;                          /* +0x00 */
    s32 len;                            /* +0x04 */
    u16 serial_num;                     /* +0x08 */
    u16 _pad0a;                         /* +0x0a */
    u32 last_send_time;                 /* +0x0c */
} Gti2OutgoingMsg;

struct Gti2Connection {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    Gti2Socket *socket;                 /* +0x08 */
    s32 state;                          /* +0x0c */
    s32 initiated;                      /* +0x10 */
    s32 free_at_accept;                 /* +0x14 */
    u32 _pad18;                         /* +0x18 */
    u32 start_time;                     /* +0x1c */
    u32 timeout;                        /* +0x20 */
    s32 callback_level;                 /* +0x24 */
    Gti2ConnCallbacks callbacks;        /* +0x28..+0x37 */
    void *initial_data;                 /* +0x38 */
    s32 initial_data_len;               /* +0x3c */
    u32 _pad40;                         /* +0x40 */
    Gti2Buffer incoming_buffer;         /* +0x44..+0x4f */
    Gti2Buffer outgoing_buffer;         /* +0x50..+0x5b */
    void *incoming_messages;            /* +0x5c */
    void *outgoing_messages;            /* +0x60 */
    u16 serial_number;                  /* +0x64 */
    u16 expected_serial;                /* +0x66 */
    u8 response[0x20];                  /* +0x68..+0x87 */
    u32 last_send_time;                 /* +0x88 */
    u32 challenge_time;                 /* +0x8c */
    s32 pending_ack;                    /* +0x90 */
    u32 pending_ack_time;               /* +0x94 */
    void *send_filters;                 /* +0x98 */
    void *recv_filters;                 /* +0x9c */
};

typedef struct Gti2InAddr {
    s32 addr;                           /* +0x00 */
} Gti2InAddr;

/* NATNeg */
typedef struct NatNegPeerAddr {
    char bytes[8];                      /* +0x00..+0x07 */
} NatNegPeerAddr;

typedef struct NatNegNegotiator {
    u8 _pad00[0x08];                    /* +0x00..+0x07 */
    s32 cookie;                         /* +0x08 */
    s32 client_index;                   /* +0x0c */
    s32 state;                          /* +0x10 */
    u8 _pad14[0x10];                    /* +0x14..+0x23 */
    s32 send_retry_count;               /* +0x24 */
    s32 max_retries;                    /* +0x28 */
    s32 retry_time;                     /* +0x2c */
    u8 _pad30[0x0c];                    /* +0x30..+0x3b */
    void (*completed_cb)(s32 result, s32 sock, NatNegPeerAddr *peer, void *user_data); /* +0x3c */
    void *user_data;                    /* +0x40 */
    s32 result;                         /* +0x44 */
    s32 connected_sock;                 /* +0x48 */
    NatNegPeerAddr peer_addr;           /* +0x4c..+0x53 */
} NatNegNegotiator;                     /* 0x54 (84) bytes */

typedef struct NatNegGlobals {
    void *negotiator_list;              /* +0x00 */
    const char *matchup1_override;      /* +0x04 */
    u32 _pad08[3];                      /* +0x08..+0x13 */
    const char *matchup3_override;      /* +0x14 */
    const char *matchup2_override;      /* +0x18 */
    u32 _pad1c;                         /* +0x1c */
    u32 matchup3_ip;                    /* +0x20 */
    u32 matchup2_ip;                    /* +0x24 */
    u32 matchup1_ip;                    /* +0x28 */
} NatNegGlobals;

/* QR2 & GOA Crypt */
typedef struct Qr2Endpoint {
    u16 header;                         /* +0x00 */
    u16 port;                           /* +0x02 */
    u32 ip;                             /* +0x04 */
} Qr2Endpoint;

typedef struct Qr2ClientMsgKeyEntry {
    u8 _pad00[6];                       /* +0x00..+0x05 */
    u16 port;                           /* +0x06 */
    u32 ip;                             /* +0x08 */
    u32 key;                            /* +0x0c */
} Qr2ClientMsgKeyEntry;

typedef struct Qr2Buffer {
    char data[0x578];                   /* +0x000..+0x577 */
    s32 len;                            /* +0x578 */
} Qr2Buffer;

typedef struct Qr2Rec {
    s32 hbsock;                         /* +0x000 */
    u8 _pad004[0x40];                   /* +0x004..+0x043 */
    char secret_key[0x40];              /* +0x044..+0x083 */
    u8 instance_key[0x24];              /* +0x084..+0x0a7 */
    void (*public_addr_cb)(u32 ip, u16 port, void *user_data); /* +0x0a8 */
    u32 last_heartbeat;                 /* +0x0ac */
    u32 last_keepalive;                 /* +0x0b0 */
    s32 user_state_changed;             /* +0x0b4 */
    u32 _pad0b8;                        /* +0x0b8 */
    s32 listed_state;                   /* +0x0bc */
    u32 _pad0c0;                        /* +0x0c0 */
    s32 owns_socket;                    /* +0x0c4 */
    u32 _pad0c8;                        /* +0x0c8 */
    u8 master_addr[0x0c];               /* +0x0cc..+0x0d7 */
    s32 recent_keys[10];                /* +0x0d8..+0x0ff */
    s32 recent_key_idx;                 /* +0x100 */
    u32 public_ip;                      /* +0x104 */
    u16 public_port;                    /* +0x108 */
    u16 _pad10a;                        /* +0x10a */
    void *user_data;                    /* +0x10c */
    Qr2ClientMsgKeyEntry client_msg_keys[200]; /* +0x110..+0xd8f */
} Qr2Rec;

typedef struct GoaCryptState {
    u8 cards[256];                      /* +0x000..+0x0ff */
    u8 rotor;                           /* +0x100 */
    u8 ratchet;                         /* +0x101 */
    u8 avalanche;                       /* +0x102 */
    u8 last_plain;                      /* +0x103 */
    u8 last_cipher;                     /* +0x104 */
} GoaCryptState;

/* ServerBrowsing */
typedef struct SbKeyValuePair {
    const char *key;                    /* +0x00 */
    const char *value;                  /* +0x04 */
} SbKeyValuePair;

typedef struct SbStringRefEntry {
    const char *str;                    /* +0x00 */
    s32 ref_count;                      /* +0x04 */
} SbStringRefEntry;

typedef struct SbServer {
    u32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u8 _pad06[0x0e];                    /* +0x06..+0x13 */
    u8 flags;                           /* +0x14 */
    u8 state;                           /* +0x15 */
    u16 _pad16;                         /* +0x16 */
    void *key_table;                    /* +0x18 */
    u32 query_start_or_ping;            /* +0x1c */
} SbServer;

typedef struct SbQueryQueue {
    SbServer *head;                     /* +0x00 */
    SbServer *tail;                     /* +0x04 */
    s32 count;                          /* +0x08 */
} SbQueryQueue;

typedef struct SbQueryEngine SbQueryEngine;
struct SbQueryEngine {
    s32 query_version;                  /* +0x00 */
    s32 max_updates;                    /* +0x04 */
    SbQueryQueue active_list;           /* +0x08..+0x13 */
    SbQueryQueue pending_list;          /* +0x14..+0x1f */
    s32 sock;                           /* +0x20 */
    u32 _pad24;                         /* +0x24 */
    s32 my_local_ip;                    /* +0x28 */
    u8 _pad2c[0x14];                    /* +0x2c..+0x3f */
    s32 query_from_key;                 /* +0x40 */
    void (*list_callback)(SbQueryEngine *qe, s32 event, SbServer *server, void *instance); /* +0x44 */
    void *instance;                     /* +0x48 */
};

typedef struct SbServerList {
    s32 state;                          /* +0x000 */
    void *servers;                      /* +0x004 */
    u8 _pad008[0x4c];                   /* +0x008..+0x053 */
    s8 secret_key[0x20];                /* +0x054..+0x073 */
    s8 challenge[8];                    /* +0x074..+0x07b */
    void *recv_buf;                     /* +0x07c */
    s32 recv_len;                       /* +0x080 */
    u8 _pad084[0x400];                  /* +0x084..+0x483 */
    s32 expected_elements;              /* +0x484 */
    u8 _pad488[0x10];                   /* +0x488..+0x497 */
    char sort_key[0x208];               /* +0x498..+0x69f */
    s32 sort_ascending;                 /* +0x6a0 */
    u8 _pad6a4[0x10];                   /* +0x6a4..+0x6b3 */
    s32 master_sock;                    /* +0x6b4 */
    u8 _pad6b8[8];                      /* +0x6b8..+0x6bf */
    GoaCryptState crypt_state;          /* +0x6c0..+0x7c4 */
} SbServerList;

typedef struct SbServerBrowser SbServerBrowser;
struct SbServerBrowser {
    SbQueryEngine query_engine;         /* +0x000..+0x04b */
    u8 server_list_storage[0x7e0];      /* +0x04c..+0x82b */
    s32 disconnect_flag;                /* +0x82c */
    u32 pending_ip;                     /* +0x830 */
    u16 pending_port;                   /* +0x834 */
    u16 _pad836;                        /* +0x836 */
    void (*browser_cb)(SbServerBrowser *sb, s32 reason, SbServer *server, void *instance); /* +0x838 */
    void *instance;                     /* +0x83c */
};

/* DWC AC */
typedef struct DwcAcWork {
    void *alloc_fn;                                         /* +0x00 */
    void (*free_fn)(s32 mask, void *ptr, s32 size);         /* +0x04 */
    u8 alloc_mask;                                          /* +0x08 */
    u8 state;                                               /* +0x09 */
    u8 _pad0a[6];                                           /* +0x0a..+0x0f */
    s32 netcheck_status;                                    /* +0x10 */
    u8 active_slot_info;                                    /* +0x14 */
    u8 mapped_ap_index;                                     /* +0x15 */
    u8 max_phase;                                           /* +0x16 */
    u8 _pad17[0x0b];                                        /* +0x17..+0x21 */
    u8 error_offset;                                        /* +0x22 */
} DwcAcWork;

typedef struct DwcAcBeaconDesc {
    u16 raw_len;                        /* +0x00 */
    u16 rssi_flags;                     /* +0x02 */
    u8 _pad04[6];                       /* +0x04..+0x09 */
    u16 ssid_len;                       /* +0x0a */
    char ssid[0x20];                    /* +0x0c..+0x2b */
    u16 capability;                     /* +0x2c */
} DwcAcBeaconDesc;

typedef struct DwcAcApTableEntry {
    u8 bssid_flag;                      /* +0x00 */
    u8 ap_type;                         /* +0x01 */
    u8 channel;                         /* +0x02 */
    u8 ssid_len;                        /* +0x03 */
    char ssid[0x20];                    /* +0x04..+0x23 */
} DwcAcApTableEntry;                    /* 0x24 (36) bytes */

typedef struct DwcAcScanFlagEntry {
    u8 info;                            /* +0x00 */
    u8 ap_index;                        /* +0x01 */
    u8 link_level;                      /* +0x02 */
    u8 channel : 7;                     /* +0x03 bits 0..6 */
    u8 checked : 1;                     /* +0x03 bit 7 */
} DwcAcScanFlagEntry;

typedef struct DwcAcScannedBssSlot {
    u8 bss_data[0xc0];                  /* +0x00..+0xbf */
} DwcAcScannedBssSlot;

typedef struct DwcAcScannedApRecord {
    u8 _pad00[0x0a];                    /* +0x00..+0x09 */
    u16 ssid_len;                       /* +0x0a */
    char ssid[0xb4];                    /* +0x0c..+0xbf */
} DwcAcScannedApRecord;                 /* 0xc0 (192) bytes */

typedef struct DwcAcScanWork {
    u8 config_head[0x40];               /* +0x000..+0x03f */
    u8 manual_ssid[0x40];               /* +0x040..+0x07f */
    u8 manual_wep_key[0x66];            /* +0x080..+0x0e5 */
    u8 manual_wep_mode;                 /* +0x0e6 */
    u8 _pad0e7[0x35d];                  /* +0x0e7..+0x443 */
    DwcAcScanFlagEntry scan_flags[10];  /* +0x444..+0x46b */
    DwcAcScanFlagEntry fallback_flag;   /* +0x46c..+0x46f */
    DwcAcScannedBssSlot ap_bss[10];     /* +0x470..+0xbef */
    u8 fallback_bss[0xc0];              /* +0xbf0..+0xcaf */
    u64 scan_start_tick;                /* +0xcb0..+0xcb7 */
    u8 _padcb8[0x52];                   /* +0xcb8..+0xd09 */
    u8 wcm_startup_opt;                 /* +0xd0a */
    u8 retry_byte;                      /* +0xd0b */
    u8 mode_byte;                       /* +0xd0c */
    u8 ap_index;                        /* +0xd0d */
    u8 _pad_d0e[3];                     /* +0xd0e..+0xd10 */
    s8 scan_channel;                    /* +0xd11 */
    u8 ap_count;                        /* +0xd12 */
    u8 selected_idx;                    /* +0xd13 */
    u8 disconnect_reason;               /* +0xd14 */
    u8 scan_done_flag;                  /* +0xd15 */
    u16 found_ap_mask;                  /* +0xd16 */
} DwcAcScanWork;

typedef struct DwcAcScanWorkBits {
    u8 _pad000[0x444];                  /* +0x000..+0x443 */
    DwcAcScanFlagEntry scan_flags[24];  /* +0x444..+0x4a3 */
    u8 _pad4a4[0x02];                   /* +0x4a4..+0x4a5 */
    struct {
        u16 channel_plus1;              /* +0x00 */
        u8 _pad02[0xbe];                /* +0x02..+0xbf */
    } ap_channels[11];                  /* +0x4a6..+0xce5 */
    u8 _padce6[0x26];                   /* +0xce6..+0xd0b */
    u8 mode : 4;                        /* +0xd0c bits 0..3 */
    u8 dhcp_flag : 2;                   /* +0xd0c bits 4..5 */
    u8 mode_hi : 2;                     /* +0xd0c bits 6..7 */
    u8 _pad_d0d[5];                     /* +0xd0d..+0xd11 */
    u8 ap_count;                        /* +0xd12 */
    u8 selected_idx;                    /* +0xd13 */
} DwcAcScanWorkBits;

typedef struct DwcAcScanWorkDhcp {
    u8 _pad000[0x444];                  /* +0x000..+0x443 */
    u8 scan_flag_info;                  /* +0x444 */
    u8 _pad445[0x86b];                  /* +0x445..+0xcaf */
    u64 wait_start_tick;                /* +0xcb0..+0xcb7 */
    u8 _padcb8[0x54];                   /* +0xcb8..+0xd0b */
    u8 mode : 4;                        /* +0xd0c bits 0..3 */
    u8 skip_netcheck : 2;               /* +0xd0c bits 4..5 */
    u8 mode_hi : 2;                     /* +0xd0c bits 6..7 */
    u8 _pad_d0d[6];                     /* +0xd0d..+0xd12 */
    u8 selected_idx;                    /* +0xd13 */
} DwcAcScanWorkDhcp;

typedef struct DwcAcWcmNotify {
    s16 event_type;                     /* +0x00 */
    s16 status;                         /* +0x02 */
    s32 scan_data;                      /* +0x04 */
    s32 reason;                         /* +0x08 */
} DwcAcWcmNotify;

/* DWC BM */
typedef struct DwcBmScanEntry {
    s32 valid;                          /* +0x00 */
    u16 link_level;                     /* +0x04 */
    u8 bss_data[0x72];                  /* +0x06..+0x77 */
} DwcBmScanEntry;                       /* 0x78 (120) bytes */

typedef struct DwcBmWcmWork {
    u8 _pad0000[0x1348];                /* +0x0000..+0x1347 */
    u8 bss_entries[0x10][0x70];         /* +0x1348..+0x1a47 */
    u16 link_levels[0x20];              /* +0x1a48..+0x1a87 */
    s32 entry_count;                    /* +0x1a88 */
    u32 _pad1a8c;                       /* +0x1a8c */
    s32 state;                          /* +0x1a90 */
    s16 scan_flags;                     /* +0x1a94 */
    u8 crc16_table[0x200];              /* +0x1a96..+0x1c95 */
} DwcBmWcmWork;

/* DWC Account */
typedef struct DwcAccLoginId {
    u32 words[3];                       /* +0x00..+0x0b */
} DwcAccLoginId;

typedef struct DwcAccUserData {
    s32 size;                           /* +0x00 */
    DwcAccLoginId pseudo_id;            /* +0x04..+0x0f */
    DwcAccLoginId authentic_id;         /* +0x10..+0x1b */
    s32 gs_profile_id;                  /* +0x1c */
    u32 flag;                           /* +0x20 */
    s32 gamecode;                       /* +0x24 */
    u32 _pad28[5];                      /* +0x28..+0x3b */
    u32 crc32;                          /* +0x3c */
} DwcAccUserData;                       /* 0x40 (64) bytes */

typedef struct DwcAccConsoleIdentity {
    u64 authentic_id;                   /* +0x00 */
    u64 pseudo_id;                      /* +0x08 */
    u32 valid;                          /* +0x10 */
} DwcAccConsoleIdentity;

/* DWC Auth */
typedef struct DwcAuthResult {
    s32 status_code;                    /* +0x00 */
    u8 payload[448];                    /* +0x04..+0x1c3 */
} DwcAuthResult;                        /* 452 bytes */

typedef struct DwcAuthWork {
    u8 thread_stack[0x1000];            /* +0x0000..+0x0fff */
    u32 _pad1000[2];                    /* +0x1000..+0x1007 */
    DwcAuthResult result;               /* +0x1008..+0x11cb */
    u8 _pad11cc[0x148];                 /* +0x11cc..+0x1313 */
    s32 http_active;                    /* +0x1314 */
    u8 thread_obj[0x6c];                /* +0x1318..+0x1383 */
    s32 thread_created;                 /* +0x1384 */
    u8 _pad1388[0x50];                  /* +0x1388..+0x13d7 */
    u8 mutex[0x18];                     /* +0x13d8..+0x13ef */
    s32 abort_flag;                     /* +0x13f0 */
} DwcAuthWork;

typedef struct DwcAuthGlobals {
    s32 _pad00;                         /* +0x00 */
    s32 _pad04;                         /* +0x04 */
    DwcAuthWork *ctx;                   /* +0x08 */
} DwcAuthGlobals;

/* DWC HTTP */
typedef struct DwcHttpBuffer {
    char *base;                         /* +0x00 */
    char *cursor;                       /* +0x04 */
    char *end;                          /* +0x08 */
    s32 size;                           /* +0x0c */
} DwcHttpBuffer;

typedef struct DwcHttpWork {
    u8 thread_stack[0x1000];            /* +0x0000..+0x0fff */
    u32 _pad1000[2];                    /* +0x1000..+0x1007 */
    s32 method;                         /* +0x1008 */
    u32 _pad100c;                       /* +0x100c */
    char *(*alloc_fn)(const char *tag, s32 size);               /* +0x1010 */
    void (*free_fn)(const char *tag, void *ptr, s32 size);      /* +0x1014 */
    s32 use_ssl;                        /* +0x1018 */
    u8 _pad101c[0x108];                 /* +0x101c..+0x1123 */
    const char *host;                   /* +0x1124 */
    const char *path;                   /* +0x1128 */
    u8 _pad112c[0x8a0];                 /* +0x112c..+0x19cb */
    void *low_recv_buf;                 /* +0x19cc */
    void *low_send_buf;                 /* +0x19d0 */
    u8 _pad19d4[0x24];                  /* +0x19d4..+0x19f7 */
    DwcHttpBuffer send_buf;             /* +0x19f8..+0x1a07 */
    DwcHttpBuffer recv_buf;             /* +0x1a08..+0x1a17 */
    u8 recv_mutex[0x20];                /* +0x1a18..+0x1a37 */
    u8 headers[0x100];                  /* +0x1a38..+0x1b37 */
    u8 thread_obj[0x6c];                /* +0x1b38..+0x1ba3 */
    s32 thread_created;                 /* +0x1ba4 */
    u8 _pad1ba8[0x50];                  /* +0x1ba8..+0x1bf7 */
    u8 main_mutex[0x18];                /* +0x1bf8..+0x1c0f */
    s32 abort_flag;                     /* +0x1c10 */
} DwcHttpWork;

/* DWC NetCheck */
typedef struct DwcNetcheckCtrl {
    u8 thread_stack[0x1000];            /* +0x0000..+0x0fff */
    u8 stack_top[0x11c];                /* +0x1000..+0x111b */
    u8 thread_obj[0x6c];                /* +0x111c..+0x1187 */
    s32 thread_created;                 /* +0x1188 */
} DwcNetcheckCtrl;

/* ---- Global symbol bridges ---- */
#define g_Upper8CtypeTable              DAT_020eba58
#define g_DwcAcBroadcastBssid           DAT_020ec174
#define g_DwcAcWildcardSsid             DAT_020ec17c
#define g_GstatsAbortMsgXor             DAT_020f5c9c
#define g_GpiEmptyStr                   DAT_020fe4bc
#define g_GpiXferReplyFmt               DAT_020fe4c0
#define g_GpiConnectErrMsg              DAT_020fe5ec
#define g_GbucketAssertNewFunc          DAT_020fe64c
#define g_GbucketAssertSetExpr          DAT_020fe668
#define g_GbucketAssertFile             DAT_020fe66c
#define g_GstatsXorKeyPtr               DAT_020fe694
#define g_GstatsXorKeyPtrSym            D_020fe694
#define g_GstatsProjectAphexKey         DAT_020fe6e0
#define g_GstatsGameSpy3DKey            D_020fe6f0
#define g_GstatsBackslashStr            DAT_020fe704
#define g_GstatsTagPauthr               DAT_020fe74c
#define g_GstatsTagGetpidr              DAT_020fe758
#define g_GstatsTagGetpdr               DAT_020fe764
#define g_GstatsTagSetpdr               DAT_020fe770
#define g_Gti2AssertShortenFunc         D_020fe7d8
#define g_Gti2AssertWriteDataFunc       D_020fe7ec
#define g_Gti2AssertBufferFile          D_020fe848
#define g_Gti2AssertBufFitExpr          D_020fe878
#define g_Gti2AssertStartExpr           D_020fe89c
#define g_Gti2AssertShortenExpr         D_020fe8b4
#define g_Gti2AssertPingCbFunc          DAT_020fe8ec
#define g_Gti2AssertClosedCbFunc        DAT_020fe900
#define g_Gti2AssertSockErrCbFunc       D_020fe95c
#define g_Gti2AssertSocketExpr          D_020fe9cc
#define g_Gti2AssertCallbackFile        DAT_020fe9d4
#define g_Gti2AssertCallbackFileSym     D_020fe9d4
#define g_Gti2AssertConnExpr            DAT_020fe9fc
#define g_Gti2AssertEndRelFunc          D_020fea94
#define g_Gti2PingTimeTag               DAT_020feaac
#define g_Gti2MagicBytes                DAT_020feab4
#define g_Gti2AssertLenPosExpr          D_020feab8
#define g_Gti2AssertMessageFile         D_020feac0
#define g_Gti2AddrPortFmt               DAT_020feae4
#define g_Gti2AddrOnlyFmt               DAT_020feaec
#define g_Gti2PortOnlyFmt               DAT_020feaf0
#define g_NatNegServer1Host             DAT_020feb44
#define g_NatNegServer2Host             DAT_020feb60
#define g_NatNegServer3Host             DAT_020feb7c
#define g_Qr2CurrentRecPtr              DAT_020feb98
#define g_Qr2StaticRec                  DAT_020feb9c
#define g_Qr2PublicAddrFmt              DAT_020ff99c
#define g_SbFinalTag                    DAT_020fff98
#define g_SbAssertGetStrFunc            D_020fffb0
#define g_SbAssertServerExpr            D_020fffcc
#define g_SbAssertServerFile            D_020fffd4
#define g_SbPingKeyName                 DAT_020fffe0
#define g_SbServerEmptyStr              D_020fffe8
#define g_SbListEmptyStr                DAT_02100090
#define g_DwcHttpHdrConnection          D_021004a4
#define g_DwcHttpValClose               D_021004b0
#define g_DwcHttpCrLfCrLf               D_021004b8
#define g_DwcHttpIntFmt                 D_021004c0
#define g_DwcHttpHdrContentLen          D_021004c4
#define g_DwcHttpFreeLowRecvTag         DAT_021004ec
#define g_DwcHttpFreeLowSendTag         DAT_02100504
#define g_DwcHttpPostFmt                DAT_0210051c
#define g_DwcHttpGetFmt                 DAT_02100570
#define g_DwcHttpFreeBufTag             DAT_021005c0
#define g_DwcHttpAllocNewPtrTag         DAT_021005d4
#define g_GsAvailabilityCheckOk         DAT_0211cf6c
#define g_GbucketGlobals                DAT_0211d084
#define g_GstatsState                   DAT_0211d094
#define g_GstatsKeyValBuf               DAT_0211d0c4
#define g_Gti2AddrStrBufIdx             DAT_0211d4c8
#define g_Gti2AddrStrBuf                DAT_0211d4cc
#define g_NatNegGlobals                 DAT_0211d744
#define g_NatNegList                    D_0211d744
#define g_Qr2RecvBuf                    DAT_0211daa0
#define g_SbSortList                    DAT_0211dbac
#define g_DwcAcSubBuffers               DAT_0211dbb4
#define g_DwcBmWcmWork                  DAT_0211dbc8
#define g_DwcAuthGlobals                DAT_0211dbd8
#define g_DwcAuthGlobalsSym             D_0211dbd8
#define g_DwcHttpUseSsl                 DAT_0211dbf8
#define g_DwcNetcheckCtrl               D_0211dbfc

extern const u16 DAT_020eba58[];
extern const u8 DAT_020ec174[];
extern const u8 DAT_020ec17c[];
extern const GstatsAbortMsg DAT_020f5c9c;
extern const char DAT_020fe4bc[];
extern const char DAT_020fe4c0[];
extern const char DAT_020fe5ec[];
extern const char DAT_020fe64c[];
extern const char DAT_020fe668[];
extern const char DAT_020fe66c[];
extern const char *DAT_020fe694;
extern const char *D_020fe694;
extern const char DAT_020fe6e0[];
extern const char D_020fe6f0[];
extern const char DAT_020fe704[];
extern const char DAT_020fe74c[];
extern const char DAT_020fe758[];
extern const char DAT_020fe764[];
extern const char DAT_020fe770[];
extern const char D_020fe7d8[];
extern const char D_020fe7ec[];
extern const char D_020fe848[];
extern const char D_020fe878[];
extern const char D_020fe89c[];
extern const char D_020fe8b4[];
extern const char DAT_020fe8ec[];
extern const char DAT_020fe900[];
extern const char D_020fe95c[];
extern const char D_020fe9cc[];
extern const char DAT_020fe9d4[];
extern const char D_020fe9d4[];
extern const char DAT_020fe9fc[];
extern const char D_020fea94[];
extern const char DAT_020feaac[];
extern const u8 DAT_020feab4[];
extern const char D_020feab8[];
extern const char D_020feac0[];
extern const char DAT_020feae4[];
extern const char DAT_020feaec[];
extern const char DAT_020feaf0[];
extern const char DAT_020feb44[];
extern const char DAT_020feb60[];
extern const char DAT_020feb7c[];
extern Qr2Rec *DAT_020feb98;
extern Qr2Rec DAT_020feb9c;
extern const char DAT_020ff99c[];
extern const char DAT_020fff98[];
extern const char D_020fffb0[];
extern const char D_020fffcc[];
extern const char D_020fffd4[];
extern const char DAT_020fffe0[];
extern const char D_020fffe8[];
extern const char DAT_02100090[];
extern const char D_021004a4[];
extern const char D_021004b0[];
extern const char D_021004b8[];
extern const char D_021004c0[];
extern const char D_021004c4[];
extern const char DAT_021004ec[];
extern const char DAT_02100504[];
extern const char DAT_0210051c[];
extern const char DAT_02100570[];
extern const char DAT_021005c0[];
extern const char DAT_021005d4[];
extern s32 DAT_0211cf6c;
extern GbucketGlobals DAT_0211d084;
extern GstatsGlobalState DAT_0211d094;
extern char DAT_0211d0c4[];
extern s32 DAT_0211d4c8;
extern char DAT_0211d4cc[];
extern NatNegGlobals DAT_0211d744;
extern void *D_0211d744;
extern char DAT_0211daa0[];
extern SbServerList *DAT_0211dbac;
extern void *DAT_0211dbb4[];
extern DwcBmWcmWork *DAT_0211dbc8;
extern DwcAuthGlobals DAT_0211dbd8;
extern DwcAuthGlobals D_0211dbd8;
extern s32 DAT_0211dbf8;
extern DwcNetcheckCtrl *D_0211dbfc;

/* ---- External callee bridges ---- */
#define Upper8_AssertFail               FUN_02000edc
#define Upper8_MemCpy                   FUN_020014d4
#define Upper8_MemMove                  FUN_020014f4
#define Upper8_MemCmp                   FUN_020015ac
#define Upper8_Rand                     FUN_02003a78
#define Upper8_StrLen                   FUN_02003c70
#define Upper8_StrCpy                   FUN_02003c8c
#define Upper8_StrCat                   FUN_02003da4
#define Upper8_StrCmp                   FUN_02003e24
#define Upper8_StrNCmp                  FUN_02003f38
#define Upper8_StrStr                   FUN_02003fa8
#define Upper8_Atoi                     FUN_02005898
#define Upper8_StrCaseCmp               FUN_020083f4
#define Upper8_SocGetHostId             FUN_02028360
#define Upper8_InetNtoa                 FUN_0202862c
#define Upper8_WcmStepPhase1            FUN_0202d8a0
#define Upper8_WcmStartupAsync          FUN_0202d8f8
#define Upper8_WcmStepPhase3            FUN_0202dafc
#define Upper8_WcmStepPhase6            FUN_0202dd84
#define Upper8_WcmStepPhase9            FUN_0202e02c
#define Upper8_WcmStepPhase12           FUN_0202e148
#define Upper8_WcmGetPhase              FUN_0202e358
#define Upper8_BmWcmInit                FUN_02053d14
#define Upper8_Crc16InitTable           FUN_0205fd54
#define Upper8_Crc32InitTable           FUN_0205fdd8
#define Upper8_Crc32Calc                FUN_0205fea4
#define Upper8_MiCpuCopy32              FUN_0206552c
#define Upper8_MiCpuFill8               FUN_020656b8
#define Upper8_MiCpuCopy8               FUN_02065774
#define Upper8_OsSPrintf                FUN_02066274
#define Upper8_OsSNPrintf               FUN_020662b4
#define Upper8_OsCreateThread           FUN_020666f8
#define Upper8_OsJoinThread             FUN_02066998
#define Upper8_OsIsThreadTerminated     FUN_020669c8
#define Upper8_OsWakeupThreadDirect     FUN_02066a94
#define Upper8_OsInitMutex              FUN_02067184
#define Upper8_OsLockMutex              FUN_0206719c
#define Upper8_OsUnlockMutex            FUN_02067220
#define Upper8_OsGetTick                FUN_02067e0c
#define Upper8_Sscanf2                  FUN_0206bfa0

#define Gs_ArrayNew                     FUN_020c6da8
#define Gs_ArrayFree                    FUN_020c6de0
#define Gs_ArrayLength                  FUN_020c6e0c
#define Gs_ArrayNth                     FUN_020c6e10
#define Gs_ArrayAppend                  FUN_020c6e28
#define Gs_ArrayDeleteAt                FUN_020c6eec
#define Gs_TableEnter                   FUN_020c7228
#define Gs_TableRemove                  FUN_020c7290
#define Gs_TableLookup                  FUN_020c72f8
#define Gs_SocketCreate                 FUN_020c7468
#define Gs_SocketClose                  FUN_020c7478
#define Gs_RecvFrom                     FUN_020c750c
#define Gs_Send                         FUN_020c7530
#define Gs_SendTo                       FUN_020c7540
#define Gs_CanReceiveOrSend             FUN_020c75b4
#define Gs_CanReceiveOnSocket           FUN_020c7694
#define Gs_StrDup                       FUN_020c77cc
#define Gs_SocketStartUp                FUN_020c781c
#define Gs_SocketShutDown               FUN_020c7820
#define Gs_CurrentTime                  FUN_020c7824
#define Gs_RandSeed                     FUN_020c78b8
#define Gs_RandInt                      FUN_020c78d4
#define Gs_Base64Encode                 FUN_020c7af0
#define Gs_Malloc                       FUN_020c7bcc
#define Gs_Free                         FUN_020c7bec

#define Gpi_AppendStringToBuffer        FUN_020cb314
#define Gpi_CallErrorCallback           FUN_020cb778
#define Gpi_SendTransferHeader          FUN_020cf334
#define Gpi_SendTransferFooter          FUN_020cf36c
#define Gpi_SetError                    FUN_020d1b58

#define Gbucket_Concat                  FUN_020d1dc4
#define Gbucket_BoxInt                  FUN_020d1ec4
#define Gbucket_BoxDouble               FUN_020d1ed4
#define Gbucket_BoxString               FUN_020d1ee8
#define Gbucket_GetValue                FUN_020d1f58
#define Gbucket_DoFind                  FUN_020d1f70

#define Gstats_XorBuffer                FUN_020d20e0
#define Gstats_HandlePauthr             FUN_020d2264
#define Gstats_HandleGetpidr            FUN_020d22d4
#define Gstats_HandleGetpdr             FUN_020d2334
#define Gstats_HandleSetpdr             FUN_020d23d4
#define Gstats_CompletePersistCb        FUN_020d2524

#define Gti2_GenerateChallenge          FUN_020d290c
#define Gti2_ComputeChallengeResponse   FUN_020d29bc
#define Gti2_ConnectedCallback          FUN_020d2cf0
#define Gti2_ReceivedCallback           FUN_020d2d78
#define Gti2_FilterReceive              FUN_020d2f8c
#define Gti2_UnrecognizedMsgCallback    FUN_020d3030
#define Gti2_SendDatagram               FUN_020d3288
#define Gti2_CheckSendKeepAlive         FUN_020d3314
#define Gti2_CheckPendingAck            FUN_020d3358
#define Gti2_CheckResend                FUN_020d3384
#define Gti2_MarkConnectionClosed       FUN_020d3424
#define Gti2_WriteU16Be                 FUN_020d37bc
#define Gti2_HandleUnexpectedMsg        FUN_020d3828
#define Gti2_StartReliableMessage       FUN_020d4584
#define Gti2_SendCloseMessage           FUN_020d4ab0
#define Gti2_FindConnection             FUN_020d4bc0
#define Gti2_FreeSocket                 FUN_020d4d60
#define Gti2_SocketSend                 FUN_020d4f50
#define Gti2_CheckMessageLen            FUN_020d52c8

#define NatNeg_SendConnectAck           FUN_020d5918
#define NatNeg_ResolveHost              FUN_020d5d5c
#define NatNeg_CancelNegotiator         FUN_020d5e78

#define Qr2_SwapBytes                   FUN_020d6860
#define Qr2_Base64Char                  FUN_020d686c
#define Qr2_AddPacketHeader             FUN_020d6a10
#define Qr2_ParseQuery                  FUN_020d7288
#define Qr2_SendStateChanged            FUN_020d7568
#define Goa_CryptInitDefault            FUN_020d7848

#define Sb_IsExcludedKey                FUN_020d7790
#define Sb_QueryQueuePop                FUN_020d79ec
#define Sb_QueryQueueRemove             FUN_020d7a08
#define Sb_QueryQueueInit               FUN_020d7a44
#define Sb_GetStringTable               FUN_020d8090
#define Sb_ServerAddKeyValue            FUN_020d810c
#define Sb_ServerGetDoubleValue         FUN_020d8224
#define Sb_ServerGetPublicIp            FUN_020d8244
#define Sb_ServerGetQueryPort           FUN_020d8260
#define Sb_IsValidKeyName               FUN_020d829c
#define Sb_StrTok                       FUN_020d82d4
#define Sb_ServerGetPing                FUN_020d8664
#define Sb_ServerListCallback           FUN_020d86f8
#define Sb_CompareServersDefault        FUN_020d8b8c
#define Sb_ServerListRemoveAt           FUN_020d8ff0
#define Sb_StrLenInBounds               FUN_020d915c
#define Sb_ServerListInit               FUN_020d9178
#define Sb_ServerListClear              FUN_020d9280
#define Sb_AppendU32                    FUN_020d9450
#define Sb_MasterConnect                FUN_020d95f4
#define Sb_ClearKeyList                 FUN_020d97c8
#define Sb_ClearPopularValues           FUN_020d9800
#define Sb_SendMasterMessage            FUN_020da5c4

#define DwcAc_GetSubBuffer              FUN_020dac74
#define DwcAc_GetState                  FUN_020dad04
#define DwcAc_SetError                  FUN_020dad18
#define DwcAc_MapApIndex                FUN_020dada0
#define DwcAc_HandleScanResult          FUN_020dae58
#define DwcAc_StepDisconnect            FUN_020db7d0
#define DwcAc_GetErrorStatus            FUN_020db814
#define DwcAc_ResetScanState            FUN_020db958
#define DwcAc_StartScanChannel          FUN_020dbe88
#define DwcAc_PollConnectStep4          FUN_020dbf88
#define DwcAc_PollConnectStep5          FUN_020dc064
#define DwcAc_FinishScanPhase           FUN_020dc148
#define DwcAc_CheckScanProgress         FUN_020dc1cc
#define DwcAc_StartWcmScan              FUN_020dc2ac
#define DwcAc_ConfigureNetwork          FUN_020dc648
#define DwcAc_MatchFreespotSsid         FUN_020dc6ac
#define DwcAc_MatchHotspotSsid          FUN_020dc718
#define DwcBm_GetWcmWorkSize            FUN_020dcc3c
#define DwcAcc_ReadLoginIdU64           FUN_020dd1dc
#define DwcAcc_HasAuthenticId           FUN_020dd244
#define DwcAcc_ClearLoginId             FUN_020dd2e0
#define DwcAcc_GeneratePseudoId         FUN_020dd5e0
#define DwcAuth_ThreadMain              FUN_020ddd08
#define DwcHttp_Abort                   FUN_020de90c
#define DwcHttp_ThreadMain              FUN_020deab0
#define DwcHttp_AddHeader               FUN_020dedf8
#define DwcHttp_AllocBuffer             FUN_020defb8
#define DwcHttp_FreeBuffer              FUN_020deff0
#define DwcHttp_FreeHeaders             FUN_020df4b0
#define DwcNetcheck_Cleanup             FUN_020df594
#define DwcNetcheck_Abort               FUN_020df62c
#define DwcNetcheck_GetResult           FUN_020df674
#define DwcNetcheck_GetErrorCode        FUN_020df6a0
#define DwcNetcheck_ThreadMain          FUN_020df70c
#define Dwc_GetOwnLoginId               FUN_020eae44

/* ---- Readable target symbol bridges ---- */
#define Gpi_SendTransferReply           FUN_020d1664
#define Gpi_CheckConnectStatus          FUN_020d19c4
#define Gpi_EncodePassword              FUN_020d1b84
#define Gbucket_New                     FUN_020d1bd4
#define Gbucket_Add                     FUN_020d1c58
#define Gbucket_Sub                     FUN_020d1cb8
#define Gbucket_Mult                    FUN_020d1d10
#define Gbucket_Div                     FUN_020d1d68
#define Gbucket_Avg                     FUN_020d1e34
#define Gbucket_SetValue                FUN_020d1f0c
#define Gstats_FindFinalTag             FUN_020d21b4
#define Gstats_FindPersistCallback      FUN_020d220c
#define Gstats_ProcessResponse          FUN_020d2440
#define Gstats_ProcessIncomingBuffer    FUN_020d24d0
#define Gstats_AbortAllCallbacks        FUN_020d25c8
#define Gstats_VerifyAuthToken          FUN_020d28a4
#define Gti2_BufferWriteData            FUN_020d2b30
#define Gti2_BufferShorten              FUN_020d2b88
#define Gti2_SocketErrorCallback        FUN_020d2bec
#define Gti2_ClosedCallback             FUN_020d2e00
#define Gti2_PingCallback               FUN_020d2e74
#define Gti2_StartConnectionAttempt     FUN_020d31ac
#define Gti2_CheckConnectionTimeout     FUN_020d32b4
#define Gti2_ConnectionThink            FUN_020d33a8
#define Gti2_FreeConnectionNow          FUN_020d3454
#define Gti2_ConnectionCleanup          FUN_020d37d0
#define Gti2_DeliverUnreliableMessage   FUN_020d38ec
#define Gti2_DeliverReliableMessage     FUN_020d3950
#define Gti2_HandleServerChallenge      FUN_020d39bc
#define Gti2_HandleReject               FUN_020d3bac
#define Gti2_RemoveIncomingMessage      FUN_020d3dd8
#define Gti2_HandlePong                 FUN_020d4080
#define Gti2_HandleCloseOrReset         FUN_020d43d0
#define Gti2_AddOutgoingMessage         FUN_020d4538
#define Gti2_EndReliableMessage         FUN_020d4640
#define Gti2_SendAppReliable            FUN_020d4698
#define Gti2_SendClientChallenge        FUN_020d46e4
#define Gti2_SendServerChallenge        FUN_020d4728
#define Gti2_SendClientResponse         FUN_020d4790
#define Gti2_SendReject                 FUN_020d4828
#define Gti2_SendAck                    FUN_020d49b4
#define Gti2_SendNack                   FUN_020d4a24
#define Gti2_SendClosed                 FUN_020d4ac0
#define Gti2_ResendMessage              FUN_020d4b14
#define Gti2_FreeConnection             FUN_020d4ee4
#define Gti2_AddressToString            FUN_020d514c
#define NatNeg_AddNegotiator            FUN_020d57b4
#define NatNeg_SendConnectComplete      FUN_020d59c8
#define NatNeg_ResolveServers           FUN_020d5d84
#define Qr2_ThinkReceive                FUN_020d6548
#define Qr2_Shutdown                    FUN_020d66bc
#define Qr2_EncodeBase64                FUN_020d68a4
#define Qr2_EncryptChallenge            FUN_020d6928
#define Qr2_AddChallengeResponse        FUN_020d6a30
#define Qr2_HandlePublicAddress         FUN_020d6a94
#define Qr2_CheckRecentKey              FUN_020d7090
#define Qr2_ConsumeClientMessageKey     FUN_020d71f8
#define Qr2_SendKeepalive               FUN_020d751c
#define Goa_KeyRand                     FUN_020d77d4
#define Goa_CryptInit                   FUN_020d7884
#define Goa_EncryptByte                 FUN_020d7900
#define Sb_QueryEngineInit              FUN_020d7be8
#define Sb_ParseQueryResponse           FUN_020d7e24
#define Sb_CheckQueryTimeouts           FUN_020d7f88
#define Sb_ServerGetStringValue         FUN_020d8158
#define Sb_ServerGetIntValue            FUN_020d81b0
#define Sb_ServerParseKeyVals           FUN_020d8314
#define Sb_QueryEngineCallback          FUN_020d8854
#define Sb_ServerBrowserNew             FUN_020d88d8
#define Sb_CompareServersInt            FUN_020d8ca4
#define Sb_CompareServersFloat          FUN_020d8cf0
#define Sb_CompareServersStringCase     FUN_020d8da4
#define Sb_CompareServersStringNoCase   FUN_020d8dfc
#define Sb_ServerListFindByIpPort       FUN_020d8f78
#define Sb_RefString                    FUN_020d90c8
#define Sb_WriteIpBe                    FUN_020d947c
#define Sb_GenerateChallenge            FUN_020d94e4
#define Sb_SendMasterData               FUN_020d9580
#define Sb_ServerListDisconnect         FUN_020d9840
#define Sb_InitMasterCrypt              FUN_020d98b4
#define Sb_ValidateNullTermPairs        FUN_020d9958
#define Sb_ProcessDeleteServer          FUN_020da2f4
#define Sb_SendNatNegCookie             FUN_020da680
#define DwcAc_GetStatus                 FUN_020da9a8
#define DwcAc_SetManualApConfig         FUN_020daab8
#define DwcAc_FreeSubBuffers            FUN_020dabc4
#define DwcAc_MatchSpecialApType        FUN_020daf6c
#define DwcAc_MatchApInTable            FUN_020dafe0
#define DwcAc_MatchApInScanList         FUN_020db038
#define DwcAc_StoreFallbackAp           FUN_020db154
#define DwcAc_UpdateScannedAp           FUN_020db19c
#define DwcAc_WcmNotifyCallback         FUN_020db2a0
#define DwcAc_StepCleanup               FUN_020db71c
#define DwcAc_StepWcmShutdown           FUN_020db76c
#define DwcAc_ComputeErrorCode          FUN_020db89c
#define DwcAc_CountUntestedAps          FUN_020dbba8
#define DwcAc_PollScanPhase             FUN_020dbcf0
#define DwcAc_GetNthFoundChannel        FUN_020dbd90
#define DwcAc_PollActiveScan            FUN_020dbecc
#define DwcAc_BeginWcmStartup           FUN_020dc2c8
#define DwcAc_PollDhcpWait              FUN_020dc414
#define DwcAc_PollNetCheck              FUN_020dc4ac
#define DwcBm_ReadLeU32                 FUN_020dc5c8
#define DwcBm_Base64CharToVal           FUN_020dc8e4
#define DwcBm_StartWcmScan              FUN_020dcc44
#define DwcBm_GetScanEntry              FUN_020dcd94
#define DwcBm_GetAllScanEntries         FUN_020dce04
#define DwcAcc_ParseFriendCode12        FUN_020dd47c
#define DwcAcc_CreateUserData           FUN_020dd588
#define DwcAcc_IsOwnLoginId             FUN_020dd654
#define DwcAcc_CheckAuthenticUserData   FUN_020dd740
#define DwcAuth_StartThread             FUN_020dda7c
#define DwcAuth_Abort                   FUN_020ddaf4
#define DwcAuth_GetResult               FUN_020ddbe8
#define DwcHttp_AddDefaultHeaders       FUN_020de820
#define DwcHttp_StartThread             FUN_020de888
#define DwcHttp_Destroy                 FUN_020decec
#define DwcHttp_BuildRequestLine        FUN_020ded6c
#define DwcHttp_GrowBuffer              FUN_020df018
#define DwcNetcheck_StartThread         FUN_020df6b4

/* ---- External function prototypes ---- */
extern void FUN_02000edc(const char *expr, const char *file, const char *func, s32 line);
extern void FUN_020014d4(void *dst, const void *src, s32 len);
extern void FUN_020014f4(void *dst, const void *src, s32 len);
extern s32 FUN_020015ac(const void *a, const void *b, s32 len);
extern s32 FUN_02003a78(void);
extern u32 FUN_02003c70(const char *str);
extern void FUN_02003c8c(char *dst, const char *src);
extern void FUN_02003da4(char *dst, const char *src);
extern s32 FUN_02003e24(const char *a, const char *b);
extern char *FUN_02003fa8(const char *haystack, const char *needle);
extern s32 FUN_02005898(const char *str);
extern s32 FUN_020083f4(const char *a, const char *b);
extern s32 FUN_02028360(void);
extern const char *FUN_0202862c(Gti2InAddr addr);
extern void FUN_0202d8a0(void);
extern s32 FUN_0202d8f8(s32 *config, void *callback);
extern void FUN_0202dafc(void);
extern void FUN_0202dd84(void);
extern void FUN_0202e02c(void);
extern void FUN_0202e148(void);
extern s32 FUN_0202e358(void);
extern s32 FUN_02053d14(void *work, void *config, s32 param);
extern void FUN_0205fd54(void *table, s32 poly);
extern void FUN_0205fdd8(void *table, u32 poly);
extern u32 FUN_0205fea4(void *table, const void *data, s32 len);
extern s32 FUN_02066274(char *dst, const char *fmt, ...);
extern void FUN_020666f8(void *thread, void *func, void *arg, void *stack_top, s32 stack_size, s32 prio);
extern void FUN_02066998(void *thread);
extern s32 FUN_020669c8(void *thread);
extern void FUN_02066a94(void *thread);
extern void FUN_02067184(void *mutex);
extern void FUN_0206719c(void *mutex);
extern void FUN_02067220(void *mutex);
extern u64 FUN_02067e0c(void);
extern void FUN_0206bfa0(const char *str, const char *fmt, u32 *out_a, u32 *out_b);

extern void *FUN_020c6da8(s32 elem_size, s32 grow_by, s32 free_fn);
extern void FUN_020c6de0(void *array);
extern s32 FUN_020c6e0c(void *array);
extern void *FUN_020c6e10(void *array, s32 index);
extern void FUN_020c6e28(void *array, const void *elem);
extern void FUN_020c6eec(void *array, s32 index);
extern void FUN_020c7228(void *table, const void *elem);
extern void FUN_020c7290(void *table, const void *elem);
extern void *FUN_020c72f8(void *table, const void *key);
extern s32 FUN_020c7468(s32 family, s32 type, s32 proto);
extern void FUN_020c7478(s32 sock);
extern s32 FUN_020c750c(s32 sock, void *buf, s32 len, s32 flags, void *addr, s32 *addr_len);
extern s32 FUN_020c7530(s32 sock, const void *buf, s32 len, s32 flags);
extern void FUN_020c7540(s32 sock, const void *buf, s32 len, s32 flags, const void *addr, s32 addr_len);
extern s32 FUN_020c75b4(s32 sock, s32 *read_flag, s32 *write_flag, s32 *err_flag);
extern s32 FUN_020c7694(s32 sock);
extern char *FUN_020c77cc(const char *str);
extern void FUN_020c781c(void);
extern void FUN_020c7820(s32 flag);
extern u32 FUN_020c7824(void);
extern void FUN_020c78b8(s32 seed);
extern s32 FUN_020c78d4(s32 min_val, s32 max_val);
extern void FUN_020c7af0(const char *src, char *dst, u32 len, s32 type);
extern void *FUN_020c7bcc(s32 size);
extern void FUN_020c7bec(void *ptr);

extern s32 FUN_020cb314(void *conn, void *buf, const char *str);
extern void FUN_020cb778(void *conn, s32 result, s32 fatal);
extern s32 FUN_020cf334(void *conn, void *buf, s32 cmd, void *peer);
extern s32 FUN_020cf36c(void *conn, void *buf, const char *msg, s32 len);
extern void FUN_020d1b58(void *conn, s32 error_code, const char *msg);

extern void *FUN_020d1dc4(GbucketSet *set, const char *name, const void *value);
extern void *FUN_020d1ec4(s32 value);
extern void *FUN_020d1ed4(double value);
extern void *FUN_020d1ee8(char *str);
extern void *FUN_020d1f0c(Gbucket *bucket, const void *value);
extern void *FUN_020d1f58(Gbucket *bucket);
extern Gbucket *FUN_020d1f70(GbucketSet *set, const char *name);

extern void FUN_020d20e0(void *buf, s32 len);
extern const s8 *FUN_020d21b4(const s8 *buf, u32 len);
extern void FUN_020d2264(char *msg, s32 len);
extern void FUN_020d22d4(char *msg, s32 len);
extern void FUN_020d2334(char *msg, s32 len);
extern void FUN_020d23d4(char *msg, s32 len);
extern void FUN_020d2440(char *msg, s32 len);
extern void FUN_020d2524(s32 index, s32 success, s32 modified, void *data, s32 len);

extern void FUN_020d290c(u8 *challenge);
extern void FUN_020d29bc(u8 *out_resp, const u8 *challenge);
extern void FUN_020d2b30(Gti2Buffer *buf, const void *data, s32 len);
extern void FUN_020d2b88(Gti2Buffer *buf, s32 start, s32 shorten_by);
extern s32 FUN_020d2cf0(Gti2Connection *conn, s32 result, const void *msg, s32 len);
extern s32 FUN_020d2d78(Gti2Connection *conn, const void *msg, s32 len, s32 reliable);
extern s32 FUN_020d2e00(Gti2Connection *conn, void *reason);
extern s32 FUN_020d2e74(Gti2Connection *conn, s32 latency);
extern s32 FUN_020d2f8c(Gti2Connection *conn, s32 filter_idx, const void *msg, s32 len, s32 reliable);
extern s32 FUN_020d3030(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 reliable, const void *msg, s32 len, s32 handled);
extern s32 FUN_020d3288(Gti2Connection *conn, const void *data, s32 len);
extern s32 FUN_020d32b4(Gti2Connection *conn, u32 now);
extern s32 FUN_020d3314(Gti2Connection *conn, u32 now);
extern s32 FUN_020d3358(Gti2Connection *conn, u32 now);
extern s32 FUN_020d3384(Gti2Connection *conn, u32 now);
extern void FUN_020d3424(Gti2Connection *conn);
extern void FUN_020d37bc(u8 *buf, s32 offset, u16 val);
extern s32 FUN_020d37d0(Gti2Connection *conn, s32 result, s32 reason);
extern s32 FUN_020d3828(Gti2Connection *conn);
extern s32 FUN_020d4584(Gti2Connection *conn, s32 msg_type, s32 len, s32 *out_overflow);
extern s32 FUN_020d4640(Gti2Connection *conn);
extern s32 FUN_020d46e4(Gti2Connection *conn, const u8 *challenge);
extern s32 FUN_020d4728(Gti2Connection *conn, const u8 *response, const u8 *challenge);
extern s32 FUN_020d4ab0(Gti2Connection *conn);
extern Gti2Connection *FUN_020d4bc0(Gti2Socket *sock, u32 ip, u16 port);
extern void FUN_020d4d60(Gti2Socket *sock);
extern s32 FUN_020d4f50(Gti2Socket *sock, u32 ip, u16 port, const void *data, s32 len);
extern void FUN_020d52c8(void **msg_ptr, s32 *len_ptr);

extern void FUN_020d5918(NatNegNegotiator *neg);
extern u32 FUN_020d5d5c(const char *override_host, const char *default_host);
extern void FUN_020d5e78(s32 cookie);

extern void FUN_020d6860(u8 *a, u8 *b);
extern char FUN_020d686c(u8 idx);
extern void FUN_020d68a4(const u8 *src, s32 len, char *dst);
extern void FUN_020d6928(const u8 *key, s32 key_len, u8 *data, s32 data_len);
extern void FUN_020d6a10(char *buf, s32 pkt_type, const void *instance_key);
extern void FUN_020d7288(Qr2Rec *rec, char *buf, s32 len, void *sender);
extern void FUN_020d7568(Qr2Rec *rec, s32 state);
extern u8 FUN_020d77d4(const u8 *cards, u32 limit, const u8 *key, u32 key_len, u8 *state_byte, u32 *key_pos);
extern void FUN_020d7848(GoaCryptState *state, const u8 *key, u32 key_len);
extern void FUN_020d7884(GoaCryptState *state, const u8 *key, u32 key_len);

extern s32 FUN_020d7790(const char *key);
extern void FUN_020d79ec(SbServer **head);
extern void FUN_020d7a08(SbQueryQueue *queue, SbServer *server);
extern void FUN_020d7a44(SbQueryQueue *queue);
extern void FUN_020d7be8(SbQueryEngine *qe, s32 max_updates, s32 query_ver, s32 check_avail, void *callback, void *instance);
extern void *FUN_020d8090(void *server_list);
extern void FUN_020d810c(SbServer *server, const char *key, const char *val);
extern const char *FUN_020d8158(SbServer *server, const char *key, const char *default_val);
extern s32 FUN_020d81b0(SbServer *server, const char *key, s32 default_val);
extern double FUN_020d8224(SbServer *server, const char *key, double default_val);
extern u32 FUN_020d8244(SbServer *server);
extern u16 FUN_020d8260(SbServer *server);
extern s32 FUN_020d829c(const char *key);
extern char *FUN_020d82d4(char *str, s32 delim);
extern void FUN_020d8314(SbServer *server, char *buf);
extern s32 FUN_020d8664(SbServer *server);
extern void FUN_020d86f8(void);
extern void FUN_020d8854(SbQueryEngine *qe, s32 event, SbServer *server, SbServerBrowser *sb);
extern s32 FUN_020d8b8c(SbServer *a, SbServer *b);
extern s32 FUN_020d8f78(SbServerList *slist, u32 ip, u16 port);
extern void FUN_020d8ff0(SbServerList *slist, s32 idx);
extern s32 FUN_020d915c(const s8 *str, s32 max_len);
extern void FUN_020d9178(void *slist, s32 game_name, s32 query_from, s32 secret_key, s32 max_conns, s32 check_avail, void *callback, void *instance);
extern void FUN_020d9280(SbServerList *slist);
extern void FUN_020d9450(void *buf, u32 val, u32 *count);
extern s32 FUN_020d95f4(SbServerList *slist, s32 a, s32 b, s32 c, s32 d);
extern void FUN_020d97c8(SbServerList *slist);
extern void FUN_020d9800(SbServerList *slist);
extern void FUN_020d9840(SbServerList *slist);
extern s32 FUN_020da5c4(void *slist, u32 ip, u16 port, const u8 *data, s32 len);

extern void *FUN_020dac74(s32 mask);
extern u32 FUN_020dad04(void);
extern void FUN_020dad18(s32 err);
extern s32 FUN_020dada0(u8 ap_index);
extern void FUN_020dae58(s32 param);
extern s32 FUN_020daf6c(const DwcAcBeaconDesc *beacon);
extern void FUN_020db2a0(DwcAcWcmNotify *notify);
extern s32 FUN_020db76c(void);
extern s32 FUN_020db7d0(u8 state);
extern s32 FUN_020db814(void);
extern s32 FUN_020db958(s32 param);
extern s32 FUN_020dbe88(void *scan_work);
extern s32 FUN_020dbecc(DwcAcScanWork *scan_work);
extern s32 FUN_020dbf88(void *scan_work);
extern s32 FUN_020dc064(void *scan_work);
extern s32 FUN_020dc148(DwcAcScanWork *scan_work, s32 phase);
extern s32 FUN_020dc1cc(void *scan_work, s32 state);
extern void FUN_020dc2ac(const void *bssid, const void *ssid, s32 channel, s32 flags);
extern void FUN_020dc648(void *scan_work);
extern s32 FUN_020dc6ac(const char *ssid);
extern s32 FUN_020dc718(const char *ssid);
extern s32 FUN_020dcc3c(void);
extern s32 FUN_020dcd94(s32 index, DwcBmScanEntry *out_entry);
extern u64 FUN_020dd1dc(const void *login_id);
extern s32 FUN_020dd244(const void *login_id);
extern void FUN_020dd2e0(void *login_id, s32 val);
extern void FUN_020dd5e0(void *login_id);
extern void FUN_020ddd08(void *arg);
extern void FUN_020de90c(void);
extern void FUN_020deab0(void *arg);
extern s32 FUN_020dedf8(DwcHttpWork *http, const char *label, const char *value);
extern s32 FUN_020defb8(DwcHttpWork *http, DwcHttpBuffer *buf, s32 size);
extern void FUN_020deff0(DwcHttpWork *http, DwcHttpBuffer *buf);
extern void FUN_020df4b0(DwcHttpWork *http, void *headers, s32 count);
extern void FUN_020df594(void);
extern void FUN_020df62c(void);
extern s32 FUN_020df674(void);
extern s32 FUN_020df6a0(void);
extern void FUN_020df70c(void *arg);
extern u32 FUN_020eae44(DwcAccConsoleIdentity *out_id);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V8_H */
