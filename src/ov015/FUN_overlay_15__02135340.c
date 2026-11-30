// FUN_overlay_15__02135340 @ 0x02135340 (0x10, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch50.json; original draft retained for referenced provenance.
// FUN_overlay_15__02135340 @ 0x02135340 (code 0xc, pool extent 0x10, thumb)
// check: vers=2.0/sp2p3 target=0x10 candidate=0x10 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Read global halfword counter.
 * Field identities remain provisional.
 */
extern char * DAT_overlay_15__0213e8e8;
unsigned int FUN_overlay_15__02135340(void) {return *(unsigned short *)(DAT_overlay_15__0213e8e8+0x144);}
