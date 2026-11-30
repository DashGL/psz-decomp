// FUN_0207a69c @ 0x0207a69c (0x20, thumb) - full bytes and relocation targets verified.
// Promotion evidence: notes/sessions/matching-arm9-2026-11-07-batch02-manifest.json; original draft retained for referenced provenance.
// FUN_0207a69c @ 0x0207a69c (inventory code 0x1c, thumb)
// check: 2.0/sp2p3 target=0x20 candidate=0x20 words=0 exact_bytes=0 bad_relocs=0
// flags: -O4,s
/* USA ROM disassembly reconstruction, 2026-11-04.
 * Base initializer followed by dispatch-table install and derived-field initialization; returns self.
 * Object/field identities remain provisional.
 * Evidence: extracted/arm9/arm9.bin at the named address; PC-relative
 * literal values read directly from that image.
 */
extern unsigned char DAT_020fa400[];
extern void FUN_0207a44c(void *);
void *FUN_0207a69c(unsigned int *self) {
    FUN_0207a44c(self);
    self[0]=((unsigned int)DAT_020fa400);
    self[95]=0;
    self[96]=0;
    return self;
}
