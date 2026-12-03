/* Clean-room structs, constants, helpers, and symbol bridges for
 * Phantasy Star Zero Batch 20D readable layer (0x020d157c..0x020eb38c):
 *   - GameSpy GP / GPI Presence & GBucket (0x020d157c..0x020d1dc4)
 *   - GameSpy GStats Persistent Storage (0x020d2010..0x020d2524)
 *   - GameSpy GT2 Transport (0x020d290c..0x020d48fc)
 *   - GameSpy NATNeg NAT Negotiation (0x020d5918..0x020d62b0)
 *   - GameSpy QR2 Query & Reporting (0x020d65a8..0x020d70d4)
 *   - GameSpy ServerBrowsing (0x020d7c70..0x020da6f8)
 *   - DWC 3.1 Plus AC / BM (0x020da920..0x020dccd4)
 *   - DWC Account / Auth / HTTP / NetCheck (0x020dd154..0x020df594)
 *   - DWC Core / Login / Friend / Matchmaking / Transport / Static Init (0x020e07e0..0x020eb38c)
 */
#ifndef PSZ_UPPER_V9_H
#define PSZ_UPPER_V9_H

/* Override nitro_sdk.h swapped MI_CpuFill* and non-ARM OS_SNPrintf prototypes
 * without modifying any shared header. */
#define FUN_020654b4 _upper9_orig_FUN_020654b4
#define FUN_02065510 _upper9_orig_FUN_02065510
#define FUN_0206557c _upper9_orig_FUN_0206557c
#define FUN_02065774 _upper9_orig_FUN_02065774
#define FUN_020662b4 _upper9_orig_FUN_020662b4
#include <psz_core.h>
#undef FUN_020654b4
#undef FUN_02065510
#undef FUN_0206557c
#undef FUN_02065774
#undef FUN_020662b4

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Codegen-neutral helpers ---- */
#define UPPER9_TO_S8(val)               ((s8)(val))
#define UPPER9_TO_U8(val)               ((u8)(val))
#define UPPER9_TO_S16(val)              ((s16)(val))
#define UPPER9_TO_U16(val)              ((u16)(val))
#define UPPER9_TO_S32(val)              ((s32)(val))
#define UPPER9_TO_U32(val)              ((u32)(val))
#define UPPER9_TO_U64(val)              ((u64)(val))
#define UPPER9_TO_FLOAT(val)            ((float)(val))
#define UPPER9_TO_CHAR(val)             ((char)(val))
#define UPPER9_FN_TO_VOID(fn)           ((void *)(fn))
#define UPPER9_AS_VOID_PTR(val)         ((void *)(val))
#define UPPER9_AS_CHAR_PTR(val)         ((char *)(val))
#define UPPER9_AS_U8_PTR(val)           ((u8 *)(val))
#define UPPER9_AS_S32_PTR(val)          ((s32 *)(val))
#define UPPER9_AS_U32_PTR(val)          ((u32 *)(val))
#define UPPER9_BOOL_SELECT(cond)        ((cond) ? 1 : 0)
#define UPPER9_DOUBLE_BOOL(cond)        (((cond) ? 1 : 0) ? 1 : 0)
#define UPPER9_BSWAP16(val) \
    ((u16)((u8)((val) >> 8) | (((val) << 8) & 0xff00)))
#define UPPER9_BSWAP32_BYTE(val) \
    ((((val) << 24) & 0xff000000u) | ((((val) << 8) & 0x00ff0000u) | \
     ((u8)((val) >> 24) | (((val) >> 8) & 0x0000ff00u))))
#define UPPER9_BSWAP32_STD(val) \
    ((((val) >> 24) & 0x000000ffu) | (((val) >> 8) & 0x0000ff00u) | \
     (((val) << 8) & 0x00ff0000u) | (((val) << 24) & 0xff000000u))
#define UPPER9_BSWAP32_HI_BYTE(val) \
    ((u8)((val) >> 24) | (((val) >> 8) & 0x0000ff00u) | \
     (((val) << 8) & 0x00ff0000u) | (((val) << 24) & 0xff000000u))
#define UPPER9_RAND32() \
    (((u32)Upper9_Rand() << 16) | (u32)Upper9_Rand())
#define UPPER9_COPY_U16_BYTES(dst_ptr, src_ptr) \
    do { \
        u8 *_d = (u8 *)(dst_ptr); \
        const u8 *_s = (const u8 *)(src_ptr); \
        _d[0] = _s[0]; \
        _d[1] = _s[1]; \
    } while (0)
#define UPPER9_COPY_U32_BYTES(dst_ptr, src_ptr) \
    do { \
        u8 *_d = (u8 *)(dst_ptr); \
        const u8 *_s = (const u8 *)(src_ptr); \
        _d[0] = _s[0]; \
        _d[1] = _s[1]; \
        _d[2] = _s[2]; \
        _d[3] = _s[3]; \
    } while (0)
#define UPPER9_COPY_POD(type, dst_ptr, src_ptr) \
    (*(type *)(dst_ptr) = *(const type *)(src_ptr))
#define UPPER9_TICKS_TO_MS(ticks) \
    (((ticks) << 6) / 0x82eaULL)
#define UPPER9_AC_KEY_TABLE_VOL(idx) \
    (((s8 * volatile *)&DAT_02100158)[(idx)])
#define UPPER9_U32_BYTE_AT(var, byte_idx) \
    (((u8 *)&(var))[(byte_idx)])
#define UPPER9_AC_ADVANCE_INFO(ptr) \
    ((DwcAcInfo *)((char *)(ptr) + 1))
#define UPPER9_AC_CONFIG_AT(work, idx) \
    ((DwcAcConfigSlot *)((u8 *)(work) + ((idx) << 8)))
#define UPPER9_AUTH_GLOBAL_VOL() \
    ((volatile DwcAuthGlobal *)&DAT_0211dbd8)
#define UPPER9_DWC_POST_FIELD(http, key, str) \
    if (DwcHttp_AddPostBase64Item((http), (key), (str), Upper9_StrLen((str)))) \
        return 0
#define UPPER9_LCG_HASH32(seed64) \
    ((u32)(((seed64) * 0x5d588b656c078965ULL + 1) >> 32))
#define UPPER9_COPY_MATCH_MAGIC(dst_ptr, src_ptr) \
    do { \
        DwcMatchMagic5 *_d = (DwcMatchMagic5 *)(volatile u32)(dst_ptr); \
        const DwcMatchMagic5 *_s = (const DwcMatchMagic5 *)(volatile u32)(src_ptr); \
        *_d = *_s; \
    } while (0)
#define UPPER9_PTR_DIFF_U32(hi, lo)     ((u32)((hi) - (lo)))
#define UPPER9_DEREF_S32(ptr)           (*(const s32 *)(ptr))
#define UPPER9_FRIEND_BASE_AT(arr, idx) ((DwcFriendData *)(arr) + (idx))
typedef volatile s32 Gti2VolatileS32;

/* ---- Constants ---- */

/* GP / GPI & GBucket */
#define GPI_REPLY_TAG_LEN               4
#define GPI_ERROR_TAG_LEN               7
#define GPI_ERR_CODE_BUF_SIZE           16
#define GPI_ERR_MSG_BUF_SIZE            0x100
#define GPI_ERR_PARSE                   1
#define GPI_RESULT_MEM_ERR              1
#define GPI_RESULT_NETWORK_ERR          3
#define GPI_RESULT_SERVER_ERR           4
#define GPI_CB_ARG_SIZE                 4
#define GPI_DELIM_BACKSLASH             '\\'
#define GPI_KV_MAX_INDEX                0x1ff
#define GPI_ASSERT_VAL_CMD_LINE         0x6d
#define GPI_ASSERT_VAL_KEY_LINE         0x6e
#define GPI_ASSERT_VAL_OUT_LINE         0x6f
#define GPI_ASSERT_VAL_LEN_LINE         0x70
#define GPI_ASSERT_READKV_BUF_LINE      0xfc
#define GPI_ASSERT_READKV_KEY_LINE      0xfd
#define GPI_ASSERT_READKV_VAL_LINE      0xfe
#define GPI_OP_TYPE_SEARCH              3
#define GPI_OP_STATE_FINISHED           5
#define GPI_ASSERT_SEARCH_NUM_LINE      0x617
#define GPI_SEARCH_PTR_SIZE             4
#define GBUCKET_TYPE_STRING             2
#define GBUCKET_ASSERT_CONCAT_LINE      0xce

/* GT2 Transport */
#define GTI2_CHALLENGE_LEN              0x20
#define GTI2_SRV_CHALLENGE_MIN_LEN      0x40
#define GTI2_CHALLENGE_CHAR_BASE        0x21
#define GTI2_CHALLENGE_CHAR_RANGE       0x5d
#define GTI2_CHALLENGE_PIVOT            0x4f
#define GTI2_RESPONSE_ACC_STEP          0x4647
#define GTI2_RESPONSE_ALT_IDX           0x0d
#define GTI2_RESPONSE_ALT_NEXT_IDX      0x0e
#define GTI2_ASSERT_CHALLENGE_LINE      0x2b
#define GTI2_ASSERT_CONN_ATTEMPT_LINE   0x3d
#define GTI2_ASSERT_CONNECTED_LINE      0x69
#define GTI2_ASSERT_RECEIVED_LINE       0x94
#define GTI2_ASSERT_SEND_FILTER_LINE    0x101
#define GTI2_ASSERT_RECV_FILTER_LINE    0x12d
#define GTI2_ASSERT_DUMP_LINE           0x160
#define GTI2_ASSERT_UNRECOG_LINE        0x197
#define GTI2_ASSERT_VDP_LEN_LINE        0x103
#define GTI2_RESULT_ADDRESS_ERROR       4
#define GTI2_RESULT_NOT_CONNECTED       8
#define GTI2_RESULT_INVALID_MSG         9
#define GTI2_RESULT_SEND_FAILED         0x0a
#define GTI2_MULTICAST_MASK             0xe0000000u
#define GTI2_STATE_AWAITING_SRV_CHAL    0
#define GTI2_STATE_AWAITING_ACCEPT      1
#define GTI2_STATE_AWAITING_CLI_RESP    3
#define GTI2_STATE_AWAITING_REPLY       4
#define GTI2_STATE_CONNECTED            5
#define GTI2_CONNECT_RESULT_REJECTED    2
#define GTI2_CONNECT_RESULT_TIMED_OUT   6
#define GTI2_PROTO_VDP                  2
#define GTI2_MAGIC_LEN                  2
#define GTI2_REL_HDR_OVERHEAD           7
#define GTI2_UNREL_HDR_OVERHEAD         3
#define GTI2_SEQ_FIELD_OFF              3
#define GTI2_ACK_FIELD_OFF              5
#define GTI2_NACK_SINGLE_LEN            2
#define GTI2_NACK_RANGE_LEN             4
#define GTI2_MSG_APP_RELIABLE           0
#define GTI2_MSG_CLIENT_CHALLENGE       1
#define GTI2_MSG_SERVER_CHALLENGE       2
#define GTI2_MSG_CLIENT_RESPONSE        3
#define GTI2_MSG_ACCEPT                 4
#define GTI2_MSG_REJECT                 5
#define GTI2_MSG_CLOSE                  6
#define GTI2_PKT_ACK                    0x64
#define GTI2_PKT_NACK                   0x65
#define GTI2_PKT_PING                   0x66
#define GTI2_PKT_PONG                   0x67
#define GTI2_PKT_CLOSED                 0x68

/* NATNeg */
#define NN_MAGIC_LEN                    6
#define NN_PROTO_VERSION                3
#define NN_PKT_INIT_ACK                 1
#define NN_PKT_ERTTEST                  2
#define NN_PKT_ERTTEST_ACK              3
#define NN_PKT_CONNECT                  5
#define NN_PKT_CONNECT_ACK              6
#define NN_PKT_CONNECT_PING             7
#define NN_PKT_REPORT                   0x0d
#define NN_PKT_REPORT_ACK               0x0e
#define NN_PKT_REPORT_SIZE              0x49
#define NN_PKT_PING_SIZE                0x14
#define NN_PKT_ACK_SIZE                 0x15
#define NN_PKT_BUF_SIZE                 0x4c
#define NN_MATCHUP_PORT                 0x6cfd
#define NN_GAMENAME_COPY_LEN            0x32
#define NN_PING_RETRY_MS                700
#define NN_PING_RETRY_COUNT             12
#define NN_DETECT_TIMEOUT_MS            10000u
#define NN_CONNECT_TIMEOUT_MS           10000
#define NN_IDLE_TIMEOUT_MS              5000
#define NN_SOCK_INVALID                 (-1)
#define NN_STATE_INIT_SENT              0
#define NN_STATE_INIT_ACKED             1
#define NN_STATE_CONNECTING             2
#define NN_STATE_CONNECTED              3
#define NN_STATE_REPORT_DONE            6
#define NN_ERR_ALLOC                    1
#define NN_ERR_SOCKET                   2
#define NN_ERR_DNS                      3
#define NN_CONNECT_ERR_DEADBEAT         1
#define NN_CONNECT_ERR_INCOMPATIBLE     2
#define NN_CONNECT_ERR_UNKNOWN          4
#define NN_INIT_RESULT_PENDING          5
#define NN_MAX_PORT_INDEX               3
#define NN_AF_INET                      2
#define NN_SOCK_DGRAM                   2

/* QR2 */
#define QR2_SOCK_INVALID                (-1)
#define QR2_STATE_HEARTBEAT             0
#define QR2_STATE_CHANGED               1
#define QR2_STATE_EXITED                3
#define QR2_RETRY_TIMEOUT_MS            10000u
#define QR2_KEEPALIVE_TIMEOUT_MS        20000u
#define QR2_HEARTBEAT_INTERVAL_MS       60000u
#define QR2_MAX_RETRY_COUNT             4
#define QR2_AF_INET                     2
#define QR2_INADDR_NONE                 (-1)
#define QR2_SPLIT_BUF_WORDS             70
#define QR2_SPLIT_MAX_PACKETS           7
#define QR2_SPLIT_HDR_LEN               5
#define QR2_KEY_ALL_SENTINEL            0xff
#define QR2_SOCKADDR_LEN                8
#define QR2_NN_SIG_LEN                  6
#define QR2_NN_PKT_MIN_LEN              10
#define QR2_FLAG_USE_CLIENT_KEY         0x80
#define QR2_CLIENT_KEY_SLOTS            200
#define QR2_CLIENT_KEY_MAX_DUPES        5

/* ServerBrowsing */
#define SB_QSTATE_KEEP_MASK             0x43
#define SB_QSTATE_BASIC_PENDING         0x04
#define SB_QSTATE_FULL_PENDING          0x08
#define SB_QSTATE_KEYS_PENDING          0x20
#define SB_QSTATE_FULL_KEYS             0x80
#define SB_QTYPE_BASIC                  0
#define SB_QTYPE_FULL                   1
#define SB_QTYPE_KEYS                   2
#define SB_SERVER_ALLOC_SIZE            0x2c
#define SB_KEYVAL_ELEM_SIZE             8
#define SB_KEYVAL_NUM_BUCKETS           8
#define SB_KEYVAL_GROW_BY               4
#define SB_FIELD_BUF_SIZE               0x100
#define SB_SLEEP_MS                     10
#define SB_SORT_INT                     0
#define SB_SORT_FLOAT                   1
#define SB_SORT_STR_CASE                2
#define SB_SORT_STR_NOCASE              3
#define SB_LIST_STATE_IDLE              1
#define SB_LIST_STATE_CONNECTED         2
#define SB_LIST_STATE_READING           3
#define SB_LIST_CB_SERVER_ADDED         1
#define SB_LIST_CB_COMPLETE             3
#define SB_LIST_CB_QUERY_ERROR          4
#define SB_LIST_CB_SERVER_ERROR         5
#define SB_KEY_TYPE_STRING              0
#define SB_KEY_TYPE_BYTE                1
#define SB_KEY_TYPE_SHORT               2
#define SB_KEY_STRING_LITERAL_MARK      0xff
#define SB_ASSERT_ALLKEYS_LINE          0x376
#define SB_SERVER_FLAG_HAS_KEYS         0x40
#define SB_SERVER_FLAG_HAS_FULL_KEYS    0x80
#define SB_SERVER_FLAG_LAN_BASIC        0x11
#define SB_ERR_CONNECT                  3
#define SB_ERR_PARSE                    4
#define SB_ERR_ALLOC                    5
#define SB_KEY_FIELD_ELEM_SIZE          8
#define SB_MAPLOOP_MAX_KEYS             16
#define SB_INBUF_SIZE                   0x1000
#define SB_SEND_MSG_HDR_SIZE            9
#define SB_SEND_MSG_TYPE                2
#define SB_LAN_BUF_SIZE                 0x5dc
#define SB_LAN_MAX_RECV                 0x5db
#define SB_LAN_TIMEOUT_MS               0x7d0u
#define SB_SOCK_INVALID                 (-1)

/* DWC AC / BM */
#define DWC_AC_WORK_MASK_MAIN           0x01
#define DWC_AC_WORK_MASK_SCAN           0x10
#define DWC_AC_STATE_INIT               1
#define DWC_AC_STATE_SCAN_PASSIVE       3
#define DWC_AC_STATE_SCAN_ACTIVE        4
#define DWC_AC_STATE_SCAN_HOTSPOT       5
#define DWC_AC_STATE_SCAN_DONE          6
#define DWC_AC_STATE_CONNECT_INIT       7
#define DWC_AC_STATE_CONNECT_WAIT       8
#define DWC_AC_STATE_DISCONNECT         9
#define DWC_AC_STATE_NET_START          10
#define DWC_AC_STATE_NET_RETRY          11
#define DWC_AC_STATE_NET_WAIT_IP        12
#define DWC_AC_STATE_NET_DNS            13
#define DWC_AC_STATE_NET_CHECK          14
#define DWC_AC_STATE_NET_FINISH         15
#define DWC_AC_STATE_COMPLETE           16
#define DWC_AC_STATE_ERROR_CLEANUP      17
#define DWC_AC_STATE_FAILED             18
#define DWC_AC_ERR_NONE                 0
#define DWC_AC_ERR_WCM_FATAL            4
#define DWC_AC_ERR_NO_AP                5
#define DWC_AC_ERR_ALL_AP_FAILED        6
#define DWC_AC_WCM_PHASE_IDLE           3
#define DWC_AC_WCM_PHASE_SEARCH         6
#define DWC_AC_WCM_PHASE_DCF            9
#define DWC_AC_WCM_PHASE_STOPPING       11
#define DWC_AC_WCM_PHASE_FATAL          12
#define DWC_AC_SCAN_FLAG_SCANNED        0x80
#define DWC_AC_SCAN_MODE_PASSIVE        0x200000
#define DWC_AC_SCAN_MODE_ACTIVE         0x300000
#define DWC_AC_SCAN_TIMEOUT_MS          0x96u
#define DWC_AC_MAX_AP_LIST              10
#define DWC_AC_BSS_ENTRY_SIZE           0xc0
#define DWC_AC_AP_STATUS_SIZE           4
#define DWC_AC_SCAN_TARGETS_SIZE        0x144
#define DWC_AC_WEP_INFO_SIZE            0x52
#define DWC_AC_WEP_KEY128_LEN           0x10
#define DWC_AC_WEP_KEY40_LEN            5
#define DWC_AC_MIN_RSSI_SCORE           0x14
#define DWC_AC_CONNECT_MAX_TRIES        3
#define DWC_AC_SSID_TAIL_LEN            10
#define DWC_AC_CONFIG_COPY_LEN          0x20
#define DWC_AC_IP_CONFIG_SIZE           0x58
#define DWC_AC_USER_AP_TYPE_LIMIT       6
#define DWC_AC_HOTSPOT_SSID_LEN         8
#define DWC_AC_HOTSPOT_FREESPOT_LEN     0x0b
#define DWC_AC_MAX_CONFIG_SLOTS         3
#define DWC_AC_MAX_SSID_LEN             0x20
#define DWC_AC_WEP24_IN_LEN             32
#define DWC_AC_WEP24_OUT_LEN            24
#define DWC_AC_WEP13_LEN                13
#define DWC_AC_B64_INVALID              (~0u)
#define DWC_BM_SCAN_BUF_SIZE            0x400
#define DWC_BM_BSSID_LEN                6
#define DWC_BM_WM_ERR_OPERATING         2

/* DWC Account / Auth / HTTP / NetCheck */
#define DWC_ACC_CRC8_POLY               7
#define DWC_ACC_TAG_MASK                127
#define DWC_ACC_METHOD_CRC8             0
#define DWC_ACC_METHOD_MD5              1
#define DWC_ACC_ID_TEXT_BUF_SIZE        44
#define DWC_ACC_ID_OUT_MAX_LEN          21
#define DWC_ACC_LOGIN_ID_BITS           43
#define DWC_ACC_PASSWORD_BITS           32
#define DWC_ACC_ENTROPY_WORDS           8
#define DWC_ACC_FRIEND_TYPE_LOGIN       1
#define DWC_ACC_FRIEND_TYPE_KEY         2
#define DWC_ACC_FRIEND_TYPE_PROFILE     3
#define DWC_AUTH_WORK_SIZE              0x13f4
#define DWC_AUTH_RESULT_SIZE            0x1c4
#define DWC_AUTH_ERR_INIT_CODE          0x4e84
#define DWC_AUTH_ERR_PARSE_CODE         0x4e85
#define DWC_AUTH_ERR_BASE               0x4e20
#define DWC_AUTH_HTTP_ERR_BASE          0x59d8
#define DWC_AUTH_ERR_MEMORY             2
#define DWC_AUTH_ERR_START              4
#define DWC_AUTH_ERR_HTTP_PARSE         12
#define DWC_AUTH_ERR_NO_RETURNCD        14
#define DWC_AUTH_ERR_HTTP_STATUS        18
#define DWC_AUTH_HTTP_OK                200
#define DWC_AUTH_ERRNO_ERANGE           34
#define DWC_AUTH_SDK_VER_MAJOR          3
#define DWC_AUTH_SDK_VER_MINOR          1
#define DWC_AUTH_VER_BUF_SIZE           33
#define DWC_HTTP_WORK_SIZE              0x1c14
#define DWC_HTTP_SSL_CTX_SIZE           0xb68
#define DWC_HTTP_RECV_BUF_SIZE          0x5ea
#define DWC_NETCHECK_WORK_SIZE          0x11f4
#define DWC_NETCHECK_ERR_START          4
#define DWC_NETCHECK_INIT_RESULT        (-99999)

/* DWC Core / Login / Friend / Matchmaking / Transport / Static Init */
#define DWC_INET_STATE_CONNECTING       2
#define DWC_INET_STATE_CONNECTED        4
#define DWC_INET_STATE_DISCONNECTED     6
#define DWC_INET_TEST_RUNNING           1
#define DWC_INET_TEST_DONE              2
#define DWC_INET_TEST_FAILED            3
#define DWC_INET_TEST_ABORTED           4
#define DWC_INET_EXTRA_LEN              8
#define DWC_INGAMESN_MAX_CHARS          0x19u
#define DWC_INGAMESN_BUF_BYTES          0x34
#define DWC_LOGIN_ERR_INET_NOT_READY    (-0xea6a)
#define DWC_MAIN_STATE_ONLINE           3
#define DWC_MAIN_STATE_MATCHING         5
#define DWC_MAIN_STATE_CONNECTED        6
#define DWC_MATCH_TYPE_FRIEND_SCC       2
#define DWC_MATCH_TYPE_SC_SV            3
#define DWC_BUDDY_MSG_VER_BUF_SIZE      12
#define DWC_BUDDY_MSG_VER_CHAR          'v'
#define DWC_BUDDY_MSG_VER_MAX_LEN       10
#define DWC_BUDDY_MSG_PROTOCOL_VER      3
#define DWC_STATUS_TYPE_MATCH_SC        6
#define DWC_STATUS_DELIM_SLASH          '/'
#define DWC_FRIEND_FLAG_TEMP            1
#define DWC_FRIEND_FLAG_KEY             2
#define DWC_FRIEND_FLAG_PROFILE         3
#define DWC_MATCH_KEY_BASE_ID           100
#define DWC_MATCH_KEY_MAX_COUNT         0x9a
#define DWC_MATCH_ALLOC_TYPE            4
#define DWC_MATCH_ERR_ALLOC             (-80001)
#define DWC_MATCH_ERR_CLIENT_CANCEL     (-0x13a2e)
#define DWC_MATCH_ERR_CODE_BASE         0x13880
#define DWC_MATCH_OPT_MIN_COMPLETE      0
#define DWC_MATCH_OPT_SC_CONNECT_BLOCK  1
#define DWC_MATCH_OPT_STATE_CLIENT_WAIT 19
#define DWC_MATCH_OPT_REC_SIZE          32
#define DWC_MATCH_STATE_CLOSING         0x12
#define DWC_MATCH_CMD_MAX_WORDS         0x20
#define DWC_MATCH_CMD_HDR_SIZE          0x14
#define DWC_MATCH_CMD_PKT_SIZE          0x94
#define DWC_MATCH_CMD_DATA_SIZE         0x80
#define DWC_MATCH_CMD_VERSION           3
#define DWC_MATCH_CMD_SEND_RETRIES      5
#define DWC_MATCH_EVAL_MAX_SERVERS      6
#define DWC_MATCH_EVAL_PERCENT_SCALE    100
#define DWC_MATCH_EVAL_MAX_SCORE        0x7fffffff
#define DWC_QR2_KEY_NUMPLAYERS          8
#define DWC_QR2_KEY_MAXPLAYERS          10
#define DWC_QR2_KEY_PID                 50
#define DWC_QR2_KEY_MATCH_TYPE          51
#define DWC_QR2_KEY_GAME_KEY            52
#define DWC_QR2_KEY_VERSION             53
#define DWC_QR2_KEY_EVAL_FLAG           54
#define DWC_XPORT_HDR_SIZE              8
#define DWC_XPORT_TYPE_RELIABLE         1
#define PSZ_STATIC_ARRAY_COUNT          149
#define PSZ_STATIC_SMALL_STRIDE         14
#define PSZ_STATIC_LARGE_STRIDE         28

#define GPI_UTIL_READKV_FUNC_STR        (DAT_020fe554)
#define GPI_UTIL_FILE_STR               (DAT_020fe554 + 36)
#define GPI_UTIL_KEY_EXPR_STR           (DAT_020fe554 + 116)
#define GPI_UTIL_VAL_EXPR_STR           (DAT_020fe554 + 128)
#define GPI_UTIL_BUF_EXPR_STR           (DAT_020fe554 + 208)
#define GPI_UTIL_PARSE_ERR_STR          (DAT_020fe554 + 224)

/* GStats */
#define GSTATS_SOCK_INVALID             (-1)
#define GSTATS_STATE_CONNECTED          5
#define GSTATS_RECV_MIN_FREE            0x80
#define GSTATS_RECV_INIT_CAP            0x100
#define GSTATS_KEY_BUF_SIZE             256
#define GSTATS_VAL_BUF_STRIDE_SHIFT     8
#define GSTATS_DATA_TAG_LEN             6
#define GSTATS_CB_AUTH                  0
#define GSTATS_CB_GET_DATA              1
#define GSTATS_CB_SET_DATA              2
#define GSTATS_CB_GET_PID               3

#define UPPER9_GSTATS_VOL_SOCK()        (((volatile s32 *)&DAT_020fe694)[2])

typedef void (*GstatsAuthCb)(s32 local_id, s32 profile_id, s32 success, const void *errmsg, void *instance);
typedef void (*GstatsGetDataCb)(s32 local_id, s32 profile_id, s32 persist_type, s32 index, s32 success, s32 modified, const void *data, s32 len, void *instance);
typedef void (*GstatsSetDataCb)(s32 local_id, s32 profile_id, s32 persist_type, s32 index, s32 success, s32 modified, void *instance);
typedef void (*GstatsGetPidCb)(s32 local_id, s32 profile_id, s32 success, void *instance);

#define UPPER9_CALL_GSTATS_AUTH(fn, a, b, c, d, e) \
    ((GstatsAuthCb)(fn))((a), (b), (c), (d), (e))
#define UPPER9_CALL_GSTATS_GET(fn, a, b, c, d, e, f, g, h, i) \
    ((GstatsGetDataCb)(fn))((a), (b), (c), (d), (e), (f), (g), (h), (i))
#define UPPER9_CALL_GSTATS_SET(fn, a, b, c, d, e, f, g) \
    ((GstatsSetDataCb)(fn))((a), (b), (c), (d), (e), (f), (g))
#define UPPER9_CALL_GSTATS_PID(fn, a, b, c, d) \
    ((GstatsGetPidCb)(fn))((a), (b), (c), (d))

/* ---- Struct Definitions ---- */

typedef struct GpiCallbackPair {
    void *func;                         /* +0x00 */
    void *user_data;                    /* +0x04 */
} GpiCallbackPair;

typedef struct GpiOperation {
    u32 _pad00[3];                      /* +0x00 */
    GpiCallbackPair callback;           /* +0x0c */
} GpiOperation;

typedef struct GpiSearchData {
    u8 _pad00[0x140];                   /* +0x00 */
    s32 processing;                     /* +0x140 */
    s32 remove_pending;                 /* +0x144 */
} GpiSearchData;

typedef struct GpiSearchOp {
    s32 type;                           /* +0x00 */
    GpiSearchData *data;                /* +0x04 */
    u8 _pad08[0x0c];                    /* +0x08 */
    s32 state;                          /* +0x14 */
    s32 _pad18;                         /* +0x18 */
    s32 result;                         /* +0x1c */
    struct GpiSearchOp *next;           /* +0x20 */
} GpiSearchOp;

typedef struct GpiConnection {
    char error_string[0x100];           /* +0x00 */
    u8 _pad100[0x138];                  /* +0x100 */
    s32 num_searches;                   /* +0x238 */
    u8 _pad23c[0x37c];                  /* +0x23c */
    s32 error_code;                     /* +0x5b8 */
    u8 _pad5bc[0x08];                   /* +0x5bc */
    GpiSearchOp *operation_list;        /* +0x5c4 */
} GpiConnection;

typedef struct Gti2Socket Gti2Socket;
typedef struct Gti2Connection Gti2Connection;

typedef void (*Gti2ConnectAttemptCb)(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 latency, const void *msg, s32 len);
typedef void (*Gti2DumpCb)(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 reset, const u8 *msg, s32 len);
typedef s32 (*Gti2UnrecognizedMsgCb)(Gti2Socket *sock, u32 ip, u16 port, u8 *msg, s32 len);
typedef void (*Gti2ConnectedCb)(Gti2Connection *conn, s32 result, const void *msg, s32 len);
typedef void (*Gti2ReceivedCb)(Gti2Connection *conn, const void *msg, s32 len, s32 reliable);
typedef void (*Gti2FilterCb)(Gti2Connection *conn, s32 filter_id, const void *msg, s32 len, s32 reliable);

struct Gti2Socket {
    u8 _pad00[0x14];                    /* +0x00 */
    s32 close_pending;                  /* +0x14 */
    s32 _unk18;                         /* +0x18 */
    s32 callback_level;                 /* +0x1c */
    Gti2ConnectAttemptCb connect_attempt_cb; /* +0x20 */
    void *socket_error_cb;              /* +0x24 */
    Gti2DumpCb send_dump_cb;            /* +0x28 */
    Gti2DumpCb recv_dump_cb;            /* +0x2c */
    Gti2UnrecognizedMsgCb unrecognized_msg_cb; /* +0x30 */
    u8 _pad34[0x0c];                    /* +0x34 */
    s32 protocol_type;                  /* +0x40 */
    s32 protocol_offset;                /* +0x44 */
};

typedef struct Gti2Buffer {
    u8 *buf;                            /* +0x00 */
    s32 size;                           /* +0x04 */
    s32 len;                            /* +0x08 */
} Gti2Buffer;

typedef struct Gti2IncomingMsg {
    s32 offset;                         /* +0x00 */
    s32 len;                            /* +0x04 */
    s32 type;                           /* +0x08 */
    u16 seq;                            /* +0x0c */
} Gti2IncomingMsg;

typedef struct Gti2OutgoingMsg {
    s32 offset;                         /* +0x00 */
    s32 len;                            /* +0x04 */
    u16 seq;                            /* +0x08 */
} Gti2OutgoingMsg;

struct Gti2Connection {
    u32 ip;                             /* +0x00 */
    u16 port;                           /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    Gti2Socket *socket;                 /* +0x08 */
    s32 state;                          /* +0x0c */
    u8 _pad10[0x08];                    /* +0x10 */
    s32 connect_result;                 /* +0x18 */
    u32 start_time;                     /* +0x1c */
    u32 timeout;                        /* +0x20 */
    s32 callback_level;                 /* +0x24 */
    Gti2ConnectedCb connected_cb;       /* +0x28 */
    Gti2ReceivedCb received_cb;         /* +0x2c */
    u8 _pad30[0x08];                    /* +0x30 */
    void *initial_msg;                  /* +0x38 */
    s32 initial_msg_len;                /* +0x3c */
    u8 _pad40[0x04];                    /* +0x40 */
    Gti2Buffer incoming_buf;            /* +0x44 */
    Gti2Buffer outgoing_buf;            /* +0x50 */
    void *incoming_msgs;                /* +0x5c */
    void *outgoing_msgs;                /* +0x60 */
    u16 next_send_seq;                  /* +0x64 */
    u16 expected_recv_seq;              /* +0x66 */
    u8 response_buf[0x24];              /* +0x68 */
    u32 challenge_time;                 /* +0x8c */
    u8 _pad90[0x08];                    /* +0x90 */
    void *send_filters;                 /* +0x98 */
    void *recv_filters;                 /* +0x9c */
};

/* NATNeg structs */
typedef struct NatNegDetectData {
    s32 words[54];                      /* +0x00 (0xd8 bytes) */
} NatNegDetectData;

typedef void (*NatNegDetectCb)(s32 success, NatNegDetectData nat_data);
typedef void (*NatNegProgressCb)(s32 state, void *user_data);
typedef void (*NatNegCompletedCb)(s32 result, s32 sock, void *peer_addr, void *user_data);

typedef struct NatNegSockAddr {
    u8 len;                             /* +0x00 */
    u8 family;                          /* +0x01 */
    u16 port;                           /* +0x02 */
    u32 ip;                             /* +0x04 */
} NatNegSockAddr;

typedef struct NatNegPacket {
    u8 magic[6];                        /* +0x00 */
    u8 version;                         /* +0x06 */
    u8 packet_type;                     /* +0x07 */
    u32 cookie;                         /* +0x08 */
    union {
        struct {
            u8 port_type;               /* +0x0c */
            u8 client_index;            /* +0x0d */
            u8 neg_result;              /* +0x0e */
            u8 _pad0f;                  /* +0x0f */
            u32 nat_type;               /* +0x10 */
            u32 nat_mapping;            /* +0x14 */
            u8 game_name[0x34];         /* +0x18 */
        } report;
        struct {
            u32 remote_ip;              /* +0x0c */
            u16 remote_port;            /* +0x10 */
            u8 got_data;                /* +0x12 */
            u8 finished;                /* +0x13 */
        } connect;
    } body;
} NatNegPacket;

typedef struct NatNegPkt20 {
    u8 bytes[0x14];
} NatNegPkt20;

typedef struct NatNegPkt21 {
    u8 bytes[0x15];
} NatNegPkt21;

typedef struct NatNegNegotiator {
    s32 negotiate_sock;                 /* +0x00 */
    s32 game_sock;                      /* +0x04 */
    u32 cookie;                         /* +0x08 */
    s32 client_index;                   /* +0x0c */
    s32 state;                          /* +0x10 */
    s32 init_acks[4];                   /* +0x14 */
    s32 retry_count;                    /* +0x24 */
    s32 max_retry_count;                /* +0x28 */
    u32 retry_time;                     /* +0x2c */
    u32 guessed_ip;                     /* +0x30 */
    u16 guessed_port;                   /* +0x34 */
    u8 got_remote_data;                 /* +0x36 */
    u8 send_got_remote_data;            /* +0x37 */
    NatNegProgressCb progress_cb;       /* +0x38 */
    NatNegCompletedCb completed_cb;     /* +0x3c */
    void *user_data;                    /* +0x40 */
    s32 result;                         /* +0x44 */
    s32 connected_sock;                 /* +0x48 */
    NatNegSockAddr connected_addr;      /* +0x4c */
} NatNegNegotiator;

typedef struct NatNegNatState {
    u32 nat_type;                       /* +0x00 */
    s32 detect_sock2;                   /* +0x04 */
    s32 detect_sock1;                   /* +0x08 */
} NatNegNatState;

typedef struct NatNegGlobalState {
    u32 _unk00;                         /* +0x00 */
    u32 _unk04;                         /* +0x04 */
    u32 nat_mapping;                    /* +0x08 */
    NatNegDetectCb detect_cb;           /* +0x0c */
    u32 detect_start_time;              /* +0x10 */
    u32 _pad14[5];                      /* +0x14 */
    u32 matchup1_ip;                    /* +0x28 */
} NatNegGlobalState;

typedef struct NatNegDetectResult {
    u32 _pad00[14];                     /* +0x00 */
    u32 nat_type;                       /* +0x38 */
    u32 nat_mapping;                    /* +0x3c */
} NatNegDetectResult;

/* QR2 structs */
typedef void (*Qr2AddErrorCb)(s32 error, const char *errmsg, void *user_data);
typedef void (*Qr2NatNegCb)(u32 cookie, void *user_data);
typedef void (*Qr2ClientMsgCb)(const u8 *data, s32 len, void *user_data);

typedef struct Qr2Hostent {
    s32 _pad00[3];                      /* +0x00 */
    u32 **addr_list;                    /* +0x0c */
} Qr2Hostent;

typedef struct Qr2NatNegSig {
    u8 bytes[6];                        /* +0x00 */
} Qr2NatNegSig;

typedef struct Qr2Buffer {
    u8 data[0x578];                     /* +0x00 */
    s32 len;                            /* +0x578 */
} Qr2Buffer;

typedef struct Qr2ClientKeySlot {
    NatNegSockAddr addr;                /* +0x00 */
    u32 key;                            /* +0x08 */
    u32 timestamp;                      /* +0x0c */
} Qr2ClientKeySlot;

typedef struct Qr2Record {
    s32 hbsock;                         /* +0x00 */
    u8 _pad04[0x98];                    /* +0x04 */
    Qr2AddErrorCb add_error_cb;         /* +0x9c */
    Qr2NatNegCb natneg_cb;              /* +0xa0 */
    Qr2ClientMsgCb client_msg_cb;       /* +0xa4 */
    u32 _pad_a8;                        /* +0xa8 */
    u32 last_heartbeat;                 /* +0xac */
    u32 last_keepalive;                 /* +0xb0 */
    s32 listed_state;                   /* +0xb4 */
    s32 is_public_retry;                /* +0xb8 */
    u8 _padbc[0x50];                    /* +0xbc */
    void *user_data;                    /* +0x10c */
    u8 query_flags;                     /* +0x110 */
    u8 _pad111[3];                      /* +0x111 */
    Qr2ClientKeySlot key_slots[200];    /* +0x114 */
} Qr2Record;

/* ServerBrowsing structs */
typedef struct SbServer {
    u32 public_ip;                      /* +0x00 */
    u16 public_port;                    /* +0x04 */
    u16 _pad06;                         /* +0x06 */
    u32 private_ip;                     /* +0x08 */
    u16 private_port;                   /* +0x0c */
    u16 _pad0e;                         /* +0x0e */
    u32 icmp_ip;                        /* +0x10 */
    u8 state;                           /* +0x14 */
    u8 flags;                           /* +0x15 */
    u16 _pad16;                         /* +0x16 */
    void *keyvals;                      /* +0x18 */
    u32 updatetime;                     /* +0x1c */
    u32 query_start_time;               /* +0x20 */
    struct SbServer *next;              /* +0x24 */
    u8 split_response_bitmap;           /* +0x28 */
    u8 _pad29[3];                       /* +0x29 */
} SbServer;

typedef struct SbQueryEngine {
    s32 query_ver;                      /* +0x00 */
    s32 max_updates;                    /* +0x04 */
    u8 _pad08[0x08];                    /* +0x08 */
    s32 active_count;                   /* +0x10 */
    u8 pending_queue[0x2c];             /* +0x14 */
} SbQueryEngine;

typedef struct SbKeyField {
    s32 key_id;                         /* +0x00 */
    s32 key_type;                       /* +0x04 */
} SbKeyField;

typedef struct SbSortInfo {
    char key[0x100];                    /* +0x00 */
    u32 compare_mode;                   /* +0x100 */
} SbSortInfo;

typedef struct SbServerList SbServerList;

typedef void (*SbListCallback)(SbServerList *slist, s32 msg, SbServer *server, void *instance);
typedef void (*SbMaploopCallback)(SbServerList *slist, SbServer *server, u32 time_sec, s32 num_maps, const u8 **map_list, void *instance);
typedef void (*SbPlayersearchCallback)(SbServerList *slist, const u8 *nick, u32 ip, u16 port, u32 time_sec, const u8 *gamename, void *instance);
typedef void (*SbSortCmpFn)(void);

struct SbServerList {
    s32 state;                          /* +0x00 */
    void *servers;                      /* +0x04 */
    void *key_list;                     /* +0x08 */
    u8 _pad0c[0x70];                    /* +0x0c */
    char *inbuffer;                     /* +0x7c */
    s32 inbuffer_len;                   /* +0x80 */
    u8 _pad84[0x404];                   /* +0x84 */
    SbListCallback list_cb;             /* +0x488 */
    SbMaploopCallback maploop_cb;       /* +0x48c */
    SbPlayersearchCallback playersearch_cb; /* +0x490 */
    void *instance;                     /* +0x494 */
    SbSortInfo cur_sort;                /* +0x498 */
    SbSortInfo prev_sort;               /* +0x59c */
    s32 sort_ascending;                 /* +0x6a0 */
    u8 _pad6a4[0x10];                   /* +0x6a4 */
    s32 slsocket;                       /* +0x6b4 */
    u32 lan_list_start_time;            /* +0x6b8 */
    u32 _pad6bc;                        /* +0x6bc */
    u8 crypt_key[0x10c];                /* +0x6c0 */
    s32 crypt_initialized;              /* +0x7cc */
};

typedef struct SbServerBrowser {
    SbQueryEngine engine;               /* +0x00 */
    s32 dont_update;                    /* +0x40 */
    u8 _pad44[0x08];                    /* +0x44 */
    SbServerList list;                  /* +0x4c */
    u8 _pad81c[0x0c];                   /* +0x81c */
    s32 max_servers;                    /* +0x828 */
} SbServerBrowser;

/* DWC AC / BM structs */
typedef struct DwcAcInfo {
    u8 _pad00[0x17];                    /* +0x00 */
    u8 ap_type;                         /* +0x17 */
    char ssid_tail[10];                 /* +0x18 */
    u8 forced_ap_type;                  /* +0x22 */
} DwcAcInfo;

typedef struct DwcAcGlobalCtrl {
    u32 _pad00[3];                      /* +0x00 */
    DwcAcInfo *info;                    /* +0x0c */
} DwcAcGlobalCtrl;

typedef struct DwcAcMainFlags {
    u8 _pad00[0x0b];                    /* +0x00 */
    u8 beacon_seen;                     /* +0x0b */
} DwcAcMainFlags;

typedef struct DwcAcConfigSlot {
    u8 _pad00[0x40];                    /* +0x00 */
    u8 ssid_primary[0x20];              /* +0x40 */
    u8 ssid_alt[0x20];                  /* +0x60 */
    u8 wep_key[0x40];                   /* +0x80 */
    u8 ip[4];                           /* +0xc0 */
    u8 gateway[4];                      /* +0xc4 */
    u8 dns1[4];                         /* +0xc8 */
    u8 dns2[4];                         /* +0xcc */
    u8 subnet_bits;                     /* +0xd0 */
    u8 ao_wep_key[0x15];                /* +0xd1 */
    struct {
        u8 mode : 2;
    } wep_mode;                         /* +0xe6 */
    u8 slot_state;                      /* +0xe7 */
    u8 _padE8[0x18];                    /* +0xe8 */
} DwcAcConfigSlot;

typedef struct DwcAcScanTarget {
    union {
        u8 raw;
        struct {
            u8 lo : 4;
            u8 hi : 4;
        } nib;
    } flags;                            /* +0x00 */
    u8 ap_type;                         /* +0x01 */
    u8 _pad02;                          /* +0x02 */
    u8 ssid_len;                        /* +0x03 */
    u8 ssid[0x20];                      /* +0x04 */
} DwcAcScanTarget;

typedef struct DwcAcApStatus {
    u8 connect_err;                     /* +0x00 */
    u8 ap_type;                         /* +0x01 */
    u8 rssi_score;                      /* +0x02 */
    union {
        u8 raw;
        struct {
            u8 lo : 7;
            u8 hi : 1;
        } bits;
    } flags;                            /* +0x03 */
} DwcAcApStatus;

typedef struct DwcAcBssEntry {
    u16 length;                         /* +0x00 */
    u16 rssi;                           /* +0x02 */
    u8 bssid[6];                        /* +0x04 */
    u16 ssid_len;                       /* +0x0a */
    u8 ssid[0x20];                      /* +0x0c */
    u16 capa_info;                      /* +0x2c */
    u8 _pad2e[0x08];                    /* +0x2e */
    u16 channel;                        /* +0x36 */
    u8 _pad38[0x88];                    /* +0x38 */
} DwcAcBssEntry;

typedef struct DwcAcWork {
    DwcAcConfigSlot configs[3];         /* +0x000 */
    DwcAcScanTarget scan_targets[9];    /* +0x300 */
    DwcAcApStatus ap_status[11];        /* +0x444 */
    DwcAcBssEntry bss_entries[11];      /* +0x470 */
    u64 scan_start_tick;                /* +0xcb0 */
    u8 wep_info[0x52];                  /* +0xcb8 */
    u8 _padD0a;                         /* +0xd0a */
    union {
        u8 raw;
        struct {
            u8 lo : 4;
            u8 hi : 4;
        } nib;
    } auth_scan;                        /* +0xd0b */
    union {
        struct {
            u8 ap_filter : 4;
            u8 _hi4 : 4;
        } filt;
        struct {
            u8 _lo6 : 6;
            u8 retry_mode : 2;
        } mode;
    } option;                           /* +0xd0c */
    u8 active_ap_type;                  /* +0xd0d */
    u8 next_state;                      /* +0xd0e */
    u8 cur_scan_idx;                    /* +0xd0f */
    u8 target_count;                    /* +0xd10 */
    s8 cur_channel;                     /* +0xd11 */
    u8 found_ap_count;                  /* +0xd12 */
    u8 cur_ap_idx;                      /* +0xd13 */
    u8 connect_fail_reason;             /* +0xd14 */
    u8 retry_step;                      /* +0xd15 */
    u16 channel_mask;                   /* +0xd16 */
} DwcAcWork;

typedef struct DwcAcIpConfig {
    s32 _unk00;                         /* +0x00 */
    s32 alloc_fn;                       /* +0x04 */
    s32 free_fn;                        /* +0x08 */
    s32 use_dhcp;                       /* +0x0c */
    s32 ip_addr;                        /* +0x10 */
    s32 netmask;                        /* +0x14 */
    s32 gateway;                        /* +0x18 */
    s32 dns1;                           /* +0x1c */
    s32 dns2;                           /* +0x20 */
    s32 _rest[13];                      /* +0x24 */
} DwcAcIpConfig;

typedef struct DwcAcWep24Perm {
    u8 bytes[24];                       /* +0x00 */
} DwcAcWep24Perm;

typedef struct DwcAcKeyTables {
    s8 *key0;                           /* +0x00 */
    s8 *key1;                           /* +0x04 */
    s8 *key2;                           /* +0x08 */
    s8 *key3;                           /* +0x0c */
} DwcAcKeyTables;

typedef struct DwcBmScanParam {
    void *scan_buf;                     /* +0x00 */
    u16 scan_buf_size;                  /* +0x04 */
    u16 channel_list;                   /* +0x06 */
    u16 max_channel_time;               /* +0x08 */
    u8 bssid[6];                        /* +0x0a */
    u16 scan_type;                      /* +0x10 */
} DwcBmScanParam;

typedef struct DwcBmWork {
    u8 _pad000[0xf00];                  /* +0x000 */
    u8 scan_buf[0x400];                 /* +0xf00 */
    DwcBmScanParam scan_param;          /* +0x1300 (0x14 padded) */
    u8 _pad1314[0x30];                  /* +0x1314 */
    void *user_cb;                      /* +0x1344 */
    u8 _pad1348[0x748];                 /* +0x1348 */
    s32 scan_active;                    /* +0x1a90 */
} DwcBmWork;

/* DWC Account / Auth / HTTP / NetCheck structs */
typedef void *(*DwcMemAllocFn)(const char *tag, s32 size);
typedef void (*DwcMemFreeFn)(const char *tag, void *ptr, s32 size);

typedef struct DwcAccTempIdFrame {
    u32 entropy[8];                     /* +0x00 */
    u32 console_id[5];                  /* +0x20 */
} DwcAccTempIdFrame;

typedef struct DwcAccFriendKeyWork {
    u32 pair[2];                        /* +0x00 */
    u8 digest[16];                      /* +0x08 */
    u32 md5_ctx[22];                    /* +0x18 */
    u8 crc_table[256];                  /* +0x70 */
} DwcAccFriendKeyWork;

typedef struct DwcHttpParam {
    const char *url;                    /* +0x00 */
    s32 _unk04;                         /* +0x04 */
    s32 buf_size;                       /* +0x08 */
    DwcMemAllocFn alloc_fn;             /* +0x0c */
    DwcMemFreeFn free_fn;               /* +0x10 */
    s32 use_ssl;                        /* +0x14 */
    s32 _unk18;                         /* +0x18 */
} DwcHttpParam;

typedef struct DwcHttpDynBuf {
    char *base;                         /* +0x00 */
    union {
        s32 len;
        char *cur;
    } pos;                              /* +0x04 */
    union {
        s32 cap;
        char *end;
    } limit;                            /* +0x08 */
} DwcHttpDynBuf;

typedef struct DwcHttpWork {
    u8 _pad0000[0x1000];                /* +0x0000 */
    u8 initialized;                     /* +0x1000 */
    u8 _pad1001[3];                     /* +0x1001 */
    DwcHttpParam cfg;                   /* +0x1004 */
    s32 error;                          /* +0x1020 */
    u8 _pad1024[0x9a8];                 /* +0x1024 */
    void *ssl_ctx;                      /* +0x19cc */
    void *recv_buf;                     /* +0x19d0 */
    u8 _pad19d4[0x20];                  /* +0x19d4 */
    s32 post_item_count;                /* +0x19f4 */
    DwcHttpDynBuf req_buf;              /* +0x19f8 */
    u32 _pad1a04;                       /* +0x1a04 */
    u8 resp_buf[0x28];                  /* +0x1a08 */
    s32 sock_fd;                        /* +0x1a30 */
    s32 thread_state;                   /* +0x1a34 */
    u8 _pad1a38[0x1dc];                 /* +0x1a38 */
} DwcHttpWork;

typedef struct DwcHttpLabelEntry {
    char *label;                        /* +0x00 */
    char *value;                        /* +0x04 */
} DwcHttpLabelEntry;

typedef struct DwcHttpLabelTable {
    DwcHttpLabelEntry *entries;         /* +0x00 */
    s32 max_idx;                        /* +0x04 */
    s32 count;                          /* +0x08 */
} DwcHttpLabelTable;

typedef struct DwcAuthParam {
    char ingamesn[0x32];                /* +0x00 */
    u16 ingamesn_term;                  /* +0x32 */
    char gsbrcd[0x0c];                  /* +0x34 */
    DwcMemAllocFn alloc_fn;             /* +0x40 */
    DwcMemFreeFn free_fn;               /* +0x44 */
} DwcAuthParam;

typedef struct DwcAuthResult {
    u32 return_code;                    /* +0x000 */
    char returncd_str[4];               /* +0x004 */
    char datetime_str[15];              /* +0x008 */
    char locator_str[0x33];             /* +0x017 */
    char token_str[0x12d];              /* +0x04a */
    char challenge_str[9];              /* +0x177 */
    char cookie_str[0x44];              /* +0x180 */
} DwcAuthResult;

typedef struct DwcAuthWork {
    u8 _pad0000[0x1004];                /* +0x0000 */
    s32 last_error;                     /* +0x1004 */
    DwcAuthResult result;               /* +0x1008 */
    DwcAuthParam cfg;                   /* +0x11cc */
    u8 _pad1214[0x100];                 /* +0x1214 */
    DwcHttpWork *http;                  /* +0x1314 */
    u8 _pad1318[0xdc];                  /* +0x1318 */
} DwcAuthWork;

typedef struct DwcAuthGlobal {
    s32 state;                          /* +0x00 */
    s32 result_flag;                    /* +0x04 */
    DwcAuthWork *work;                  /* +0x08 */
} DwcAuthGlobal;

typedef struct DwcAuthDeviceRecord {
    char userid[14];                    /* +0x00 (0) */
    char passwd[7];                     /* +0x0e (14) */
    char gamecd[5];                     /* +0x15 (21) */
    char makercd[3];                    /* +0x1a (26) */
    char unitcd[2];                     /* +0x1d (29) */
    char macadr[13];                    /* +0x1f (31) */
    char lang[3];                       /* +0x2c (44) */
    char birth[5];                      /* +0x2f (47) */
    char devtime[13];                   /* +0x34 (52) */
    char bssid[13];                     /* +0x41 (65) */
    char ssid[33];                      /* +0x4e (78) */
    char apinfo[15];                    /* +0x6f (111) */
    u16 devname[11];                    /* +0x7e (126) */
} DwcAuthDeviceRecord;

typedef struct DwcNetCheckParam {
    DwcMemAllocFn alloc_fn;             /* +0x00 */
    DwcMemFreeFn free_fn;               /* +0x04 */
    s32 extra;                          /* +0x08 */
} DwcNetCheckParam;

typedef struct DwcNetCheckWork {
    u8 _pad0000[0x1004];                /* +0x0000 */
    s32 result_code;                    /* +0x1004 */
    u8 _pad1008[0x100];                 /* +0x1008 */
    DwcNetCheckParam cfg;               /* +0x1108 */
    void *buf1;                         /* +0x1114 */
    void *buf2;                         /* +0x1118 */
    u8 _pad111c[0xc0];                  /* +0x111c */
    u8 thread_queue[0x18];              /* +0x11dc */
} DwcNetCheckWork;

typedef struct DwcNetCheckGlobal {
    DwcNetCheckWork *work;              /* +0x00 */
    s32 state;                          /* +0x04 */
    s32 _unk08;                         /* +0x08 */
    s32 _unk0c;                         /* +0x0c */
    s32 _unk10;                         /* +0x10 */
    DwcHttpWork *http;                  /* +0x14 */
} DwcNetCheckGlobal;

/* DWC Core / Login / Friend / Matchmaking / Transport structs */
typedef void (*DwcMatchedCb)(s32 error, s32 cancel, void *user_data);
typedef void (*DwcMatchedSccCb)(s32 error, s32 cancel, s32 is_self, s32 is_server, s32 idx, void *user_data);
typedef void (*DwcTransportSendCb)(s32 size, void *aid_conn);

typedef struct DwcInetWork {
    s32 ac_result;                      /* +0x00 */
    u16 state;                          /* +0x04 */
    u16 link_active;                    /* +0x06 */
    s32 _unk08;                         /* +0x08 */
    u8 connect_failed;                  /* +0x0c */
    u8 _pad0d[3];                       /* +0x0d */
    u32 test_state;                     /* +0x10 */
    char ssid[0x20];                    /* +0x14 */
    char wep_key[0x20];                 /* +0x34 */
    s32 wep_mode;                       /* +0x54 */
    char extra[8];                      /* +0x58 */
} DwcInetWork;

typedef struct DwcInetGlobal {
    s32 _unk00;                         /* +0x00 */
    DwcInetWork *work;                  /* +0x04 */
} DwcInetGlobal;

typedef struct DwcMainControl {
    u8 _pad000[0x24];                   /* +0x000 */
    s32 state;                          /* +0x024 */
    u8 _pad028[4];                      /* +0x028 */
    u8 my_aid;                          /* +0x02c */
    u8 _pad02d;                         /* +0x02d */
    u16 ingamesn[0x1a];                 /* +0x02e */
    u8 _pad062[2];                      /* +0x062 */
    s32 profile_id;                     /* +0x064 */
    s32 game_id;                        /* +0x068 */
    s32 _unk06c;                        /* +0x06c */
    void *login_cb;                     /* +0x070 */
    void *login_cb_arg;                 /* +0x074 */
    u8 _pad078[8];                      /* +0x078 */
    DwcMatchedCb matched_cb;            /* +0x080 */
    void *matched_cb_arg;               /* +0x084 */
    DwcMatchedSccCb matched_scc_cb;     /* +0x088 */
    void *matched_scc_cb_arg;           /* +0x08c */
    u8 _pad090[0x2f5];                  /* +0x090 */
    u8 num_hosts;                       /* +0x385 */
    u8 _pad386[7];                      /* +0x386 */
    volatile u8 match_type;             /* +0x38d */
    u8 _pad38e[0xde];                   /* +0x38e */
    s32 host_pids[43];                  /* +0x46c */
    s32 match_cancel_flag;              /* +0x518 */
    u8 _pad51c[0x12c];                  /* +0x51c */
    u8 aid_list[32];                    /* +0x648 */
    u32 aid_bitmap;                     /* +0x668 */
} DwcMainControl;

typedef struct DwcGpBuddyMessage {
    s32 profile_id;                     /* +0x00 */
    s32 _unk04;                         /* +0x04 */
    char *text;                         /* +0x08 */
} DwcGpBuddyMessage;

typedef struct DwcGpBuddyStatus {
    s32 profile_id;                     /* +0x00 */
    s32 status_type;                    /* +0x04 */
    char status_str[0x100];             /* +0x08 */
    char location_str[0x10c];           /* +0x108 */
} DwcGpBuddyStatus;

typedef struct DwcFriendData {
    s32 words[3];                       /* +0x00 (12 bytes) */
} DwcFriendData;

typedef struct DwcFriendSlot {
    DwcFriendData data;                 /* +0x00 (12 bytes) */
} DwcFriendSlot;

typedef struct DwcFriendControl {
    s32 state;                          /* +0x00 */
    void *gp_conn;                      /* +0x04 */
    s32 _f08;                           /* +0x08 */
    s32 _f0c;                           /* +0x0c */
    s32 _f10;                           /* +0x10 */
    s32 friend_list_len;                /* +0x14 */
    DwcFriendSlot *friend_list;         /* +0x18 */
    u8 buddy_update_idx;                /* +0x1c */
    u8 dirty;                           /* +0x1d */
    u8 buddy_update_state;              /* +0x1e */
    u8 _pad1f;                          /* +0x1f */
    s32 _f20;                           /* +0x20 */
    s32 _f24;                           /* +0x24 */
    void *player_name;                  /* +0x28 */
    s32 _f2c;                           /* +0x2c */
    s32 _f30;                           /* +0x30 */
    s32 _f34;                           /* +0x34 */
    s32 _f38;                           /* +0x38 */
    s32 _f3c;                           /* +0x3c */
    s32 _f40;                           /* +0x40 */
    s32 _f44;                           /* +0x44 */
    s32 _f48;                           /* +0x48 */
    s32 _f4c;                           /* +0x4c */
    s32 _f50;                           /* +0x50 */
    s32 _f54;                           /* +0x54 */
    s32 _f58;                           /* +0x58 */
    s32 _f5c;                           /* +0x5c */
} DwcFriendControl;

typedef struct DwcFriendGlobal {
    s32 _pad00[3];                      /* +0x00 */
    DwcFriendControl *ctrl;             /* +0x0c */
} DwcFriendGlobal;

typedef struct DwcGpProfileSearchMsg {
    u32 result;                         /* +0x00 */
    u32 profile_id;                     /* +0x04 */
    u8 _pad08[0x86];                    /* +0x08 */
    char uniquenick[24];                /* +0x8e (142) */
} DwcGpProfileSearchMsg;

typedef struct DwcMatchKeyEntry {
    u8 key_id;                          /* +0x00 */
    u8 is_string;                       /* +0x01 */
    u16 _pad02;                         /* +0x02 */
    char *key_name;                     /* +0x04 */
    void *value_ptr;                    /* +0x08 */
} DwcMatchKeyEntry;

typedef struct DwcMatchOptMinComplete {
    u8 valid;                           /* +0x00 */
    u8 min_entry;                       /* +0x01 */
    u8 _pad02[2];                       /* +0x02 */
    u32 timeout_ms;                     /* +0x04 */
    u32 _unk08;                         /* +0x08 */
    u32 _unk0c;                         /* +0x0c */
    u64 start_tick;                     /* +0x10 */
    u64 update_tick;                    /* +0x18 */
} DwcMatchOptMinComplete;

typedef struct DwcMatchOptGlobal {
    DwcMatchOptMinComplete *min_complete; /* +0x00 */
    u8 _pad04[24];                      /* +0x04 */
    u8 sc_connect_block;                /* +0x1c */
    u8 sc_block_reset;                  /* +0x1d */
} DwcMatchOptGlobal;

typedef struct DwcMatchControl {
    u32 _pad000;                        /* +0x000 */
    s32 *gt2_socket_ptr;                /* +0x004 */
    u8 _pad008[5];                      /* +0x008 */
    u8 cancel_state;                    /* +0x00d */
    u8 _pad00e[6];                      /* +0x00e */
    u8 num_entry;                       /* +0x014 */
    u8 match_type;                      /* +0x015 */
    u8 max_entry;                       /* +0x016 */
    u8 _pad017[3];                      /* +0x017 */
    u16 local_port;                     /* +0x01a */
    u32 local_ip;                       /* +0x01c */
    s32 game_key_val;                   /* +0x020 */
    s32 node_ips[32];                   /* +0x024 */
    u16 node_ports[32];                 /* +0x0a4 */
    s32 server_browser;                 /* +0x0e4 */
    u8 _pad0e8[0x0c];                   /* +0x0e8 */
    s32 node_pids[32];                  /* +0x0f4 */
    u8 _pad174[0x28];                   /* +0x174 */
    u32 nn_cookie;                      /* +0x19c */
    s32 match_state;                    /* +0x1a0 */
    u32 _pad1a4;                        /* +0x1a4 */
    u8 close_state;                     /* +0x1a8 */
    u8 qr2_shutdown_flag;               /* +0x1a9 */
    u8 _pad1aa[0x46];                   /* +0x1aa */
    u64 state_tick;                     /* +0x1f0 */
    u8 _pad1f8[8];                      /* +0x1f8 */
    s32 profile_id;                     /* +0x200 */
    u32 _pad204;                        /* +0x204 */
    s32 wait_close_flag;                /* +0x208 */
    u32 _pad20c;                        /* +0x20c */
    s32 node_pub_ips[32];               /* +0x210 */
    u16 node_pub_ports[32];             /* +0x290 */
    u8 node_aids[32];                   /* +0x2d0 */
    u32 aid_bitmap;                     /* +0x2f0 */
} DwcMatchControl;

typedef struct DwcMatchMagic5 {
    u8 bytes[5];                        /* +0x00 */
} DwcMatchMagic5;

typedef struct DwcMatchCmdHeader {
    u8 magic[4];                        /* +0x00 */
    s32 version;                        /* +0x04 */
    u8 cmd;                             /* +0x08 */
    u8 data_len;                        /* +0x09 */
    u16 port;                           /* +0x0a */
    u32 ip;                             /* +0x0c */
    s32 profile_id;                     /* +0x10 */
} DwcMatchCmdHeader;

typedef struct DwcMatchCmdPacket {
    DwcMatchCmdHeader hdr;              /* +0x00 */
    u8 payload[0x80];                   /* +0x14 */
} DwcMatchCmdPacket;

typedef struct DwcTransportSlot {
    void *send_buf;                     /* +0x00 */
    s32 _f04;                           /* +0x04 */
    s32 _f08;                           /* +0x08 */
    s32 sent_bytes;                     /* +0x0c */
    s32 _f10;                           /* +0x10 */
    s32 total_bytes;                    /* +0x14 */
    s32 _f18;                           /* +0x18 */
    u8 active;                          /* +0x1c */
} DwcTransportSlot;

typedef struct DwcTransportGlobal {
    u8 _pad000[0x600];                  /* +0x000 */
    DwcTransportSendCb send_cb;         /* +0x600 */
    u8 _pad604[0x0c];                   /* +0x604 */
    u16 max_chunk_size;                 /* +0x610 */
} DwcTransportGlobal;

typedef struct Gbucket {
    char *name;                         /* +0x00 */
    s32 type;                           /* +0x04 */
} Gbucket;

typedef struct GstatsSockState {
    s32 _pad00[2];                      /* +0x00 */
    s32 sock;                           /* +0x08 */
} GstatsSockState;

typedef struct GstatsCallbackEntry {
    s32 type;                           /* +0x00 */
    s32 local_id;                       /* +0x04 */
    s32 profile_id;                     /* +0x08 */
    s32 persist_type;                   /* +0x0c */
    s32 data_index;                     /* +0x10 */
    void *instance;                     /* +0x14 */
    void *callback;                     /* +0x18 */
} GstatsCallbackEntry;

typedef struct GstatsState {
    void *callback_list;                /* +0x00 */
    s32 _pad04[2];                      /* +0x04 */
    s32 recv_len;                       /* +0x0c */
    s32 _pad10;                         /* +0x10 */
    s32 recv_cap;                       /* +0x14 */
    s32 _pad18[2];                      /* +0x18 */
    s32 val_buf_toggle;                 /* +0x20 */
    s32 _pad24;                         /* +0x24 */
    char *recv_buf;                     /* +0x28 */
    s32 conn_state;                     /* +0x2c */
} GstatsState;

/* ---- Symbol Bridges: Globals ---- */
#define g_GpiSearchFuncStr              DAT_020fe050
#define g_GpiSearchOomErrStr            DAT_020fe0bc
#define g_GpiSearchFileStr              DAT_020fe178
#define g_GpiSearchAssertExpr           DAT_020fe49c
#define g_GpiRnTagStr                   DAT_020fe4ec
#define g_GpiUnexpectedDataErrStr       DAT_020fe4f4
#define g_GpiOutOfMemErrStr             DAT_020fe524
#define g_GpiRcTagStr                   DAT_020fe534
#define g_GpiValForKeyFuncStr           DAT_020fe544
#define g_GpiUtilFileStr                DAT_020fe578
#define g_GpiErrorTagStr                DAT_020fe594
#define g_GpiErrKeyStr                  DAT_020fe59c
#define g_GpiErrMsgKeyStr               DAT_020fe5a4
#define g_GpiFatalKeyStr                DAT_020fe5b0
#define g_GpiAssertCmdExpr              DAT_020fe5b8
#define g_GpiAssertKeyExpr              DAT_020fe5c8
#define g_GpiAssertValExpr              DAT_020fe5d4
#define g_GpiAssertLenExpr              DAT_020fe5e4
#define g_GbucketAssertConcatFunc       DAT_020fe658
#define g_GbucketAssertFile             DAT_020fe66c
#define g_GbucketAssertStrExpr          DAT_020fe678
#define g_GstatsSockState               DAT_020fe694
#define g_GstatsEmptyStr                DAT_020fe700
#define g_GstatsBackslashStr            DAT_020fe704
#define g_GstatsKeyPauthr               DAT_020fe708
#define g_GstatsKeyLid                  DAT_020fe710
#define g_GstatsKeyErrmsg               DAT_020fe714
#define g_GstatsKeyGetpidr              DAT_020fe71c
#define g_GstatsKeyGetpdr               DAT_020fe724
#define g_GstatsKeyPid                  DAT_020fe72c
#define g_GstatsKeyMod                  DAT_020fe730
#define g_GstatsKeyLength               DAT_020fe734
#define g_GstatsTagData                 DAT_020fe73c
#define g_GstatsKeySetpdr               DAT_020fe744
#define g_GstatsState                   DAT_0211d094
#define g_GstatsValBuf                  DAT_0211d0c4

#define g_Gti2AuthFuncStr               DAT_020fe78c
#define g_Gti2AuthKeyStr                DAT_020fe7a0
#define g_Gti2AuthBufExpr               DAT_020fe7c4
#define g_Gti2AuthFileStr               DAT_020fe7cc
#define g_Gti2DumpCbFuncStr             DAT_020fe8d8
#define g_Gti2RecvCbFuncStr             DAT_020fe914
#define g_Gti2ConnCbFuncStr             DAT_020fe92c
#define g_Gti2SendFilterFuncStr         DAT_020fe944
#define g_Gti2RecvFilterFuncStr         DAT_020fe974
#define g_Gti2ConnAttemptFuncStr        DAT_020fe990
#define g_Gti2UnrecogFuncStr            DAT_020fe9ac
#define g_Gti2AssertSockExpr            DAT_020fe9cc
#define g_Gti2CbFileStr                 DAT_020fe9d4
#define g_Gti2AssertSockConnExpr        DAT_020fe9e4
#define g_Gti2AssertConnExpr            DAT_020fe9fc
#define g_Gti2SendFuncStr               DAT_020fea08
#define g_Gti2AssertVdpLenExpr          DAT_020fea40
#define g_Gti2MainFileStr               DAT_020fea7c
#define g_Gti2MagicBytes                DAT_020feab4

#define g_NatNegNatState                DAT_020feb28
#define g_NatNegMagicBytes              DAT_020feb34
#define g_GsAvailStatus                 DAT_0211cf6c
#define g_NatNegGameName                DAT_0211cfc8
#define g_NatNegGlobals                 DAT_0211d744
#define g_NatNegDetectData              DAT_0211d770
#define g_NatNegDetectResult            DAT_0211d7c4

#define g_Qr2NatNegSig                  DAT_020f5f2c
#define g_Qr2HeartbeatErrStr            DAT_020ff950
#define g_Qr2BroadcastIpStr             DAT_020ff98c

#define g_Qr2RegisteredKeyNames         DAT_020ffb78
#define g_SbKeyFmtStr                   DAT_02100000
#define g_SbReleaseStrPtr               DAT_02100004
#define g_SbAllKeysFuncStr              DAT_02100028
#define g_SbEmptyStr                    DAT_02100090
#define g_SbServerListFileStr           DAT_021000a0
#define g_SbAssertZeroExpr              DAT_02100110
#define g_SbEndOfListMarker             DAT_02100114
#define g_SbNullServer                  DAT_0211dba4
#define g_SbCurSortList                 DAT_0211dbac

#define g_DwcAcWildcardBssid            DAT_020ec174
#define g_DwcAcEmptySsid                DAT_020ec17c
#define g_DwcAcHotspotSsid2             DAT_020f5f3c
#define g_DwcAcHotspotSsid3             DAT_020f5f4c
#define g_DwcAcDefaultIpConfig          DAT_020f5f8c
#define g_DwcAcWep24Perm                DAT_020f5fe7
#define g_DwcAcWep13Perm                DAT_020f6000
#define g_DwcAcWep13NibbleBox           DAT_020f6010
#define g_DwcAcHotspotSsid1             DAT_02100140
#define g_DwcAcKeyTables                DAT_02100158
#define g_DwcAcGlobalCtrl               DAT_0211dbb4
#define g_DwcBmWork                     DAT_0211dbc8

#define g_DwcGsMallocSym                D_020e0651
#define g_DwcGsFreeSym                  D_020e065d
#define g_DwcGsReallocSym               D_020e0671
#define g_DwcGsMemAlignSym              D_020e0681
#define g_DwcAccAuthIdFmt               DAT_02100204
#define g_DwcAuthHttpParam              DAT_02100214
#define g_DwcAuthHttpParamRef           DAT_a_02100214
#define g_DwcAuthAllocTag               DAT_02100258
#define g_DwcAuthDefaultUrl             DAT_02100278
#define g_DwcAuthHdrDate                DAT_021002b4
#define g_DwcAuthHdrHttpResult          DAT_021002bc
#define g_DwcAuthHdrReturnCd            DAT_021002c8
#define g_DwcAuthHdrToken               DAT_021002d4
#define g_DwcAuthHdrLocator             DAT_021002dc
#define g_DwcAuthHdrChallenge           DAT_021002e4
#define g_DwcAuthHdrDatetime            DAT_021002f0
#define g_DwcAuthHdrSetCookie           DAT_021002fc
#define g_DwcAuthSdkVerFmt              DAT_02100394
#define g_DwcAuthKeySdkVer              DAT_021003a0
#define g_DwcAuthKeyUserId              DAT_021003a8
#define g_DwcAuthKeyPasswd              DAT_021003b0
#define g_DwcAuthKeyBssid               DAT_021003b8
#define g_DwcAuthKeyApInfo              DAT_021003c0
#define g_DwcAuthKeyGameCd              DAT_021003c8
#define g_DwcAuthKeyMakerCd             DAT_021003d0
#define g_DwcAuthKeyUnitCd              DAT_021003d8
#define g_DwcAuthKeyMacAdr              DAT_021003e0
#define g_DwcAuthKeyLang                DAT_021003e8
#define g_DwcAuthKeyBirth               DAT_021003f0
#define g_DwcAuthKeyDevTime             DAT_021003f8
#define g_DwcAuthKeyDevName             DAT_02100400
#define g_DwcAuthKeySsid                DAT_02100408
#define g_DwcAuthUserAgentFmt           DAT_02100410
#define g_DwcAuthHdrUserAgent           DAT_02100428
#define g_DwcAuthHdrGameCd              DAT_02100434
#define g_DwcHttpSslAllocTag            DAT_02100474
#define g_DwcHttpRecvAllocTag           DAT_0210048c
#define g_DwcHttpCrLfCrLf               DAT_021004b8
#define g_DwcHttpHeaderFmt              DAT_02100590
#define g_DwcHttpPostFirstFmt           DAT_0210059c
#define g_DwcHttpPostNextFmt            DAT_021005a0
#define g_DwcHttpLabelAllocTag          DAT_02100600
#define g_DwcHttpValueAllocTag          DAT_02100620
#define g_DwcHttpLabelFreeTag           DAT_02100640
#define g_DwcHttpValueFreeTag           DAT_0210065c
#define g_DwcNetCheckAllocTag           DAT_021006f8
#define g_DwcNetCheckHttpAllocTag       DAT_0210070c
#define g_DwcNetCheckHttpFreeTag        DAT_0210071c
#define g_DwcNetCheckBuf1FreeTag        DAT_0210072c
#define g_DwcNetCheckBuf2FreeTag        DAT_02100748
#define g_DwcNetCheckWorkFreeTag        DAT_02100768
#define g_DwcAuthErrno                  DAT_02101db0
#define g_OsThreadState                 DAT_021181a0
#define g_DwcAuthGlobal                 DAT_0211dbd8
#define g_DwcAuthDeviceInfoBuf          DAT_0211dbe4
#define g_DwcNetCheckGlobal             DAT_0211dbfc

#define g_DwcMatchEvalWeights           DAT_020f6024
#define g_StaticInitObjA                DAT_020f8e5c
#define g_StaticInitObjB                DAT_020f8e6c
#define g_DwcBuddyMsgPrefix             DAT_02101718
#define g_DwcBuddyMsgCmdTag             DAT_02101720
#define g_DwcStatusKeyNumEntry          DAT_02101728
#define g_DwcStatusKeyMaxEntry          DAT_0210172c
#define g_DwcMatchEvalKeyStr            DAT_021017c0
#define g_DwcMatchCmdMagic              DAT_0210183c
#define g_StaticInitObjE                DAT_02108da4
#define g_StaticInitObjC                DAT_02108db2
#define g_StaticInitObjD                DAT_02108dc0
#define g_StaticInitObjF                DAT_02108e20
#define g_StaticInitObjG                DAT_02108e3c
#define g_StaticInitObjH                DAT_02108e58
#define g_StaticInitTableSmall          DAT_0210b340
#define g_StaticInitTableLarge          DAT_0210d1e8
#define g_DwcInetGlobal                 DAT_0211dc9c
#define g_DwcMainCtrl                   DAT_0211dcbc
#define g_DwcFriendGlobal               DAT_0211de50
#define g_DwcFriendGlobalUnk            UNK_0211de50
#define g_DwcMatchOptGlobal             DAT_0211de64
#define g_DwcMatchKeyTable              DAT_0211de84
#define g_DwcTransportGlobal            DAT_0211e5e4

/* ---- Symbol Bridges: Functions ---- */
#define Upper9_SetNewHandler            FUN_02000b9c
#define Upper9_DefaultNewHandler        FUN_02000c34
#define Upper9_Abs                      FUN_02000ec4
#define Upper9_AssertFail               FUN_02000edc
#define Upper9_MemCpy                   FUN_020014d4
#define Upper9_MemMove                  FUN_020014f4
#define Upper9_MemCmp                   FUN_020015ac
#define Upper9_Rand                     FUN_02003a78
#define Upper9_SRand                    FUN_02003aac
#define Upper9_StrLen                   FUN_02003c70
#define Upper9_StrCpy                   FUN_02003c8c
#define Upper9_StrCat                   FUN_02003da4
#define Upper9_StrCmp                   FUN_02003e24
#define Upper9_StrNCmp                  FUN_02003f38
#define Upper9_StrChr                   FUN_02003f6c
#define Upper9_StrStr                   FUN_02003fa8
#define Upper9_StrToul                  FUN_02005738
#define Upper9_StrTol                   FUN_020057d0
#define Upper9_Atoi                     FUN_02005898
#define Upper9_WcsLen                   FUN_02005920
#define Upper9_StrCaseCmp               FUN_020083f4
#define Upper9_ConstructArray           FUN_0200c394
#define Upper9_GetHostByName            FUN_0202820c
#define Upper9_SocSetResolver           FUN_02028398
#define Upper9_WcmEndSearchAsync        FUN_0202dd84
#define Upper9_WcmConnectAsync          FUN_0202de28
#define Upper9_WcmDisconnectAsync       FUN_0202e02c
#define Upper9_WcmTerminateAsync        FUN_0202e148
#define Upper9_WcmGetPhase              FUN_0202e358
#define Upper9_WcmGetConfig             FUN_0202fe9c
#define Upper9_StaticSmallCtor          FUN_0203fd88
#define Upper9_StaticLargeCtor          FUN_0204682c
#define Upper9_WmGetAllowedChannels     FUN_02053840
#define Upper9_WmGetDispersionScanTime  FUN_02053980
#define Upper9_WmStartScanEx            FUN_020540c0
#define Upper9_Md5Init                  FUN_020577bc
#define Upper9_Md5Update                FUN_020577fc
#define Upper9_Md5GetHash               FUN_020578c4
#define Upper9_Crc8InitTable            FUN_0205fcdc
#define Upper9_Crc8Calc                 FUN_0205fe54
#define Upper9_CpuFill16                FUN_020654b4
#define Upper9_CpuFill32                FUN_02065510
#define Upper9_CpuCopy8                 FUN_02065774
#define Upper9_OsSPrintf                FUN_02066274
#define Upper9_OsSNPrintf               FUN_020662b4
#define Upper9_OsGetThreadPriority      FUN_02066c60
#define Upper9_OsInitThreadQueue        FUN_02067184
#define Upper9_DcInvalidateRange        FUN_020673d4
#define Upper9_OsGetTick                FUN_02067e0c

#define Gs_SetMemCallbacks              FUN_020c7bb8

#define Gs_ArrayNew                     FUN_020c6da8
#define Gs_ArrayLength                  FUN_020c6e0c
#define Gs_ArrayNth                     FUN_020c6e10
#define Gs_ArrayAppend                  FUN_020c6e28
#define Gs_ArrayDeleteAt                FUN_020c6eec
#define Gs_ArraySort                    FUN_020c6f1c
#define Gs_TableNew                     FUN_020c70b8
#define Gs_Socket                       FUN_020c7468
#define Gs_CloseSocket                  FUN_020c7478
#define Gs_SockRecv                     FUN_020c74fc
#define Gs_SockRecvFrom                 FUN_020c750c
#define Gs_SockSend                     FUN_020c7530
#define Gs_SockSendTo                   FUN_020c7540
#define Gs_InetAddr                     FUN_020c7590
#define Gs_CanReceiveOnSocket           FUN_020c7694
#define Gs_CurrentTime                  FUN_020c7824
#define Gs_MsSleep                      FUN_020c7864
#define Gs_Malloc                       FUN_020c7bcc
#define Gs_Realloc                      FUN_020c7bdc
#define Gs_Free                         FUN_020c7bec
#define Gs_AvailCheckStart              FUN_020c7c7c

#define Gpi_CallErrorCallback           FUN_020cb778
#define Gpi_AddCallback                 FUN_020cb81c
#define Gpi_RemoveOperation             FUN_020ce7d0
#define Gpi_ProcessSearch               FUN_020cfdbc
#define Gpi_ProcessSearches             FUN_020d157c
#define Gpi_ProcessRevokeNotification   FUN_020d170c
#define Gpi_ProcessRevokeCheckReply     FUN_020d17a4
#define Gpi_CheckForError               FUN_020d1888
#define Gpi_ValueForKey                 FUN_020d191c
#define Gpi_ReadKeyAndValue             FUN_020d1a30
#define Gpi_SetError                    FUN_020d1b58
#define Gpi_SetErrorString              FUN_020d1b74

#define Gbucket_Concat                  FUN_020d1dc4
#define Gbucket_SetValue                FUN_020d1f0c
#define Gbucket_GetValue                FUN_020d1f58
#define Gbucket_DoFind                  FUN_020d1f70

#define Gstats_Disconnect               FUN_020d1fb0
#define Gstats_Think                    FUN_020d2010
#define Gstats_ValueForKey              FUN_020d2110
#define Gstats_ValueForKeySafe          FUN_020d2198
#define Gstats_CanReceive               FUN_020d21ac
#define Gstats_FindCallback             FUN_020d220c
#define Gstats_ProcessAuthReply         FUN_020d2264
#define Gstats_ProcessGetPidReply       FUN_020d22d4
#define Gstats_ProcessGetDataReply      FUN_020d2334
#define Gstats_ProcessSetDataReply      FUN_020d23d4
#define Gstats_ProcessBuffer            FUN_020d24d0
#define Gstats_DispatchCallback         FUN_020d2524

#define Gti2_CheckChallenge             FUN_020d28a4
#define Gti2_GetChallenge               FUN_020d290c
#define Gti2_GetResponse                FUN_020d29bc
#define Gti2_CheckResponse              FUN_020d2a70
#define Gti2_BufferFreeSpace            FUN_020d2ab4
#define Gti2_BufferWriteByte            FUN_020d2abc
#define Gti2_BufferWriteU16             FUN_020d2af0
#define Gti2_BufferWriteData            FUN_020d2b30
#define Gti2_BufferShorten              FUN_020d2b88
#define Gti2_ConnectAttemptCallback     FUN_020d2c48
#define Gti2_ConnectedCallback          FUN_020d2cf0
#define Gti2_ReceivedCallback           FUN_020d2d78
#define Gti2_SendFilterCallback         FUN_020d2ee8
#define Gti2_RecvFilterCallback         FUN_020d2f8c
#define Gti2_DumpCallback               FUN_020d3030
#define Gti2_UnrecognizedMsgCallback    FUN_020d30e0
#define Gti2_NewOutgoingConnection      FUN_020d3174
#define Gti2_StartConnectionAttempt     FUN_020d31ac
#define Gti2_SendConnectionData         FUN_020d3288
#define Gti2_ConnectionConnected        FUN_020d3424
#define Gti2_ThinkSocket                FUN_020d34d4
#define Gti2_Connect                    FUN_020d350c
#define Gti2_Send                       FUN_020d3600
#define Gti2_CloseAllConnectionsHard    FUN_020d36ec
#define Gti2_ReadU16BE                  FUN_020d37a4
#define Gti2_SeqCompare                 FUN_020d37c8
#define Gti2_ConnectionCleanup          FUN_020d37d0
#define Gti2_HandleUnrecognizedMsg      FUN_020d3828
#define Gti2_HandleBufferOverflow       FUN_020d3834
#define Gti2_HandleAck                  FUN_020d3850
#define Gti2_HandleAppMessage           FUN_020d3950
#define Gti2_HandleClientChallenge      FUN_020d39bc
#define Gti2_HandleServerChallenge      FUN_020d3a28
#define Gti2_HandleClientResponse       FUN_020d3abc
#define Gti2_HandleAccept               FUN_020d3b78
#define Gti2_HandleReject               FUN_020d3bac
#define Gti2_HandleClose                FUN_020d3bf4
#define Gti2_HandleReliableMessage      FUN_020d3c24
#define Gti2_AddIncomingMessage         FUN_020d3cc8
#define Gti2_RemoveIncomingMessage      FUN_020d3dd8
#define Gti2_CheckIncomingMessages      FUN_020d3e34
#define Gti2_ScheduleAck                FUN_020d3e84
#define Gti2_HandleIncomingReliable     FUN_020d3ea4
#define Gti2_HandleAckPacket            FUN_020d3fb0
#define Gti2_HandleNackPacket           FUN_020d3fe4
#define Gti2_HandlePingPacket           FUN_020d4078
#define Gti2_HandlePongPacket           FUN_020d4080
#define Gti2_HandleClosedPacket         FUN_020d40dc
#define Gti2_HandleUnreliableMessage    FUN_020d4104
#define Gti2_HandleConnectionReset      FUN_020d4340
#define Gti2_AddOutgoingMessage         FUN_020d4538
#define Gti2_BeginReliableMessage       FUN_020d4584
#define Gti2_SendClientResponse         FUN_020d4790
#define Gti2_SendAccept                 FUN_020d4ab0
#define Gti2_ResendMessage              FUN_020d4b14
#define Gti2_SendMessage                FUN_020d4b70
#define Gti2_FindSocketConnection       FUN_020d4bc0
#define Gti2_FreeSocket                 FUN_020d4d60
#define Gti2_FreeConnection             FUN_020d4ee4
#define Gti2_SendUnreliableMessage      FUN_020d48fc
#define Gti2_StringToAddress            FUN_020d51c0
#define Gti2_AddressToString            FUN_020d514c
#define Gti2_MessageCheck               FUN_020d52c8

#define NatNeg_ProcessDetectPkt         FUN_020d5544
#define NatNeg_FinishDetect             FUN_020d554c
#define NatNeg_FindByCookie             FUN_020d5774
#define NatNeg_AddNegotiator            FUN_020d57b4
#define NatNeg_RemoveNegotiator         FUN_020d5808
#define NatNeg_CheckPacketHeader        FUN_020d5864
#define NatNeg_SendPacket               FUN_020d5880
#define NatNeg_SendReport               FUN_020d5918
#define NatNeg_StartReport              FUN_020d59c8
#define NatNeg_SendInitPackets          FUN_020d5a28
#define NatNeg_SendPingPacket           FUN_020d5bcc
#define NatNeg_ThinkDetection           FUN_020d5c90
#define NatNeg_ResolveServers           FUN_020d5d84
#define NatNeg_BeginInternal            FUN_020d5df0
#define NatNeg_Cancel                   FUN_020d5e78
#define NatNeg_SendConnectAck           FUN_020d6094
#define NatNeg_ProcessConnectPkt        FUN_020d6124
#define NatNeg_ProcessPingPkt           FUN_020d6190
#define NatNeg_ProcessInitOrReportPkt   FUN_020d61fc
#define NatNeg_ProcessIncomingData      FUN_020d62b0

#define Qr2_CheckSendHeartbeat          FUN_020d65a8
#define Qr2_BufferAddInt                FUN_020d6750
#define Qr2_BufferAddString             FUN_020d6770
#define Qr2_RegisterKey                 FUN_020d77c0
#define Qr2_ResolveAddr                 FUN_020d67f4
#define Qr2_BuildQueryResponse          FUN_020d6cb0
#define Qr2_BuildSplitResponse          FUN_020d6ce8
#define Qr2_ProcessQueryPacket          FUN_020d6ee4
#define Qr2_ProcessClientMessage        FUN_020d6fdc
#define Qr2_RegisterClientKey           FUN_020d70d4
#define Qr2_SendKeepAlive               FUN_020d751c
#define Qr2_SendStateChanged            FUN_020d7568

#define Goa_Decrypt                     FUN_020d7994
#define Sb_FifoAddBack                  FUN_020d79b4
#define Sb_FifoAddFront                 FUN_020d79d4
#define Sb_QueryEnginePushServer        FUN_020d7a50
#define Sb_QueryEngineUpdateServer      FUN_020d7c70
#define Sb_QueryEngineAddQueryKey       FUN_020d803c
#define Sb_ServerSetIntValue            FUN_020d8134
#define Sb_ServerGetStringValue         FUN_020d8158
#define Sb_ServerGetIntValue            FUN_020d81b0
#define Sb_ServerGetFloatValue          FUN_020d8224
#define Sb_BrowserSendNatNegMessage     FUN_020d8a48
#define Sb_BrowserGetServer             FUN_020d8b30
#define Sb_BrowserCount                 FUN_020d8b3c
#define Sb_BrowserSort                  FUN_020d8b48
#define Sb_KeyValFree                   FUN_020d8628
#define Sb_KeyValHash                   FUN_020d8640
#define Sb_KeyValCompare                FUN_020d864c
#define Sb_ServerAlloc                  FUN_020d8668
#define Sb_ServerSetFlags               FUN_020d86cc
#define Sb_ServerIsNull                 FUN_020d86e4
#define Sb_BrowserUpdate                FUN_020d8978
#define Sb_BrowserThink                 FUN_020d8ad0
#define Sb_ComparePrevSort              FUN_020d8b8c
#define Sb_CompareInt                   FUN_020d8ca4
#define Sb_CompareFloat                 FUN_020d8cf0
#define Sb_CompareStrCase               FUN_020d8da4
#define Sb_CompareStrNoCase             FUN_020d8dfc
#define Sb_ServerListSort               FUN_020d8e54
#define Sb_ServerListAppendServer       FUN_020d8f18
#define Sb_ServerListFindByIpPort       FUN_020d8f78
#define Sb_ServerListNth                FUN_020d9030
#define Sb_ServerListInternKey          FUN_020d90c8
#define Sb_NullTermStrLen               FUN_020d915c
#define Sb_ServerListOnDisconnect       FUN_020d9280
#define Sb_ServerListSendAll            FUN_020d9580
#define Sb_ServerListConnectAndSend     FUN_020d95f4
#define Sb_ServerListClearKeys          FUN_020d9800
#define Sb_ServerListDisconnect         FUN_020d9840
#define Sb_ServerHeaderLen              FUN_020d9930
#define Sb_FullKeysPresent              FUN_020d9958
#define Sb_AllKeysPresent               FUN_020d99a8
#define Sb_ParseServerIpPort            FUN_020d9a44
#define Sb_ParseServerKeys              FUN_020d9a88
#define Sb_ParseServer                  FUN_020d9c8c
#define Sb_ServerListSetError           FUN_020d9d58
#define Sb_ProcessIncomingList          FUN_020d9d60
#define Sb_ProcessKeyList               FUN_020da05c
#define Sb_ProcessPlayerSearch          FUN_020da0e4
#define Sb_ProcessMapLoop               FUN_020da200
#define Sb_ProcessPushServer            FUN_020da348
#define Sb_ProcessIncomingMessages      FUN_020da3e8
#define Sb_ServerListThinkTcp           FUN_020da518
#define Sb_ServerListSendMessage        FUN_020da5c4
#define Sb_ServerListThinkLan           FUN_020da6f8

#define DwcAc_Process                   FUN_020da920
#define DwcAc_GetWork                   FUN_020dac74
#define DwcAc_SetState                  FUN_020dacb8
#define DwcAc_GetState                  FUN_020dad04
#define DwcAc_SetError                  FUN_020dad18
#define DwcAc_StoreConnectedInfo        FUN_020dad3c
#define DwcAc_Cleanup                   FUN_020dadac
#define DwcAc_GetConnectedApType        FUN_020dadd0
#define DwcAc_MapApTypeToSlot           FUN_020dada0
#define DwcAc_OnBeaconReceived          FUN_020dae58
#define DwcAc_MatchSsidList             FUN_020dafe0
#define DwcAc_MatchActiveBss            FUN_020db038
#define DwcAc_InsertOrUpdateAp          FUN_020db0b8
#define DwcAc_AppendNewAp               FUN_020db154
#define DwcAc_UpdateExistingAp          FUN_020db19c
#define DwcAc_SortApByRssi              FUN_020db1f0
#define DwcAc_ProcessConnect            FUN_020db2f8
#define DwcAc_PrepareWepAndConnect      FUN_020db324
#define DwcAc_PollWcmConnect            FUN_020db3f0
#define DwcAc_SelectApType              FUN_020db4e0
#define DwcAc_GetWcmAuthOption          FUN_020db634
#define DwcAc_GetWcmBaseOption          FUN_020db650
#define DwcAc_BuildWepKey               FUN_020db66c
#define DwcAc_ProcessErrorCleanup       FUN_020db7f8
#define DwcAc_SetupScanTargets          FUN_020db958
#define DwcAc_CollectPassiveTargets     FUN_020dba0c
#define DwcAc_CollectHotspotTargets     FUN_020dba54
#define DwcAc_CollectUserTargets        FUN_020dbaf4
#define DwcAc_CountActiveTargets        FUN_020dbba8
#define DwcAc_FindFirstActiveTarget     FUN_020dbc1c
#define DwcAc_ProcessDisconnect         FUN_020dbc54
#define DwcAc_ProcessScan               FUN_020dbcf0
#define DwcAc_MarkChannelSeen           FUN_020dbd68
#define DwcAc_NextScanChannel           FUN_020dbd90
#define DwcAc_StartWcmScan              FUN_020dbddc
#define DwcAc_RestartPassiveScan        FUN_020dbf48
#define DwcAc_StepActiveScan            FUN_020dbf88
#define DwcAc_StepHotspotScan           FUN_020dc064
#define DwcAc_AdvanceScanPhase          FUN_020dc148
#define DwcAc_SelectNextCandidateAp     FUN_020dc1cc
#define DwcAc_BeginHotspotScan          FUN_020dc264
#define DwcAc_SetScanParam              FUN_020dc2ac
#define DwcAc_StartConnectFlow          FUN_020dc2c8
#define DwcAc_ProcessNetSetup           FUN_020dc320
#define DwcAc_NetStartSoc               FUN_020dc3d4
#define DwcAc_NetWaitIp                 FUN_020dc414
#define DwcAc_NetCheckDns               FUN_020dc48c
#define DwcAc_NetPollCheck              FUN_020dc4ac
#define DwcAc_NetFinish                 FUN_020dc504
#define DwcAc_NetShutdownSoc            FUN_020dc518
#define DwcAc_FillIpConfig              FUN_020dc540
#define DwcAc_PackIpBytes               FUN_020dc5c8
#define DwcAc_PrefixToMask              FUN_020dc60c
#define DwcAc_ApplyStaticDns            FUN_020dc648
#define DwcAc_DecodeHotspotWepB         FUN_020dc6d4
#define DwcAc_ExtractSsidTail           FUN_020dc6ec
#define DwcAc_DecodeHotspotWepA         FUN_020dc734
#define DwcAc_DecodeWep24               FUN_020dc740
#define DwcAc_DecodeWep13               FUN_020dc800
#define DwcAc_Base64DecodeChar          FUN_020dc8e4
#define DwcAc_Base64Decode              FUN_020dc92c
#define DwcBm_ScanCallback              FUN_020dca3c
#define DwcBm_StartScan                 FUN_020dccd4
#define DwcBm_ProcessTest               FUN_020dceb0
#define DwcBm_FinishTest                FUN_020dd0c8
#define DwcAcc_InitUserData             FUN_020dd154
#define DwcAcc_GetUserId                FUN_020dd1dc
#define DwcAcc_GetPassword              FUN_020dd1f4
#define DwcAcc_GetFriendKey             FUN_020dd1f8
#define DwcAcc_GetGsProfileId           FUN_020dd208
#define DwcAcc_SetUserId                FUN_020dd20c
#define DwcAcc_SetPassword              FUN_020dd224
#define DwcAcc_GetFriendDataType        FUN_020dd244
#define DwcAcc_IsBuddy                  FUN_020dd270
#define DwcAcc_GetFriendFlag            FUN_020dd2c8
#define DwcAcc_SetLoginFlag             FUN_020dd2e0
#define DwcAcc_SetBuddyFlag             FUN_020dd2fc
#define DwcAcc_SetFriendStatus          FUN_020dd334
#define DwcAcc_ClearFriendData          FUN_020dd37c
#define DwcAcc_ComputeFriendKey         FUN_020dd3a0
#define DwcAcc_EncodeBase32             FUN_020dd4e4
#define DwcAcc_FormatAuthId             FUN_020dd528
#define DwcAcc_CreateTempLoginId        FUN_020dd5e0
#define DwcAcc_GetFriendProfileId       FUN_020dd83c
#define DwcAcc_SetFriendProfileId       FUN_020dd8f0
#define DwcAcc_FormatFriendLoginId      FUN_020dd910
#define DwcAcc_CompareFriendData        FUN_020dd920
#define DwcAuth_Create                  FUN_020dd9c4
#define DwcAuth_StartThread             FUN_020dda7c
#define DwcAuth_Destroy                 FUN_020ddb54
#define DwcAuth_StartHttpRequest        FUN_020ddc48
#define DwcAuth_ParseHttpResponse       FUN_020ddfec
#define DwcAuth_BuildPostBody           FUN_020de1bc
#define DwcAuth_AppendDeviceFields      FUN_020de4e8
#define DwcHttp_Create                  FUN_020de748
#define DwcHttp_PrepareRequest          FUN_020de820
#define DwcHttp_StartThread             FUN_020de888
#define DwcHttp_Destroy                 FUN_020decec
#define DwcHttp_InitRequestBuffer       FUN_020ded6c
#define DwcHttp_AddHeaderItem           FUN_020dedf8
#define DwcHttp_AddPostBase64Item       FUN_020dee90
#define DwcHttp_AllocBuffer             FUN_020defb8
#define DwcHttp_GrowBuffer              FUN_020df018
#define DwcHttp_ParseUrl                FUN_020df080
#define DwcHttp_AddLabelValue           FUN_020df174
#define DwcHttp_GetHeaderValue          FUN_020df414
#define DwcHttp_GetBodyValue            FUN_020df450
#define DwcHttp_GetCookieValue          FUN_020df484
#define DwcNetCheck_Create              FUN_020df4f8
#define DwcNetCheck_Finish              FUN_020df594
#define DwcNetCheck_Abort               FUN_020df62c
#define DwcNetCheck_StartThread         FUN_020df6b4
#define DwcAuth_ParseHttpDate           FUN_020e0134
#define Dwc_Base64Encode                FUN_020e02a8
#define Dwc_IsError                     FUN_020e0558
#define Dwc_Alloc                       FUN_020e05ac
#define Dwc_Free                        FUN_020e05d8
#define DwcInet_ConnectAp               FUN_020e0770
#define DwcInet_Process                 FUN_020e07e0
#define DwcInet_GetStatus               FUN_020e088c
#define Dwc_GetValueFromString          FUN_020e0abc
#define Dwc_RandRange                   FUN_020e0b68
#define Dwc_StrLen16                    FUN_020e0c38
#define Dwc_LoginAsync                  FUN_020e1098
#define Dwc_GetMainState                FUN_020e1534
#define Dwc_SetMainState                FUN_020e170c
#define Dwc_BuildAidBitmap              FUN_020e1758
#define Dwc_OnMatchedCallback           FUN_020e1908
#define Dwc_OnGpBuddyMessage            FUN_020e1a34
#define DwcLogin_GetUserData            FUN_020e1ea8
#define DwcLogin_SetError               FUN_020e1ebc
#define DwcFriend_GetStatus             FUN_020e2480
#define DwcFriend_Init                  FUN_020e26b0
#define DwcFriend_GetProfileIdByIdx     FUN_020e2a24
#define DwcFriend_NotifyStatusChange    FUN_020e2b28
#define DwcFriend_DeleteDuplicate       FUN_020e2db0
#define DwcFriend_DeduplicateList       FUN_020e2e4c
#define DwcFriend_GetBuddyStatusInfo    FUN_020e2f28
#define DwcFriend_OnProfileSearchReply  FUN_020e32ac
#define DwcMatch_AddIntKey              FUN_020e35d4
#define DwcMatch_SetOption              FUN_020e36d8
#define DwcMatch_ProcessBuddyCmd        FUN_020e49c0
#define DwcMatch_SetError               FUN_020e4a2c
#define DwcMatch_CancelMatch            FUN_020e4abc
#define DwcMatch_OnCancelDone           FUN_020e4c30
#define DwcMatch_RemoveNodeAt           FUN_020e4db8
#define DwcMatch_SyncAidList            FUN_020e4f6c
#define DwcMatch_SendCommand            FUN_020e5b38
#define DwcMatch_DispatchCommand        FUN_020e5cc8
#define DwcMatch_FinishCancel           FUN_020e7a8c
#define DwcMatch_AbortWaitClose         FUN_020e7b60
#define DwcMatch_AllocKeyId             FUN_020e8348
#define DwcMatch_ShuffleEvalRank        FUN_020e8f40
#define DwcMatch_Qr2ServerKeyCallback   FUN_020e9058
#define DwcMatch_ProcessIncomingPacket  FUN_020e9260
#define DwcMatch_GetControl             FUN_020e961c
#define DwcMatch_SetState               FUN_020e9628
#define DwcXport_CanSend                FUN_020e97bc
#define DwcXport_SendReliable           FUN_020e9830
#define DwcXport_BuildHeader            FUN_020e9984
#define DwcXport_GetSlot                FUN_020e9bd4
#define DwcXport_SendGt2                FUN_020e9c0c
#define DwcXport_GetSendFreeSpace       FUN_020e9e80
#define Dwc_ReadDeviceInfo              FUN_020e9ebc
#define Dwc_InitNvramWork               FUN_020ea6cc
#define Dwc_ResetNvramBackup            FUN_020eacb4
#define Dwc_GetConsoleIdentity          FUN_020eae44
#define Dwc_IsNvramDirty                FUN_020eae84
#define Psz_StaticInitTables            FUN_020eb38c

/* ---- Extern Data Declarations ---- */
extern const char DAT_020fe050[];
extern const char DAT_020fe0bc[];
extern const char DAT_020fe178[];
extern const char DAT_020fe49c[];
extern const char DAT_020fe4ec[];
extern const char DAT_020fe4f4[];
extern const char DAT_020fe524[];
extern const char DAT_020fe534[];
extern const char DAT_020fe544[];
extern const char DAT_020fe554[];
extern const char DAT_020fe578[];
extern const char DAT_020fe594[];
extern const char DAT_020fe59c[];
extern const char DAT_020fe5a4[];
extern const char DAT_020fe5b0[];
extern const char DAT_020fe5b8[];
extern const char DAT_020fe5c8[];
extern const char DAT_020fe5d4[];
extern const char DAT_020fe5e4[];
extern const char DAT_020fe658[];
extern const char DAT_020fe66c[];
extern const char DAT_020fe678[];
extern GstatsSockState DAT_020fe694;
extern const char DAT_020fe700[];
extern const char DAT_020fe704[];
extern const char DAT_020fe708[];
extern const char DAT_020fe710[];
extern const char DAT_020fe714[];
extern const char DAT_020fe71c[];
extern const char DAT_020fe724[];
extern const char DAT_020fe72c[];
extern const char DAT_020fe730[];
extern const char DAT_020fe734[];
extern const char DAT_020fe73c[];
extern const char DAT_020fe744[];
extern GstatsState DAT_0211d094;
extern char DAT_0211d0c4[];
extern const char DAT_020fe78c[];
extern const char DAT_020fe7a0[];
extern const char DAT_020fe7c4[];
extern const char DAT_020fe7cc[];
extern const char DAT_020fe8d8[];
extern const char DAT_020fe914[];
extern const char DAT_020fe92c[];
extern const char DAT_020fe944[];
extern const char DAT_020fe974[];
extern const char DAT_020fe990[];
extern const char DAT_020fe9ac[];
extern const char DAT_020fe9cc[];
extern const char DAT_020fe9d4[];
extern const char DAT_020fe9e4[];
extern const char DAT_020fe9fc[];
extern const char DAT_020fea08[];
extern const char DAT_020fea40[];
extern const char DAT_020fea7c[];
extern const char DAT_020feab4[];
extern NatNegNatState DAT_020feb28;
extern const u8 DAT_020feb34[6];
extern s32 DAT_0211cf6c;
extern const char DAT_0211cfc8[];
extern NatNegGlobalState DAT_0211d744;
extern NatNegDetectData DAT_0211d770;
extern NatNegDetectResult DAT_0211d7c4;
extern const Qr2NatNegSig DAT_020f5f2c;
extern const char DAT_020ff950[];
extern const char DAT_020ff98c[];
extern const char *DAT_020ffb78[];
extern const char DAT_02100000[];
extern char *DAT_02100004;
extern const char DAT_02100028[];
extern const char DAT_02100090[];
extern const char DAT_021000a0[];
extern const char DAT_02100110[];
extern const u8 DAT_02100114[];
extern SbServer *DAT_0211dba4;
extern SbServerList *DAT_0211dbac;
extern const u8 DAT_020ec174[];
extern const u8 DAT_020ec17c[];
extern const char DAT_020f5f3c[];
extern const char DAT_020f5f4c[];
extern const DwcAcIpConfig DAT_020f5f8c;
extern const DwcAcWep24Perm DAT_020f5fe7;
extern u8 DAT_020f6000[];
extern u8 DAT_020f6010[];
extern const char DAT_02100140[];
extern DwcAcKeyTables DAT_02100158;
extern DwcAcGlobalCtrl DAT_0211dbb4;
extern DwcBmWork *DAT_0211dbc8;
extern const u8 D_020e0651[];
extern const u8 D_020e065d[];
extern const u8 D_020e0671[];
extern const u8 D_020e0681[];
extern const char DAT_02100204[];
extern DwcHttpParam DAT_02100214;
extern DwcHttpParam DAT_a_02100214;
extern const char DAT_02100258[];
extern const char DAT_02100278[];
extern const char DAT_021002b4[];
extern const char DAT_021002bc[];
extern const char DAT_021002c8[];
extern const char DAT_021002d4[];
extern const char DAT_021002dc[];
extern const char DAT_021002e4[];
extern const char DAT_021002f0[];
extern const char DAT_021002fc[];
extern const char DAT_02100394[];
extern const char DAT_021003a0[];
extern const char DAT_021003a8[];
extern const char DAT_021003b0[];
extern const char DAT_021003b8[];
extern const char DAT_021003c0[];
extern const char DAT_021003c8[];
extern const char DAT_021003d0[];
extern const char DAT_021003d8[];
extern const char DAT_021003e0[];
extern const char DAT_021003e8[];
extern const char DAT_021003f0[];
extern const char DAT_021003f8[];
extern const char DAT_02100400[];
extern const char DAT_02100408[];
extern const char DAT_02100410[];
extern const char DAT_02100428[];
extern const char DAT_02100434[];
extern const char DAT_02100474[];
extern const char DAT_0210048c[];
extern const char DAT_021004b8[];
extern const char DAT_02100590[];
extern const char DAT_0210059c[];
extern const char DAT_021005a0[];
extern const char DAT_02100600[];
extern const char DAT_02100620[];
extern const char DAT_02100640[];
extern const char DAT_0210065c[];
extern const char DAT_021006f8[];
extern const char DAT_0210070c[];
extern const char DAT_0210071c[];
extern const char DAT_0210072c[];
extern const char DAT_02100748[];
extern const char DAT_02100768[];
extern s32 DAT_02101db0;
extern s32 DAT_021181a0[];
extern DwcAuthGlobal DAT_0211dbd8;
extern s32 DAT_0211dbe4[];
extern DwcNetCheckGlobal DAT_0211dbfc;
extern s32 DAT_020f6024[];
extern u8 DAT_020f8e5c[];
extern u8 DAT_020f8e6c[];
extern const char DAT_02101718[];
extern const char DAT_02101720[];
extern const char DAT_02101728[];
extern const char DAT_0210172c[];
extern const char DAT_021017c0[];
extern const DwcMatchMagic5 DAT_0210183c;
extern u8 DAT_02108da4[];
extern u8 DAT_02108db2[];
extern u8 DAT_02108dc0[];
extern u8 DAT_02108e20[];
extern u8 DAT_02108e3c[];
extern u8 DAT_02108e58[];
extern u8 DAT_0210b340[];
extern u8 DAT_0210d1e8[];
extern DwcInetGlobal DAT_0211dc9c;
extern DwcMainControl *DAT_0211dcbc;
extern DwcFriendGlobal DAT_0211de50;
extern DwcFriendGlobal UNK_0211de50;
extern DwcMatchOptGlobal DAT_0211de64;
extern DwcMatchKeyEntry DAT_0211de84[];
extern DwcTransportGlobal *DAT_0211e5e4;

/* ---- Extern Function Declarations ---- */
extern void FUN_02000b9c(void *handler);
extern void FUN_02000c34(void);
extern s32 FUN_02000ec4(s32 val);
extern void FUN_02000edc(const char *expr, const char *file, const char *func, s32 line);
#pragma thumb off
extern void *FUN_020014d4(void *dst, const void *src, u32 len);
extern void FUN_020014f4(void *dst, const void *src, s32 len);
#pragma thumb on
extern s32 FUN_020015ac(const void *a, const void *b, s32 len);
extern s32 FUN_02003a78(void);
extern void FUN_02003aac(u32 seed);
extern s32 FUN_02003c70(const char *str);
extern char *FUN_02003c8c(char *dst, const char *src);
extern char *FUN_02003da4(char *dst, const char *src);
extern s32 FUN_02003e24(const char *a, const char *b);
extern char *FUN_02003f6c(const char *str, s32 ch);
extern char *FUN_02003fa8(const char *haystack, const char *needle);
extern s32 FUN_02005738(const char *str, char **endptr, s32 base);
extern s32 FUN_020057d0(const char *str, char **endptr, s32 base);
extern s32 FUN_02005898(const char *str);
extern u32 FUN_02005920(const u16 *wstr);
extern s32 FUN_020083f4(const char *a, const char *b);
extern u32 FUN_0200c394(void *arr, u32 count, u32 elem_size, void *ctor, void *dtor);
extern Qr2Hostent *FUN_0202820c(const char *hostname);
extern void FUN_02028398(s32 *dns1, s32 *dns2);
extern s32 FUN_0202dd84(void);
extern void FUN_0202de28(void *bss_desc, void *wep_info, s32 option);
extern void FUN_0202e02c(void);
extern void FUN_0202e148(void);
extern s32 FUN_0202e358(void);
extern void *FUN_0202fe9c(s32 idx);
extern u32 FUN_0203fd88(void *obj);
extern u32 FUN_0204682c(void *obj);
extern u16 FUN_02053840(void);
extern u16 FUN_02053980(void);
extern s32 FUN_020540c0(void (*cb)(void), DwcBmScanParam *param);
#pragma thumb off
extern void FUN_020577bc(void *md5_ctx);
extern void FUN_020577fc(void *md5_ctx, const void *data, u32 len);
extern void FUN_020578c4(void *digest_out, void *md5_ctx);
extern void FUN_0205fcdc(void *crc_table, s32 poly);
extern u32 FUN_0205fe54(void *crc_table, const void *data, u32 len);
#pragma thumb on
extern void FUN_020654b4(u16 data, void *dest, u32 size);
extern void FUN_02065510(u32 data, void *dest, u32 size);
#pragma thumb off
extern void FUN_02065774(const void *src, void *dest, u32 size);
extern s32 FUN_020662b4(char *dst, s32 len, const char *fmt, ...);
#pragma thumb on
extern s32 FUN_02066274(char *dst, const char *fmt, ...);
extern s32 FUN_02066c60(s32 thread);
extern void FUN_02067184(void *queue);
extern void FUN_020673d4(void *addr, s32 len);
extern u64 FUN_02067e0c(void);

extern void FUN_020c7bb8(const void *m, const void *r, const void *f, const void *a);

extern void *FUN_020c6da8(s32 elem_size, s32 initial_num, s32 elem_free_fn);
extern s32 FUN_020c6e0c(void *darray);
extern void *FUN_020c6e10(void *darray, s32 idx);
extern void FUN_020c6e28(void *darray, const void *elem);
extern void FUN_020c6eec(void *darray, s32 idx);
extern void FUN_020c6f1c(void *darray, SbSortCmpFn cmp);
extern void *FUN_020c70b8(s32 elem_size, s32 num_buckets, s32 grow_by, void *hash_fn, void *cmp_fn, void *free_fn);
extern s32 FUN_020c7468(s32 family, s32 type, s32 proto);
extern void FUN_020c7478(s32 sock);
extern s32 FUN_020c74fc(s32 sock, void *buf, s32 len, s32 flags);
extern s32 FUN_020c750c(s32 sock, void *buf, s32 len, s32 flags, void *from_addr, s32 *addr_len);
extern s32 FUN_020c7530(s32 sock, const void *buf, s32 len, s32 flags);
extern s32 FUN_020c7540(s32 sock, const void *buf, s32 len, s32 flags, const void *addr, s32 addr_len);
extern u32 FUN_020c7590(const char *ip_str);
extern s32 FUN_020c7694(s32 sock);
extern u32 FUN_020c7824(void);
extern void FUN_020c7864(s32 ms);
extern void *FUN_020c7bcc(s32 size);
extern void *FUN_020c7bdc(void *ptr, s32 size);
extern void FUN_020c7bec(void *ptr);
extern void FUN_020c7c7c(s32 game_id);

extern void FUN_020cb778(void *conn, s32 result, s32 fatal);
extern s32 FUN_020cb81c(void *conn, GpiCallbackPair cb, void *arg, void *op, s32 type);
extern void FUN_020ce7d0(void *conn, void *op);
extern s32 FUN_020cfdbc(void *conn, GpiSearchOp *op);
extern s32 FUN_020d1888(GpiConnection **conn_ptr, const char *input, s32 call_error_cb);
extern s32 FUN_020d191c(const char *command, const char *key, char *value, s32 len);
extern void FUN_020d1b58(void *conn, s32 error_code, const char *msg);
extern void FUN_020d1b74(void *conn, const char *msg);

extern void *FUN_020d1f0c(Gbucket *bucket, const void *value);
extern void *FUN_020d1f58(Gbucket *bucket);
extern Gbucket *FUN_020d1f70(void *set, const char *name);

extern void FUN_020d1fb0(void);
extern const char *FUN_020d2198(const char *msg, const char *key);
extern s32 FUN_020d21ac(s32 sock);
extern s32 FUN_020d220c(s32 cb_type, s32 local_id, s32 persist_type);
extern s32 FUN_020d24d0(char *buf, s32 len);
extern void FUN_020d2524(s32 cb_index, s32 success, s32 modified, const void *data, s32 len);

extern s32 FUN_020d28a4(const char *challenge);
extern u8 *FUN_020d290c(u8 *challenge_out);
extern char *FUN_020d29bc(char *response_out, const char *challenge);
extern s32 FUN_020d2a70(const void *response, const void *expected);
extern s32 FUN_020d2ab4(Gti2Buffer *buf);
extern void FUN_020d2abc(Gti2Buffer *buf, u8 byte_val);
extern void FUN_020d2af0(Gti2Buffer *buf, u16 val);
extern void FUN_020d2b30(Gti2Buffer *buf, const void *data, s32 len);
extern void FUN_020d2b88(Gti2Buffer *buf, s32 start, s32 shorten_by);
extern s32 FUN_020d2c48(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 latency, const void *msg, s32 len);
extern s32 FUN_020d2cf0(Gti2Connection *conn, s32 result, const void *msg, s32 len);
extern s32 FUN_020d2d78(Gti2Connection *conn, const void *msg, s32 len, s32 reliable);
extern s32 FUN_020d2ee8(Gti2Connection *conn, s32 filter_id, const void *msg, s32 len, s32 reliable);
extern s32 FUN_020d2f8c(Gti2Connection *conn, s32 filter_id, const void *msg, s32 len, s32 reliable);
extern s32 FUN_020d3030(Gti2Socket *sock, Gti2Connection *conn, u32 ip, u16 port, s32 reset, const u8 *msg, s32 len, s32 is_send);
extern s32 FUN_020d30e0(Gti2Socket *sock, u32 ip, u16 port, u8 *msg, s32 len, s32 *handled);
extern s32 FUN_020d3174(Gti2Socket *sock, Gti2Connection **out_conn, u32 ip, u16 port);
extern s32 FUN_020d31ac(Gti2Connection *conn, const void *msg, s32 len, s32 timeout);
extern s32 FUN_020d3288(Gti2Connection *conn, const void *data, s32 len);
extern void FUN_020d3424(Gti2Connection *conn);
extern void FUN_020d34d4(Gti2Socket *sock);
extern void FUN_020d36ec(s32 gt2_sock);
extern u16 FUN_020d37a4(const void *buf, s32 offset);
extern s16 FUN_020d37c8(s32 a, s32 b);
extern s32 FUN_020d37d0(Gti2Connection *conn, s32 result, s32 send_closed);
extern s32 FUN_020d3828(Gti2Connection *conn);
extern s32 FUN_020d3834(Gti2Connection *conn);
extern s32 FUN_020d3850(Gti2Connection *conn, s32 ack_seq);
extern s32 FUN_020d3950(Gti2Connection *conn, const void *msg, s32 len);
extern s32 FUN_020d39bc(Gti2Connection *conn, const void *msg, s32 len);
extern s32 FUN_020d3a28(Gti2Connection *conn, const char *msg, s32 len);
extern s32 FUN_020d3abc(Gti2Connection *conn, const char *msg, s32 len);
extern s32 FUN_020d3b78(Gti2Connection *conn);
extern s32 FUN_020d3bac(Gti2Connection *conn, const void *msg, s32 len);
extern s32 FUN_020d3bf4(Gti2Connection *conn);
extern s32 FUN_020d3c24(Gti2Connection *conn, s32 msg_type, const void *msg, s32 len);
extern s32 FUN_020d3cc8(Gti2Connection *conn, s32 msg_type, s32 seq, const u8 *msg, s32 len, s32 *overflow);
extern void FUN_020d3dd8(Gti2Connection *conn, Gti2IncomingMsg *item, s32 idx);
extern s32 FUN_020d3e34(Gti2Connection *conn);
extern void FUN_020d3e84(Gti2Connection *conn);
extern s32 FUN_020d3fb0(Gti2Connection *conn, const u8 *msg, s32 len);
extern s32 FUN_020d3fe4(Gti2Connection *conn, const u8 *msg, s32 len);
extern s32 FUN_020d4078(Gti2Connection *conn, const u8 *msg, s32 len);
extern s32 FUN_020d4080(Gti2Connection *conn, const u8 *msg, s32 len);
extern s32 FUN_020d40dc(Gti2Connection *conn, s32 pkt_type, const u8 *msg, s32 len);
extern s32 FUN_020d4538(Gti2Connection *conn, u16 seq, s32 len);
extern s32 FUN_020d4790(Gti2Connection *conn, const char *response, const void *msg, s32 len);
extern s32 FUN_020d4ab0(Gti2Connection *conn);
extern s32 FUN_020d4b14(Gti2Connection *conn, Gti2OutgoingMsg *item);
extern s32 FUN_020d4b70(Gti2Connection *conn, const void *msg, s32 len, s32 reliable);
extern Gti2Connection *FUN_020d4bc0(Gti2Socket *sock, u32 ip);
extern void FUN_020d4d60(Gti2Socket *sock);
extern void FUN_020d4ee4(Gti2Connection *conn);
extern const char *FUN_020d514c(u32 ip, u16 port, char *out_buf);
extern s32 FUN_020d51c0(const char *addr_str, u32 *out_ip, u16 *out_port);
extern void FUN_020d52c8(const void **msg_ptr, s32 *len_ptr);

extern s32 FUN_020d5544(s32 sock, NatNegDetectData *nat_data);
extern s32 FUN_020d554c(NatNegDetectData *nat_data);
extern NatNegNegotiator *FUN_020d5774(u32 cookie);
extern NatNegNegotiator *FUN_020d57b4(void);
extern void FUN_020d5808(NatNegNegotiator *neg);
extern s32 FUN_020d5864(const void *data, s32 len, const NatNegSockAddr *from_addr);
extern void FUN_020d5880(s32 sock, u32 ip, u16 port, const void *pkt, s32 len);
extern void FUN_020d59c8(NatNegNegotiator *neg, s32 result, s32 sock, void *addr);
extern void FUN_020d5a28(NatNegNegotiator *neg);
extern void FUN_020d5bcc(NatNegNegotiator *neg);
extern s32 FUN_020d5d84(void);
extern void FUN_020d5e78(u32 cookie);
extern void FUN_020d6094(NatNegNegotiator *neg, const NatNegSockAddr *from_addr);
extern void FUN_020d6124(NatNegNegotiator *neg, const NatNegPacket *pkt, const NatNegSockAddr *from_addr);
extern void FUN_020d6190(NatNegNegotiator *neg, const NatNegPacket *pkt, const NatNegSockAddr *from_addr);
extern void FUN_020d61fc(NatNegNegotiator *neg, NatNegPacket *pkt, const NatNegSockAddr *from_addr);

extern void FUN_020d6750(void *buf, u32 val);
extern void FUN_020d6770(void *buf, const char *str);
extern void FUN_020d77c0(u32 key_id, const char *key_name);
extern void FUN_020d6cb0(Qr2Record *qrec, Qr2Buffer *out_buf, s32 srv_len, const u8 *srv_keys, s32 plr_len, const u8 *plr_keys, s32 team_len, const u8 *team_keys);
extern s32 FUN_020d6ce8(Qr2Record *qrec, Qr2Buffer *out_buf, s32 *split_state);
extern void FUN_020d751c(Qr2Record *qrec);
extern void FUN_020d7568(Qr2Record *qrec, s32 state);

extern void FUN_020d7994(void *crypt_key, void *buf, s32 len);
extern void FUN_020d79b4(void *queue, SbServer *server);
extern void FUN_020d79d4(void *queue, SbServer *server);
extern void FUN_020d7a50(SbQueryEngine *qe, SbServer *server, s32 add_front);
extern void FUN_020d803c(SbServerBrowser *sb, s32 key_id);
extern void FUN_020d8134(SbServer *server, const char *key, s32 val);
extern const char *FUN_020d8158(SbServer *server, const char *key, const char *default_val);
extern s32 FUN_020d81b0(SbServer *server, const char *key, s32 default_val);
extern double FUN_020d8224(SbServer *server, const char *key, double default_val);
extern s32 FUN_020d8a48(s32 sb, const char *ip_str, u16 port, const void *pkt, s32 len);
extern SbServer *FUN_020d8b30(s32 sb, s32 idx);
extern s32 FUN_020d8b3c(s32 sb);
extern void FUN_020d8b48(s32 sb, s32 ascending, const char *key, s32 cmp_mode);
extern void FUN_020d8628(void);
extern void FUN_020d8640(void);
extern void FUN_020d864c(void);
extern SbServer *FUN_020d8668(SbServerList *slist, u32 ip, u16 port);
extern void FUN_020d86cc(SbServer *server, s32 flags);
extern s32 FUN_020d86e4(SbServer *server);
extern s32 FUN_020d8ad0(SbServerBrowser *sb);
extern void FUN_020d8ca4(void);
extern void FUN_020d8cf0(void);
extern void FUN_020d8da4(void);
extern void FUN_020d8dfc(void);
extern void FUN_020d8f18(SbServerList *slist, SbServer *server);
extern s32 FUN_020d8f78(SbServerList *slist, u32 ip, u16 port);
extern SbServer *FUN_020d9030(SbServerList *slist, s32 idx);
extern s32 FUN_020d90c8(SbServerList *slist, const u8 *key_name);
extern s32 FUN_020d915c(const u8 *buf, s32 max_len);
extern void FUN_020d9280(SbServerList *slist);
extern s32 FUN_020d9580(SbServerList *slist, const void *buf, s32 len);
extern s32 FUN_020d95f4(SbServerList *slist, const char *fields, const char *filter, s32 options, s32 max_servers);
extern void FUN_020d9800(SbServerList *slist);
extern void FUN_020d9840(SbServerList *slist);
extern s32 FUN_020d9930(u8 flags);
extern s32 FUN_020d9958(const u8 *buf, s32 len);
extern s32 FUN_020d99a8(SbServerList *slist, const u8 *buf, s32 len);
extern void FUN_020d9a44(SbServerList *slist, const u8 *buf, s32 len, u32 *ip_out, u16 *port_out);
extern s32 FUN_020d9a88(SbServerList *slist, SbServer *server, const u8 *buf, s32 len, s32 parse_full);
extern void FUN_020d9d58(SbServerList *slist, char *errmsg);
extern s32 FUN_020d9d60(SbServerList *slist);
extern s32 FUN_020da3e8(SbServerList *slist);

extern void *FUN_020dac74(s32 mask);
extern void FUN_020dacb8(u32 state);
extern u32 FUN_020dad04(void);
extern void FUN_020dad18(s32 err);
extern u32 FUN_020dada0(u32 ap_type);
extern void FUN_020dadac(void);
extern s32 FUN_020dadd0(void);
extern s32 FUN_020dafe0(const DwcAcBssEntry *bss, s32 count, DwcAcScanTarget *targets);
extern s32 FUN_020db038(const DwcAcBssEntry *bss, DwcAcWork *work);
extern s32 FUN_020db0b8(s32 ap_type, const DwcAcBssEntry *bss, s32 channel, DwcAcWork *work);
extern void FUN_020db154(u8 ap_type, const DwcAcBssEntry *bss, s32 channel, DwcAcWork *work);
extern void FUN_020db19c(s32 slot_idx, const DwcAcBssEntry *bss, s32 channel, DwcAcWork *work);
extern void FUN_020db1f0(s32 idx, DwcAcWork *work);
extern u32 FUN_020db2f8(void);
extern u8 FUN_020db4e0(DwcAcWork *work);
extern s32 FUN_020db634(DwcAcWork *work);
extern s32 FUN_020db650(DwcAcWork *work);
extern s32 FUN_020db66c(DwcAcWork *work, s32 ap_type, u8 *wep_out);
extern u32 FUN_020db7f8(void);
extern s32 FUN_020db958(s32 phase);
extern u8 FUN_020dba0c(DwcAcWork *work);
extern u8 FUN_020dba54(DwcAcWork *work);
extern u8 FUN_020dbaf4(DwcAcWork *work);
extern u8 FUN_020dbba8(DwcAcWork *work);
extern u8 FUN_020dbc1c(DwcAcWork *work);
extern u32 FUN_020dbc54(void);
extern u32 FUN_020dbcf0(void);
extern void FUN_020dbd68(u16 channel);
extern s8 FUN_020dbd90(u8 step);
extern void FUN_020dbddc(s32 scan_phase);
extern s32 FUN_020dbf48(DwcAcWork *work);
extern s32 FUN_020dc148(DwcAcWork *work, s32 phase);
extern s32 FUN_020dc264(DwcAcWork *work);
extern void FUN_020dc2ac(const void *bssid, const void *ssid, s32 channel, s32 scan_mode);
extern u32 FUN_020dc2c8(void);
extern u32 FUN_020dc320(void);
extern s32 FUN_020dc3d4(DwcAcWork *work);
extern s32 FUN_020dc414(DwcAcWork *work);
extern s32 FUN_020dc48c(void);
extern s32 FUN_020dc4ac(DwcAcWork *work);
extern s32 FUN_020dc504(DwcAcWork *work);
extern s32 FUN_020dc518(void);
extern s32 FUN_020dc5c8(const void *ip_bytes);
extern s32 FUN_020dc60c(u8 prefix_bits);
extern void FUN_020dc6d4(const void *ssid, void *wep_out);
extern void FUN_020dc6ec(const void *config, char *tail_out);
extern void FUN_020dc734(const void *ssid, void *wep_out);
extern u32 FUN_020dc8e4(u32 ch);
extern u32 FUN_020dc92c(const u8 *input, u8 *output, u32 length, u32 capacity);
extern void FUN_020dca3c(void);
extern u32 FUN_020dceb0(void);
extern void FUN_020dd0c8(void);
extern u64 FUN_020dd1dc(const void *record);
extern u32 FUN_020dd1f4(const void *record);
extern u64 FUN_020dd1f8(const void *record);
extern s32 FUN_020dd208(const void *record);
extern void FUN_020dd20c(void *login_id, u32 lo, u32 hi);
extern void FUN_020dd224(void *login_id, u32 password);
extern s32 FUN_020dd244(const void *record);
extern s32 FUN_020dd270(const void *friend_data);
extern u32 FUN_020dd2c8(const void *friend_data);
extern void FUN_020dd2e0(void *login_id, s32 flag);
extern void FUN_020dd2fc(void *friend_data);
extern void FUN_020dd334(void *friend_data, u32 status);
extern void FUN_020dd37c(void *friend_data, s32 clear_flag);
extern u32 FUN_020dd4e4(u32 lo, u32 hi, u32 bits, void *out_buf);
extern u32 FUN_020dd83c(void *user_data, const void *friend_data);
extern void FUN_020dd8f0(void *friend_data, u32 profile_id);
extern u32 FUN_020dd910(void *user_data, const void *friend_data, char *out_buf);
extern void FUN_020dda7c(void);
extern void FUN_020ddb54(void);
extern s32 FUN_020ddc48(s32 refresh_device_info);
extern s32 FUN_020de1bc(DwcHttpWork *http, const char *gsbrcd, const char *ingamesn);
extern s32 FUN_020de748(DwcHttpWork *http, const DwcHttpParam *param);
extern s32 FUN_020de820(DwcHttpWork *http);
extern void FUN_020de888(DwcHttpWork *http, s32 prio);
extern void FUN_020decec(DwcHttpWork *http);
extern s32 FUN_020ded6c(DwcHttpWork *http);
extern s32 FUN_020dedf8(DwcHttpWork *http, const char *label, const char *value);
extern s32 FUN_020dee90(DwcHttpWork *http, const char *label, const void *data, s32 data_len);
extern s32 FUN_020defb8(DwcHttpWork *http, void *buf, s32 size);
extern s32 FUN_020df018(DwcHttpWork *http, DwcHttpDynBuf *buf, s32 grow_by);
extern s32 FUN_020df080(DwcHttpWork *http, const char *url);
extern char *FUN_020df414(DwcHttpWork *http, const char *label);
extern s32 FUN_020df450(DwcHttpWork *http, const char *label, char *out_buf, u32 max_len);
extern s32 FUN_020df484(DwcHttpWork *http, const char *label, char *out_buf, u32 max_len);
extern void FUN_020df594(void);
extern void FUN_020df62c(void);
extern void FUN_020df6b4(void);
extern s32 FUN_020e0134(const char *date_str);
extern s32 FUN_020e02a8(const void *src, s32 src_len, char *dst, s32 dst_len);
extern s32 FUN_020e0558(void);
extern void *FUN_020e05ac(s32 alloc_type, u32 size);
extern void FUN_020e05d8(s32 alloc_type, void *ptr, s32 size);
extern void FUN_020e0770(char *ssid, char *wep_key, s32 wep_mode, char *extra, s32 extra_len);
extern s32 FUN_020e088c(void);
extern s32 FUN_020e0abc(const char *key, char *val_out, const char *str, s32 delim);
extern u32 FUN_020e0b68(u32 max_val);
extern u32 FUN_020e0c38(const u16 *wstr);
extern s32 FUN_020e1534(void);
extern void FUN_020e170c(s32 state);
extern u32 FUN_020e1758(const u8 *aid_list, s32 count);
extern void *FUN_020e1ea8(void);
extern void FUN_020e1ebc(s32 err_type, s32 err_code);
extern s32 FUN_020e2a24(s32 idx);
extern void FUN_020e2b28(s32 idx);
extern void FUN_020e2db0(void *list, s32 dup_idx, s32 keep_idx);
extern s32 FUN_020e2e4c(DwcFriendSlot *list, s32 count, u32 target_pid);
extern s32 FUN_020e2f28(s32 profile_id, DwcGpBuddyStatus *status_out);
extern void FUN_020e49c0(void *gp_conn, s32 profile_id, const char *cmd_str);
extern void FUN_020e4a2c(s32 err_type, s32 err_code);
extern void FUN_020e4abc(void);
extern void FUN_020e4f6c(void);
extern s32 FUN_020e5cc8(u8 cmd, s32 profile_id, u32 ip, u16 port, const void *data, s32 word_len);
extern void FUN_020e7a8c(s32 cancel);
extern void FUN_020e7b60(void);
extern u32 FUN_020e8348(void);
extern DwcMatchControl *FUN_020e961c(void);
extern void FUN_020e9628(s32 state);
extern s32 FUN_020e97bc(void *aid_conn, s32 msg_type);
extern void FUN_020e9984(void *hdr_out, s32 msg_type, s32 size);
extern DwcTransportSlot *FUN_020e9bd4(void *aid_conn);
extern void FUN_020e9c0c(void *aid_conn, const void *data, s32 len, s32 reliable);
extern s32 FUN_020e9e80(void *aid_conn);
extern void FUN_020e9ebc(s32 *device_info);
extern s32 FUN_020ea6cc(void *work);
extern void FUN_020eacb4(void *work);
extern void FUN_020eae44(u32 *out_id);
extern s32 FUN_020eae84(void);

#ifdef __cplusplus
}
#endif

#endif /* PSZ_UPPER_V9_H */
