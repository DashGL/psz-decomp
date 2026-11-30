// FUN_overlay_19__02198c5c @ 0x02198c5c (0x38, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch25.json; original draft retained for referenced provenance.
// FUN_overlay_19__02198c5c @ 0x02198c5c (code 0x32, pool extent 0x38, thumb)
// check: vers=2.0/sp2p3 target=0x38 candidate=0x38 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 19 reconstruction from extracted module bytes, 2026-11-04.
 * Initialize receiver table, vector, counters and sentinel handles.
 * Field identities remain provisional.
 */
extern unsigned char DAT_overlay_19__0219d2ac[];
extern void FUN_02035408(void *,int,int,int);
int *FUN_overlay_19__02198c5c(int *p) {p[0]=((unsigned int)DAT_overlay_19__0219d2ac);p[1]=-1;p[2]=0;FUN_02035408(p+3,0,0,0);*(short *)(p+6)=0;p[7]=0;p[8]=0;p[9]=0;p[10]=-1;p[11]=-1;return p;}
