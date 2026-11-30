// FUN_overlay_24__0219ad0c @ 0x0219ad0c (0x70, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch6.json; original draft retained for referenced provenance.
// FUN_overlay_24__0219ad0c @ 0x0219ad0c (code 0x6c, full extent 0x70, thumb)
// check: vers=2.0/sp2p3 target=0x70 candidate=0x70 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM reconstruction, 2026-11-05. Complete ordered five-child release destructor.
 * ABI evidence: notes/sessions/coverage-overlays-2026-11-05-batch561.md.
 */
extern unsigned char DAT_overlay_24__0219c718[];
typedef void (*Release)(void *);extern void *FUN_02037848(void *);extern void FUN_020ba8ac(void *);
void * FUN_overlay_24__0219ad0c(void **self) { void *child;self[0]=(void *)((unsigned int)DAT_overlay_24__0219c718);child=self[12];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[12]=0;}child=self[13];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[13]=0;}child=self[15];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[15]=0;}child=self[14];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[14]=0;}child=self[16];if(child){if(child)((Release)(*(unsigned **)child)[4])(child);self[16]=0;}FUN_02037848(self);return self; }
