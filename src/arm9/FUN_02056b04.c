// flags: -O4,s -noThumb
extern unsigned char DAT_021116a0[];
extern void FUN_02066a94(void *);
void FUN_02056b04(int event,unsigned int unused,int enabled){
    if(event!=11||!enabled)return;
    {
        char *s=(char *)&DAT_021116a0[0];
        void *p=*(void **)(s+260);
        *(unsigned int *)(s+276)&=~32u;
        FUN_02066a94(p);
    }
}
