// FUN_overlay_14__02120aa0 @ 0x02120aa0 (0x30, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch11.json; original draft retained for referenced provenance.
// FUN_overlay_14__02120aa0 @ 0x02120aa0 (code 0x2c, pool extent 0x30, thumb)
// check: vers=2.0/sp2p3 target=0x30 candidate=0x30 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 14 reconstruction from extracted module bytes, 2026-11-04.
 * Restore table, clear embedded display, destroy it and free receiver.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_14__021220ec[];
extern void FUN_020c38f0(void *,int);
extern void FUN_020c3588(void *);
extern void *FUN_020c3578(void *);
extern void FUN_020ba8ac(void *);
void *FUN_overlay_14__02120aa0(unsigned int *p) {p[0]=((unsigned int)DAT_overlay_14__021220ec);FUN_020c38f0(p+5,0);FUN_020c3588(p+5);FUN_020c3578(p+5);FUN_020ba8ac(p);return p;}
