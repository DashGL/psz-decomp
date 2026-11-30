// flags: -O4,s
extern unsigned DAT_overlay_22__021a1740[];
extern int DAT_overlay_22__021a1040[];
extern char DAT_overlay_22__021a0a64[];
extern char DAT_overlay_22__021a104c[];
extern void *FUN_020ba894(unsigned);
extern void *FUN_overlay_22__02198000(void *, void *, void *, void *);
void *FUN_overlay_22__02197f80(void *owner, void *data) {
    unsigned f = DAT_overlay_22__021a1740[1];
    void *p;
    if (!(f & 1)) {
        DAT_overlay_22__021a1040[3] = 2;
        DAT_overlay_22__021a1040[4] = 5;
        DAT_overlay_22__021a1040[5] = (int)DAT_overlay_22__021a0a64;
        DAT_overlay_22__021a1040[6] = 4;
        DAT_overlay_22__021a1740[1] = f | 1;
    }
    p = FUN_020ba894(340);
    if (p) p = FUN_overlay_22__02198000(p, owner, data, DAT_overlay_22__021a104c);
    return p;
}
