// FUN_overlay_23__021980ac @ 0x021980ac (0x34, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch9.json; original draft retained for referenced provenance.
// FUN_overlay_23__021980ac @ 0x021980ac (code 0x30, pool extent 0x34, thumb)
// check: vers=2.0/sp2p3 target=0x34 candidate=0x34 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 23 reconstruction from extracted module bytes, 2026-11-04.
 * Optionally request resource then configure receiver identifier.
 * Field identities remain provisional.
 */
extern char * DAT_0210e24c;
extern void FUN_020729a4(void *,int,int,const void *,int,int);
extern void FUN_overlay_23__02198444(void *,int);
void FUN_overlay_23__021980ac(unsigned int *p,int *d) {void *child=(void *)p[4];if(d[1])FUN_020729a4(DAT_0210e24c+116,p[3],3,0,0,0);FUN_overlay_23__02198444(child,d[0]);}
