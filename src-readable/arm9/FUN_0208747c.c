// FUN_0208747c - readable. matched: src/arm9/FUN_0208747c.c
/* Destruct a SaveMgr by freeing its I/O buffer and tearing down its three sub-nodes and base. */
#include <psz_gameplay_v4.h>

SaveMgr *SaveMgr_Dtor(SaveMgr *mgr)
{
    void *buf = mgr->io_buf;

    if (buf) {
        psz_delete_array(buf);
        mgr->io_buf = 0;
    }
    Gp4_SaveSubNodeDtor(mgr->sub_c);
    Gp4_SaveSubNodeDtor(mgr->sub_b);
    Gp4_SaveSubNodeDtor(mgr->sub_a);
    Gp4_SaveMgrBaseDtor(mgr);
    return mgr;
}
