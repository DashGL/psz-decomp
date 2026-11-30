// flags: -O4,s
extern unsigned char DAT_0211a51c[];
enum { E0 = 0, E1 = 1 };
extern int FUN_02084bf8(void *);
void *FUN_02031c98(char *self) { int index=FUN_02084bf8((void *)((unsigned int)DAT_0211a51c))?E0:E1; return ((void **)(self+0xc))[index]; }
