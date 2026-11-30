// FUN_overlay_12__0211eb70 @ 0x0211eb70 (0x14, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-low-2026-11-07-batch07.json; original draft retained for referenced provenance.
// FUN_overlay_12__0211eb70 @ 0x0211eb70 (code 0x10, pool extent 0x14, thumb)
// check: vers=2.0/sp2p3 target=0x14 candidate=0x14 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA overlay 12 reconstruction from extracted module bytes, 2026-11-04.
 * Install dispatch pointer then initialize self with two forwarded parameters; return self.
 * Field identities and high-level API contracts remain provisional.
 */
extern unsigned char DAT_overlay_12__0213c1c8[];
extern void FUN_overlay_12__0211ea40(void *,unsigned int,unsigned int);
void *FUN_overlay_12__0211eb70(unsigned int *self,unsigned int a,unsigned int b) { self[0]=((unsigned int)DAT_overlay_12__0213c1c8); FUN_overlay_12__0211ea40(self,a,b); return self; }
