// FUN_overlay_4__0212bb70 @ 0x0212bb70 (0x40, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch14.json; original draft retained for referenced provenance.
// FUN_overlay_4__0212bb70 @ 0x0212bb70 (code 0x3a, pool extent 0x40, thumb)
// check: vers=2.0/sp2p3 target=0x40 candidate=0x40 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 4 reconstruction from extracted module bytes, 2026-11-04.
 * Classify shared item according to category and available entries.
 * Field identities remain provisional.
 */
extern unsigned char DAT_0211a51c[];
extern int FUN_02084be8(void *);
extern void *FUN_02096488(void);
extern int FUN_020967a4(void *);
extern int FUN_02084c1c(void *);
extern int FUN_02084be4(void *);
int FUN_overlay_4__0212bb70(void) {if(FUN_02084be8((void *)DAT_0211a51c)&&FUN_020967a4(FUN_02096488())>0)return 2;if(FUN_02084c1c((void *)DAT_0211a51c)&&FUN_02084be4((void *)DAT_0211a51c)==1)return -1;return 1;}
