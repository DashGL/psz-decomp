// FUN_overlay_15__02132a28 @ 0x02132a28 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch18.json; original draft retained for referenced provenance.
// FUN_overlay_15__02132a28 @ 0x02132a28 (code 0x1c, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Register callback with global receiver descriptor and test accepted status.
 * Field identities remain provisional.
 */
extern char * DAT_overlay_15__0213e8d4;
extern unsigned char DAT_overlay_15__02132af9[];
extern int FUN_020540c0(void *,void *);
int FUN_overlay_15__02132a28(void) {return FUN_020540c0((void *)((unsigned int)DAT_overlay_15__02132af9),DAT_overlay_15__0213e8d4+4980)==2;}
