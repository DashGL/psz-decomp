// FUN_overlay_23__0219c058 @ 0x0219c058 (0x2c, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch11.json; original draft retained for referenced provenance.
// FUN_overlay_23__0219c058 @ 0x0219c058 (code 0x26, pool extent 0x2c, thumb)
// check: vers=2.0/sp2p3 target=0x2c candidate=0x2c words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 23 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize sentinel, default vector and cleared trailing state.
 * Field identities remain provisional.
 */
extern unsigned char DAT_020fc958[];
typedef struct {unsigned int x,y,z;} Vec;
void FUN_overlay_23__0219c058(unsigned int *p) {p[0]=~0U;p[1]=0;p[2]=0;*(Vec *)(p+3)=*(const Vec *)((unsigned int)DAT_020fc958);((unsigned short *)p)[12]=0;((unsigned short *)p)[13]=0;p[7]=0;}
