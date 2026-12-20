/* sceDmaReset -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDmaReset.c (commit 3470a58cb).
 */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef void VOID;
#define NULL ((void *)0)
/* EE DMA controller reset: returns the D_CTRL enable bit, clears the six
 * registers of every in-use channel, resets the D_STAT register
 * (keeping its upper mask half), installs a zeroed 20-byte DMA environment through sceDmaPutEnv and,
 * when requested, sets the D_CTRL enable bit again. */

typedef struct DmaChannel {
    s32 chcr;
    u8 pad_04[0xC];
    s32 madr;
    u8 pad_14[0x1C];
    s32 tadr;
    u8 pad_34[0xC];
    s32 asr0;
    u8 pad_44[0xC];
    s32 asr1;
    u8 pad_54[0x2C];
    s32 sadr;
} DmaChannel;

extern DmaChannel *dch[] ;
extern s32 D_FE_0013E200[] ;
extern void func_FE_0C8008(unsigned char *buffer, int count);
extern s32 sceDmaPutEnv();

s32 sceDmaReset(s32 arg0) {
    s32 buf[5];
    s32 status;
    s32 i;
    u32 mask;

    status = *(volatile u32 *)0x1000E000 & 1;
    for (i = 0; i < 10; i++) {
        if (D_FE_0013E200[i] != 0) {
            DmaChannel *p = dch[i];
            p->chcr = 0;
            p->tadr = 0;
            p->madr = 0;
            p->asr1 = 0;
            p->asr0 = 0;
            p->sadr = 0;
        }
    }
    *(volatile u32 *)0x1000E010 = 0xFF1F;
    mask = *(volatile u32 *)0x1000E010 & 0xFF1F0000;
    *(u32 *)0x1000E010 = mask;
    func_FE_0C8008((unsigned char *)buf, 0x14);
    sceDmaPutEnv(buf);
    if (arg0 == 1) {
        *(volatile u32 *)0x1000E000 |= 1;
    }
    return status;
}
