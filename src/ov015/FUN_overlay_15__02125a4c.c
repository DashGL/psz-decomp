// FUN_overlay_15__02125a4c @ 0x02125a4c (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch17.json; original draft retained for referenced provenance.
// FUN_overlay_15__02125a4c @ 0x02125a4c (code 0xa, pool extent 0x14, thumb)
// check: vers=2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Store incoming value in module object field; preserve incoming r0 return.
 * Field identities and high-level API contracts remain provisional.
 */
extern char * DAT_overlay_15__0213e7dc;
unsigned int FUN_overlay_15__02125a4c(unsigned int value) { char *object=DAT_overlay_15__0213e7dc; *(unsigned char *)(object+0x123)=value; return value; }
