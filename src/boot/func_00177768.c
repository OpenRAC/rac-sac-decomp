/* func_00177768 -- 472 bytes.
 *
 * A function of the boot executable at 0x00177768; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the settings of the DMA controller from an environment record and
 * keeps a copy of the record. Returns -1 to -4 when one of the first four
 * fields is out of range, and 0 otherwise. All five controller registers are
 * read at the start, but only the value of the first one is used: the retail
 * code performs the other four reads too, and their values are replaced before
 * use.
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

extern unsigned char D_002038A8[];
extern unsigned char D_002038B8[];
extern unsigned char D_002038C8[];
extern sceDmaEnv D_0028AC78;

int func_00177768(sceDmaEnv *env)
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
    ctrl = (ctrl & ~0x30) | (D_002038A8[env->sts] << 4);
    ctrl = (ctrl & ~0xC0) | (D_002038B8[env->std] << 6);
    ctrl = (ctrl & ~0xC) | (D_002038C8[env->mfd] << 2);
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
    D_0028AC78 = *env;
    return 0;
}
