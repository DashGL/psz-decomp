// FUN_overlay_25__02199ca4 @ 0x02199ca4 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch17.json; original draft retained for referenced provenance.
// FUN_overlay_25__02199ca4 @ 0x02199ca4 (code 0x10, pool extent 0x14, thumb)
// check: vers=2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 25 reconstruction from extracted module bytes, 2026-11-04.
 * Copy resident three-word template into owner +d4.
 * Field identities and high-level API contracts remain provisional.
 */
extern unsigned char DAT_020fc958[];
typedef struct Triple { unsigned int x,y,z; } Triple;
void FUN_overlay_25__02199ca4(char *self) { *(Triple *)(self+0xd4)=*(const Triple *)((unsigned int)DAT_020fc958); }
