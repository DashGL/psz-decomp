// FUN_overlay_15__02131b70 @ 0x02131b70 (0x30, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch18.json; original draft retained for referenced provenance.
// FUN_overlay_15__02131b70 @ 0x02131b70 (code 0x22, pool extent 0x30, thumb)
// check: vers=2.0/sp2p3 target=0x30 candidate=0x30 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 15 reconstruction from extracted module bytes, 2026-11-04.
 * Format four configuration bytes as adjacent width-three decimal fields.
 * Field identities remain provisional.
 */
extern unsigned char * DAT_overlay_15__0213e8c4;
extern const char DAT_overlay_15__0213b600[];
extern int FUN_02066274(char *,const char *,...);
int FUN_overlay_15__02131b70(char *out) {unsigned char *p=DAT_overlay_15__0213e8c4+1228;return FUN_02066274(out,DAT_overlay_15__0213b600,p[0],p[1],p[2],p[3]);}
