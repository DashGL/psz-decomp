// FUN_020dac74 @ 0x020dac74 (0x44, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch36-manifest.json; original draft retained for referenced provenance.
// flags: -O4,s
// check: 2.0/sp2p3 target=0x44 candidate=0x44 words=0 exact_bytes=0 bad_relocs=0
// USA instruction-derived protocol/container leaf.
extern struct { void * f[256]; } DAT_0211dbb4;
void *FUN_020dac74(unsigned int flags){if(flags&1)return DAT_0211dbb4.f[3];if(flags&2)return DAT_0211dbb4.f[0];if(flags&4)return DAT_0211dbb4.f[1];if(flags&8)return DAT_0211dbb4.f[2];if(flags&16)return DAT_0211dbb4.f[4];return 0;}
