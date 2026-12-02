// FUN_0203e70c - readable. matched: src/arm9/FUN_0203e70c.c
// Destroys the global PlayerManager singleton via vtable deleting-dtor slot 1 and clears it.

#include <psz_player.h>

typedef void (*PlayerManagerDtorFn)(void *);

typedef struct PlayerManagerHandle {
    PlayerManagerDtorFn *vtable;
} PlayerManagerHandle;

extern PlayerManagerHandle *g_PlayerManager;

void PlayerManager_Destroy(void) {
    PlayerManagerHandle *mgr = g_PlayerManager;
    if (mgr) {
        if (mgr) {
            PlayerManagerDtorFn *vtable = mgr->vtable;
            vtable[1](mgr);
        }
        g_PlayerManager = 0;
    }
}
