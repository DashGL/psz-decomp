// FUN_overlay_15__0212cb88 @ 0x0212cb88 (0x1c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch17.json; original draft retained for referenced provenance.
// FUN_overlay_15__0212cb88 @ 0x0212cb88 (code 0x18, pool extent 0x1c, thumb)
// check: vers=2.0/sp2p3 target=0x1c candidate=0x1c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * When pending selector is zero, set mode six and register next callback address.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_15__0212cba5[];
extern int FUN_overlay_15__02124eb4(void);
extern void FUN_overlay_15__02132190(unsigned int);
extern void FUN_overlay_15__02127de4(void *);
void FUN_overlay_15__0212cb88(void) {if(!FUN_overlay_15__02124eb4()){FUN_overlay_15__02132190(6);FUN_overlay_15__02127de4((void *)((unsigned int)DAT_overlay_15__0212cba5));}}
