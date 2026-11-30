// FUN_overlay_30__0219ab88 - full bytes and relocation targets verified by tools/match.py (2.0/sp2p3).
// FUN_overlay_30__0219ab88 @ 0x0219ab88 (code 0x70, pool extent 0xa0, thumb)
// check: 2.0/sp2p3 target=0xa0 candidate=0xa0 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 30 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize shared fixed-point tuning constants and squared thresholds.
 * Field identities remain provisional.
 */
extern char DAT_overlay_30__0219aff0[]; extern char DAT_overlay_30__0219aff4[]; extern char DAT_overlay_30__0219aff8[]; extern char DAT_overlay_30__0219affc[]; extern char DAT_overlay_30__0219b000[]; extern char DAT_overlay_30__0219b004[]; extern char DAT_overlay_30__0219b008[]; extern char DAT_overlay_30__0219b00c[]; extern char DAT_overlay_30__0219b010[]; extern char DAT_overlay_30__0219b014[]; extern char DAT_overlay_30__0219b018[];
extern void FUN_02042960(void *,int);
extern void FUN_020bc5cc(void *,const void *,const void *);
void FUN_overlay_30__0219ab88(void) {FUN_02042960((void *)DAT_overlay_30__0219aff0,30720);FUN_02042960((void *)DAT_overlay_30__0219b018,614400);FUN_02042960((void *)DAT_overlay_30__0219b014,368640);FUN_02042960((void *)DAT_overlay_30__0219b010,1843200);FUN_02042960((void *)DAT_overlay_30__0219b00c,184320);FUN_02042960((void *)DAT_overlay_30__0219b008,49152);FUN_02042960((void *)DAT_overlay_30__0219b004,18432);FUN_020bc5cc((void *)DAT_overlay_30__0219b000,(void *)DAT_overlay_30__0219b004,(void *)DAT_overlay_30__0219b004);FUN_02042960((void *)DAT_overlay_30__0219affc,30720);FUN_020bc5cc((void *)DAT_overlay_30__0219aff8,(void *)DAT_overlay_30__0219affc,(void *)DAT_overlay_30__0219affc);FUN_02042960((void *)DAT_overlay_30__0219aff4,921600);}
