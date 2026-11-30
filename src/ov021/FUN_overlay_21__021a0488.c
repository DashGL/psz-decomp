// FUN_overlay_21__021a0488 - full bytes and relocation targets verified by tools/match.py (2.0/sp2p3).
// FUN_overlay_21__021a0488 @ 0x021a0488 (code 0x54, pool extent 0x74, thumb)
// check: 2.0/sp2p3 target=0x74 candidate=0x74 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 21 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize shared fixed-point tuning constants and squared thresholds.
 * Field identities remain provisional.
 */
extern char DAT_overlay_21__021a13e0[]; extern char DAT_overlay_21__021a13e4[]; extern char DAT_overlay_21__021a13e8[]; extern char DAT_overlay_21__021a13ec[]; extern char DAT_overlay_21__021a13f0[]; extern char DAT_overlay_21__021a13f4[]; extern char DAT_overlay_21__021a13f8[]; extern char DAT_overlay_21__021a13fc[];
extern void FUN_02042960(void *,int);
extern void FUN_020bc5cc(void *,const void *,const void *);
void FUN_overlay_21__021a0488(void) {FUN_02042960((void *)DAT_overlay_21__021a13fc,28672);FUN_02042960((void *)DAT_overlay_21__021a13f8,122880);FUN_02042960((void *)DAT_overlay_21__021a13f4,28672);FUN_02042960((void *)DAT_overlay_21__021a13f0,69632);FUN_02042960((void *)DAT_overlay_21__021a13ec,2048);FUN_02042960((void *)DAT_overlay_21__021a13e8,102400);FUN_02042960((void *)DAT_overlay_21__021a13e4,73728);FUN_020bc5cc((void *)DAT_overlay_21__021a13e0,(void *)DAT_overlay_21__021a13e4,(void *)DAT_overlay_21__021a13e4);}
