// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x70, exact bytes and relocation targets.
extern unsigned char DAT_overlay_15__0212b9ed[];
extern unsigned char DAT_overlay_15__0212bc55[];
int FUN_overlay_15__02133040(void);
void FUN_overlay_15__02127de4(const void *);
void FUN_overlay_15__02127e24(int *, int *);

typedef void (*CbFn)(void *);

struct CbPair {
    CbFn fn[2];
};

struct Data0213a318 {
    int pad[4];
    struct CbPair cbs;
};

extern struct Data0213a318 DAT_overlay_15__0213a318;
extern char *DAT_overlay_15__0213e860;

void FUN_overlay_15__0212be2c(void) {
    struct CbPair cbs = DAT_overlay_15__0213a318.cbs;
    int idx;

    if (FUN_overlay_15__02133040() == 0) {
        char *p = DAT_overlay_15__0213e860;
        if ((unsigned char)p[0x2a] == 0) {
            **(unsigned int **)(p + 4) &= 0xc1fffcffu;
            FUN_overlay_15__02127de4((const void *)DAT_overlay_15__0212b9ed);
            return;
        }
        FUN_overlay_15__02127e24(&idx, 0);
        cbs.fn[idx](DAT_overlay_15__0213e860 + 8);
        FUN_overlay_15__02127de4((const void *)DAT_overlay_15__0212bc55);
    }
}
