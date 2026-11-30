// Verified 2026-11-12: pinned 2.0/sp2p3, full extent 0x84, exact bytes and relocation targets.
extern unsigned char DAT_overlay_15__0213e78c;
extern void * DAT_overlay_15__0213e818;
extern unsigned char DAT_overlay_15__0213a9b0[];
extern void FUN_0205ee7c(void);
void FUN_overlay_15__021252f8(void *, void *);
void *FUN_overlay_15__02135f98(int, int);
int FUN_overlay_15__02127f40(void *, int, int, int);
int FUN_overlay_15__02125430(void);
void FUN_overlay_15__0213627c(void *, int, int, int, int, int, int, int);
void FUN_overlay_15__02136368(void *);

int FUN_overlay_15__02125214(int a, int b, int c) {
    void *obj;
    int res;

    if (DAT_overlay_15__0213e78c != 0) {
        return 0;
    }
    FUN_overlay_15__021252f8((void *)((unsigned int)DAT_overlay_15__0213a9b0), (void *)((unsigned int)FUN_0205ee7c));
    *(volatile int *)0x04001010 = 0x01920000;
    obj = FUN_overlay_15__02135f98(1, 0);
    res = FUN_overlay_15__02127f40(DAT_overlay_15__0213e818, a, b, c);
    FUN_overlay_15__0213627c(obj, 0x14, 0, 0xd8, 0x40, 2, FUN_overlay_15__02125430(), res);
    FUN_overlay_15__02136368(obj);
    DAT_overlay_15__0213e78c = 1;
    return 1;
}
