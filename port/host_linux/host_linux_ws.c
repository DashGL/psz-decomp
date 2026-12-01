/* Native Linux POSIX + OpenSSL RFC 6455 WebSocket client for Phantasy Star Zero.
 * Supports both ws:// and wss:// (TLS via OpenSSL libssl/libcrypto, standard on Linux).
 */
#include <arpa/inet.h>
#include <errno.h>
#include <netdb.h>
#include <openssl/rand.h>
#include <openssl/ssl.h>
#include <openssl/err.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>

#include "psz_net_ws.h"

#define WS_Q_CAP   64
#define WS_EV_MAX  2048

typedef struct {
    uint32_t len;
    uint8_t  data[WS_EV_MAX];
} WsEvent;

static pthread_mutex_t g_mu = PTHREAD_MUTEX_INITIALIZER;
static WsEvent   g_q[WS_Q_CAP];
static int       g_q_head = 0, g_q_tail = 0, g_q_cnt = 0;
static char      g_server_url[512] = PSZ_NET_DEFAULT_SERVER;
static int       g_fd = -1;
static SSL_CTX  *g_ssl_ctx = NULL;
static SSL      *g_ssl = NULL;
static pthread_t g_thr;
static int       g_thr_running = 0;
static volatile int g_stop = 0;
static uint8_t   g_pending_send[WS_EV_MAX];
static uint32_t  g_pending_len = 0;

static void q_push(const uint8_t *buf, uint32_t len) {
    if (len == 0 || len > WS_EV_MAX) return;
    pthread_mutex_lock(&g_mu);
    if (g_q_cnt < WS_Q_CAP) {
        g_q[g_q_tail].len = len;
        memcpy(g_q[g_q_tail].data, buf, len);
        g_q_tail = (g_q_tail + 1) % WS_Q_CAP;
        g_q_cnt++;
    }
    pthread_mutex_unlock(&g_mu);
}

static void q_clear(void) {
    pthread_mutex_lock(&g_mu);
    g_q_head = g_q_tail = g_q_cnt = 0;
    pthread_mutex_unlock(&g_mu);
}

static int io_read_exact(uint8_t *buf, size_t n) {
    size_t got = 0;
    while (got < n && !g_stop) {
        ssize_t r;
        if (g_ssl) r = SSL_read(g_ssl, buf + got, (int)(n - got));
        else       r = recv(g_fd, buf + got, n - got, 0);
        if (r > 0) {
            got += (size_t)r;
        } else {
            if (!g_ssl && r < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) continue;
            if (g_ssl) {
                int err = SSL_get_error(g_ssl, (int)r);
                if (err == SSL_ERROR_WANT_READ || err == SSL_ERROR_WANT_WRITE) continue;
            }
            return -1;
        }
    }
    return (got == n) ? 0 : -1;
}

static int io_write_all(const uint8_t *buf, size_t n) {
    size_t sent = 0;
    while (sent < n) {
        ssize_t r;
        if (g_ssl) r = SSL_write(g_ssl, buf + sent, (int)(n - sent));
        else       r = send(g_fd, buf + sent, n - sent, MSG_NOSIGNAL);
        if (r > 0) sent += (size_t)r;
        else return -1;
    }
    return 0;
}

static int ws_send_frame(uint8_t opcode, const uint8_t *payload, size_t len) {
    uint8_t hdr[14];
    size_t hlen = 0;
    hdr[hlen++] = (uint8_t)(0x80u | (opcode & 0x0fu));
    if (len < 126) {
        hdr[hlen++] = (uint8_t)(0x80u | len);
    } else if (len < 65536) {
        hdr[hlen++] = (uint8_t)(0x80u | 126u);
        hdr[hlen++] = (uint8_t)(len >> 8);
        hdr[hlen++] = (uint8_t)(len & 0xffu);
    } else {
        return -1;
    }
    uint8_t mask[4];
    RAND_bytes(mask, 4);
    memcpy(hdr + hlen, mask, 4);
    hlen += 4;

    uint8_t *frame = (uint8_t *)malloc(hlen + len);
    if (!frame) return -1;
    memcpy(frame, hdr, hlen);
    for (size_t i = 0; i < len; i++) frame[hlen + i] = payload[i] ^ mask[i & 3u];
    int rc = io_write_all(frame, hlen + len);
    free(frame);
    return rc;
}

static void b64_encode16(const uint8_t in[16], char out[25]) {
    static const char T[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int o = 0;
    for (int i = 0; i < 15; i += 3) {
        uint32_t v = ((uint32_t)in[i] << 16) | ((uint32_t)in[i + 1] << 8) | in[i + 2];
        out[o++] = T[(v >> 18) & 63];
        out[o++] = T[(v >> 12) & 63];
        out[o++] = T[(v >> 6) & 63];
        out[o++] = T[v & 63];
    }
    uint32_t v = (uint32_t)in[15] << 16;
    out[o++] = T[(v >> 18) & 63];
    out[o++] = T[(v >> 12) & 63];
    out[o++] = '=';
    out[o++] = '=';
    out[o] = '\0';
}

static void close_conn_locked(void) {
    if (g_ssl) { SSL_shutdown(g_ssl); SSL_free(g_ssl); g_ssl = NULL; }
    if (g_ssl_ctx) { SSL_CTX_free(g_ssl_ctx); g_ssl_ctx = NULL; }
    if (g_fd >= 0) { close(g_fd); g_fd = -1; }
}

static void *ws_thread_fn(void *arg) {
    (void)arg;
    char url[512];
    pthread_mutex_lock(&g_mu);
    snprintf(url, sizeof(url), "%s", g_server_url);
    pthread_mutex_unlock(&g_mu);

    int use_tls = 0;
    const char *p = url;
    if (strncmp(p, "wss://", 6) == 0) { use_tls = 1; p += 6; }
    else if (strncmp(p, "ws://", 5) == 0) { use_tls = 0; p += 5; }

    char host[256], path[256];
    int port = use_tls ? 443 : 80;
    const char *slash = strchr(p, '/');
    size_t hlen = slash ? (size_t)(slash - p) : strlen(p);
    if (hlen >= sizeof(host)) hlen = sizeof(host) - 1;
    memcpy(host, p, hlen);
    host[hlen] = '\0';
    snprintf(path, sizeof(path), "%s", slash ? slash : "/");
    char *colon = strchr(host, ':');
    if (colon) { *colon = '\0'; port = atoi(colon + 1); }

    char port_str[16];
    snprintf(port_str, sizeof(port_str), "%d", port);
    struct addrinfo hints, *res = NULL;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(host, port_str, &hints, &res) != 0 || !res) goto fail;

    int fd = -1;
    for (struct addrinfo *ai = res; ai; ai = ai->ai_next) {
        fd = socket(ai->ai_family, ai->ai_socktype, ai->ai_protocol);
        if (fd < 0) continue;
        struct timeval tv; tv.tv_sec = 5; tv.tv_usec = 0;
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));
        if (connect(fd, ai->ai_addr, ai->ai_addrlen) == 0) break;
        close(fd);
        fd = -1;
    }
    freeaddrinfo(res);
    if (fd < 0) goto fail;

    pthread_mutex_lock(&g_mu);
    g_fd = fd;
    if (use_tls) {
        g_ssl_ctx = SSL_CTX_new(TLS_client_method());
        if (!g_ssl_ctx) { close_conn_locked(); pthread_mutex_unlock(&g_mu); goto fail; }
        SSL_CTX_set_default_verify_paths(g_ssl_ctx);
        g_ssl = SSL_new(g_ssl_ctx);
        SSL_set_tlsext_host_name(g_ssl, host);
        SSL_set_fd(g_ssl, fd);
        if (SSL_connect(g_ssl) != 1) { close_conn_locked(); pthread_mutex_unlock(&g_mu); goto fail; }
    }
    pthread_mutex_unlock(&g_mu);

    uint8_t key_raw[16];
    char key_b64[25];
    RAND_bytes(key_raw, 16);
    b64_encode16(key_raw, key_b64);

    char req[1024];
    int rlen = snprintf(req, sizeof(req),
        "GET %s HTTP/1.1\r\n"
        "Host: %s\r\n"
        "Upgrade: websocket\r\n"
        "Connection: Upgrade\r\n"
        "Sec-WebSocket-Key: %s\r\n"
        "Sec-WebSocket-Version: 13\r\n\r\n",
        path, host, key_b64);
    if (io_write_all((const uint8_t *)req, (size_t)rlen) != 0) goto fail;

    /* Read HTTP 101 response headers until \r\n\r\n */
    char resp[2048];
    size_t rpos = 0;
    while (rpos + 1 < sizeof(resp)) {
        uint8_t ch = 0;
        if (io_read_exact(&ch, 1) != 0) goto fail;
        resp[rpos++] = (char)ch;
        resp[rpos] = '\0';
        if (rpos >= 4 && memcmp(resp + rpos - 4, "\r\n\r\n", 4) == 0) break;
    }
    if (!strstr(resp, " 101 ")) goto fail;

    /* Flush any initial pending frame queued right after connect */
    pthread_mutex_lock(&g_mu);
    if (g_pending_len > 0) {
        ws_send_frame(0x2, g_pending_send, g_pending_len);
        g_pending_len = 0;
    }
    pthread_mutex_unlock(&g_mu);

    uint8_t msg[WS_EV_MAX];
    while (!g_stop) {
        uint8_t h2[2];
        if (io_read_exact(h2, 2) != 0) break;
        uint8_t opcode = h2[0] & 0x0fu;
        int masked = (h2[1] & 0x80u) != 0;
        uint64_t plen = h2[1] & 0x7fu;
        if (plen == 126) {
            uint8_t e[2];
            if (io_read_exact(e, 2) != 0) break;
            plen = ((uint64_t)e[0] << 8) | e[1];
        } else if (plen == 127) {
            uint8_t e[8];
            if (io_read_exact(e, 8) != 0) break;
            plen = 0;
            for (int i = 0; i < 8; i++) plen = (plen << 8) | e[i];
        }
        uint8_t mkey[4] = {0, 0, 0, 0};
        if (masked && io_read_exact(mkey, 4) != 0) break;

        if (plen <= WS_EV_MAX) {
            if (plen > 0 && io_read_exact(msg, (size_t)plen) != 0) break;
            if (masked) {
                for (size_t i = 0; i < (size_t)plen; i++) msg[i] ^= mkey[i & 3u];
            }
            if (opcode == 0x2) {
                q_push(msg, (uint32_t)plen);
            } else if (opcode == 0x8) {
                break;
            } else if (opcode == 0x9) {
                pthread_mutex_lock(&g_mu);
                ws_send_frame(0xA, msg, (size_t)plen);
                pthread_mutex_unlock(&g_mu);
            }
        } else {
            uint8_t drain[256];
            uint64_t rem = plen;
            while (rem > 0) {
                size_t chunk = rem > sizeof(drain) ? sizeof(drain) : (size_t)rem;
                if (io_read_exact(drain, chunk) != 0) break;
                rem -= chunk;
            }
            if (rem > 0) break;
        }
    }

fail:
    pthread_mutex_lock(&g_mu);
    close_conn_locked();
    pthread_mutex_unlock(&g_mu);
    uint8_t disc[1] = { 7 }; /* PSZ_NET_EV_DISCONNECTED */
    q_push(disc, 1);
    return NULL;
}

void psz_ws_set_server(const char *url) {
    if (!url || !url[0]) return;
    pthread_mutex_lock(&g_mu);
    snprintf(g_server_url, sizeof(g_server_url), "%s", url);
    pthread_mutex_unlock(&g_mu);
}

const char *psz_ws_get_server(void) {
    return g_server_url;
}

int psz_ws_connect(const char *path_suffix) {
    psz_ws_disconnect();
    q_clear();
    pthread_mutex_lock(&g_mu);
    if (path_suffix && path_suffix[0]) {
        /* Keep base url intact; path_suffix unused in protocol v1 */
    }
    g_stop = 0;
    g_pending_len = 0;
    g_thr_running = (pthread_create(&g_thr, NULL, ws_thread_fn, NULL) == 0);
    pthread_mutex_unlock(&g_mu);
    return g_thr_running ? 0 : -1;
}

void psz_ws_disconnect(void) {
    g_stop = 1;
    pthread_mutex_lock(&g_mu);
    if (g_fd >= 0) shutdown(g_fd, SHUT_RDWR);
    int running = g_thr_running;
    g_thr_running = 0;
    pthread_mutex_unlock(&g_mu);
    if (running) pthread_join(g_thr, NULL);
}

int psz_ws_send_binary(const uint8_t *data, uint32_t len) {
    if (!data || len == 0 || len > WS_EV_MAX) return -1;
    pthread_mutex_lock(&g_mu);
    int rc = 0;
    if (g_fd >= 0) {
        rc = ws_send_frame(0x2, data, len);
    } else if (g_thr_running) {
        memcpy(g_pending_send, data, len);
        g_pending_len = len;
    } else {
        rc = -1;
    }
    pthread_mutex_unlock(&g_mu);
    return rc;
}

int psz_ws_poll_event(uint8_t *out_buf, uint32_t max_len) {
    pthread_mutex_lock(&g_mu);
    if (g_q_cnt == 0) {
        pthread_mutex_unlock(&g_mu);
        return 0;
    }
    uint32_t len = g_q[g_q_head].len;
    if (len > max_len) len = max_len;
    memcpy(out_buf, g_q[g_q_head].data, len);
    g_q_head = (g_q_head + 1) % WS_Q_CAP;
    g_q_cnt--;
    pthread_mutex_unlock(&g_mu);
    return (int)len;
}
