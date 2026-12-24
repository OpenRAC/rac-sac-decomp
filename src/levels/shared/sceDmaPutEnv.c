/* sceDmaPutEnv -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks a DMA environment, returning -1 to -4 for the first field out of
 * range, then writes it to the control, priority, skip and ring buffer
 * registers of the DMA controller, keeps a copy and returns 0. The old
 * priority, skip and ring buffer registers are read first and their values are
 * never used; the retail code performs these reads too.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDmaPutEnv.c.
 */

typedef struct {
    unsigned char sts;
    unsigned char std;
    unsigned char mfd;
    unsigned char rcyc;
    unsigned short express;
    unsigned short notify;
    unsigned short sqwc;
    unsigned short tqwc;
    void *rbadr;
    unsigned int rbmsk;
} sceDmaEnv;

extern unsigned char D_FE_0013E228[];
extern unsigned char D_FE_0013E238[];
extern unsigned char D_FE_0013E248[];
extern sceDmaEnv D_FE_00251F78;

int sceDmaPutEnv(sceDmaEnv *env)
{
    unsigned int ctrl;
    unsigned int pcr;
    unsigned int sqwc;
    unsigned int rbor;
    unsigned int rbsr;

    ctrl = *(volatile unsigned int *)0x1000E000;
    pcr = *(volatile unsigned int *)0x1000E020;
    sqwc = *(volatile unsigned int *)0x1000E030;
    rbor = *(volatile unsigned int *)0x1000E050;
    rbsr = *(volatile unsigned int *)0x1000E040;
    if (env->sts >= 10) {
        return -1;
    }
    if (env->std >= 10) {
        return -2;
    }
    if (env->mfd >= 10) {
        return -3;
    }
    if (env->rcyc >= 7) {
        return -4;
    }
    ctrl = (ctrl & ~0x30) | (D_FE_0013E228[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (D_FE_0013E238[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (D_FE_0013E248[env->mfd] << 2);
    if (env->rcyc != 0) {
        ctrl |= 2;
        ctrl = (ctrl & ~0x300) | ((env->rcyc - 1) << 8);
    } else {
        ctrl &= ~2;
    }
    pcr = (env->express << 16) | env->notify;
    sqwc = (env->tqwc << 16) | env->sqwc;
    rbor = (unsigned int)env->rbadr;
    rbsr = env->rbmsk;
    *(volatile unsigned int *)0x1000E000 = ctrl;
    *(volatile unsigned int *)0x1000E020 = pcr;
    *(volatile unsigned int *)0x1000E030 = sqwc;
    *(volatile unsigned int *)0x1000E050 = rbor;
    *(volatile unsigned int *)0x1000E040 = rbsr;
    D_FE_00251F78 = *env;
    return 0;
}
