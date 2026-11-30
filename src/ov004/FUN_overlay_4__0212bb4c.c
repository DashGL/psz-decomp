// FUN_overlay_4__0212bb4c @ 0x0212bb4c (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch09.json; original draft retained for referenced provenance.
// FUN_overlay_4__0212bb4c @ 0x0212bb4c (code 0x20, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 4 reconstruction from extracted module bytes, 2026-11-04.
 * Choose menu state from record category and positive active-entry count.
 * Field identities remain provisional.
 */
extern unsigned char DAT_0211a51c[];
extern int FUN_02084be8(void *);
extern void *FUN_02096488(void);
extern int FUN_020967a4(void *);
int FUN_overlay_4__0212bb4c(void) {if(FUN_02084be8((void *)((unsigned int)DAT_0211a51c))&&FUN_020967a4(FUN_02096488())>0)return 30;return 29;}
