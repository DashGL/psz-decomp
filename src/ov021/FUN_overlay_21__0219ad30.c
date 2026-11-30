// FUN_overlay_21__0219ad30 @ 0x0219ad30 (0x158, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-high-overlays-2026-11-07-batch1.json; original draft retained for referenced provenance.
// FUN_overlay_21__0219ad30 @ 0x0219ad30 (full extent 0x158, thumb)
// check: vers=2.0/sp2p3 target=0x158 candidate=0x158 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* Complete receiver-only lifecycle. Concrete child and singleton ABI evidence:
 * notes/sessions/coverage-overlays-2026-11-05-batch666.md. */
extern unsigned char DAT_overlay_21__021a133c[];
typedef void *(*Destroy)(void *);extern void FUN_020ba8ac(void *);
void *FUN_overlay_21__0219ad30(unsigned *self){void *child;self[0]=((unsigned int)DAT_overlay_21__021a133c);self[34]=0;child=(void *)self[35];if(child){if(child)((*(Destroy **)child)[1])(child);self[35]=0;}child=(void *)self[36];if(child){if(child)((*(Destroy **)child)[1])(child);self[36]=0;}child=(void *)self[37];if(child){if(child)((*(Destroy **)child)[1])(child);self[37]=0;}child=(void *)self[38];if(child){if(child)((*(Destroy **)child)[1])(child);self[38]=0;}child=(void *)self[39];if(child){if(child)((*(Destroy **)child)[1])(child);self[39]=0;}child=(void *)self[40];if(child){if(child)((*(Destroy **)child)[1])(child);self[40]=0;}child=(void *)self[41];if(child){if(child)((*(Destroy **)child)[1])(child);self[41]=0;}child=(void *)self[42];if(child){if(child)((*(Destroy **)child)[1])(child);self[42]=0;}child=(void *)self[43];if(child){if(child)((*(Destroy **)child)[1])(child);self[43]=0;}child=(void *)self[44];if(child){if(child)((*(Destroy **)child)[1])(child);self[44]=0;}child=(void *)self[45];if(child){if(child)((*(Destroy **)child)[1])(child);self[45]=0;}child=(void *)self[46];if(child){if(child)((*(Destroy **)child)[1])(child);self[46]=0;}FUN_020ba8ac(self);return self;}
