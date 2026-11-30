// FUN_overlay_23__021982c4 @ 0x021982c4 (0x64, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch7.json; original draft retained for referenced provenance.
// FUN_overlay_23__021982c4 @ 0x021982c4 (code 0x60, full extent 0x64, thumb)
// check: vers=2.0/sp2p3 target=0x64 candidate=0x64 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete ordered child release destructor.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch559.md.
 */
extern unsigned char DAT_overlay_23__0219d5f0[];
typedef void (*Release)(void *);extern void *FUN_02037848(void *);extern void FUN_020ba8ac(void *);
void * FUN_overlay_23__021982c4(void **self) { void *child;self[0]=(void *)((unsigned int)DAT_overlay_23__0219d5f0);child=self[19];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[19]=0;}child=self[18];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[18]=0;}child=self[17];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[17]=0;}child=self[20];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[20]=0;}FUN_02037848(self);FUN_020ba8ac(self);return self; }
