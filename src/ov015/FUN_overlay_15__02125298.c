// FUN_overlay_15__02125298 @ 0x02125298 (0x24, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch04.json; original draft retained for referenced provenance.
// FUN_overlay_15__02125298 @ 0x02125298 (code 0x1e, pool extent 0x24, thumb)
// check: vers=2.0/sp2p3 target=0x24 candidate=0x24 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Consume global activation flag after cleaning display record one.
 * Field identities remain provisional.
 */
extern struct { unsigned char f[256]; } DAT_overlay_15__0213e78c;
extern void FUN_overlay_15__0213614c(unsigned int);
int FUN_overlay_15__02125298(void) {if(!*DAT_overlay_15__0213e78c.f)return 0;FUN_overlay_15__0213614c(1);*DAT_overlay_15__0213e78c.f=0;return 1;}
