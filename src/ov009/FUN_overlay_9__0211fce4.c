// FUN_overlay_9__0211fce4 @ 0x0211fce4 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch10.json; original draft retained for referenced provenance.
// FUN_overlay_9__0211fce4 @ 0x0211fce4 (code 0x16, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 9 reconstruction from extracted module bytes, 2026-11-04.
 * Restore receiver table and conditionally release input-free resident singleton.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_9__02121048[];
extern void FUN_020907f8(void);
void *FUN_overlay_9__0211fce4(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_9__02121048);if(p[4])FUN_020907f8();return p;}
