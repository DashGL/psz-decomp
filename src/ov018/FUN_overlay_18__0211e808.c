// FUN_overlay_18__0211e808 @ 0x0211e808 (0x28, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch05.json; original draft retained for referenced provenance.
// FUN_overlay_18__0211e808 @ 0x0211e808 (code 0x24, pool extent 0x28, thumb)
// check: vers=2.0/sp2p3 target=0x28 candidate=0x28 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 18 reconstruction from extracted module bytes, 2026-11-04.
 * Write default packet or consume shared special event.
 * Field identities remain provisional.
 */
extern struct { signed char f[256]; } DAT_0211a208;
int FUN_overlay_18__0211e808(void *p,unsigned short *out) {out[0]=5;out[1]=0;if(DAT_0211a208.f[1]==1){out[0]=12;out[1]=3;DAT_0211a208.f[0]=2;DAT_0211a208.f[1]=0;}return 1;}
