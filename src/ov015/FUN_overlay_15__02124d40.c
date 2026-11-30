// flags: -O4,p
extern void FUN_overlay_15__02137458(unsigned int, void *);
extern void FUN_overlay_15__02136e60(void *);
extern void FUN_overlay_15__021366dc(void **);
extern void **DAT_overlay_15__0213e784;
extern void *DAT_a_0213e784;
void FUN_overlay_15__02124d40(void) {
    FUN_overlay_15__02137458(1, DAT_overlay_15__0213e784[0]);
    FUN_overlay_15__02136e60(DAT_overlay_15__0213e784[1]);
    FUN_overlay_15__021366dc(&DAT_a_0213e784);
}
