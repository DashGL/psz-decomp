#ifndef PSZ_NET_WS_H
#define PSZ_NET_WS_H

#include <stdint.h>

/* Event codes shared with port/shim/port_host_api.h */
#define PSZ_WS_EV_NONE         0
#define PSZ_WS_EV_ROOMS        1
#define PSZ_WS_EV_HOSTED       2
#define PSZ_WS_EV_JOINED       3
#define PSZ_WS_EV_PEER_JOIN    4
#define PSZ_WS_EV_PEER_LEAVE   5
#define PSZ_WS_EV_DATA         6
#define PSZ_WS_EV_DISCONNECTED 7

#define PSZ_DEFAULT_NET_SERVER "wss://psz-relay.kion-dgl.workers.dev"

void        psz_ws_set_server(const char *base_url);
const char *psz_ws_get_server(void);
int         psz_ws_host(const uint8_t *beacon, uint32_t beacon_len);
int         psz_ws_scan(void);
int         psz_ws_join(uint32_t room_idx);
void        psz_ws_disconnect(void);
void        psz_ws_set_entry(int allow);
int         psz_ws_send_binary(const uint8_t *data, uint32_t len);
int         psz_ws_poll_event(uint8_t *out, uint32_t max_len);

#endif
