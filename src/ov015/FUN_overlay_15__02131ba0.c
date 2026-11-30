// FUN_overlay_15__02131ba0 @ 0x02131ba0 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch18.json; original draft retained for referenced provenance.
// FUN_overlay_15__02131ba0 @ 0x02131ba0 (code 0xe, pool extent 0x14, thumb)
// check: vers=2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Read unsigned byte at global object +e7+256*index.
 * Field identities and high-level API contracts remain provisional.
 */
extern char * DAT_overlay_15__0213e8c4;
unsigned int FUN_overlay_15__02131ba0(unsigned int index) { char *object=DAT_overlay_15__0213e8c4; return *(unsigned char *)(object+0xe7+256*index); }
