/* sceDmaPutEnv -- 472 bytes. FE.REL 0x0C8148 (31 placements).
 *
 * Not a match under AGENTS.md. Profile sdk991111:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: dead loads (extra memory accesses), measurement comment, private
 * URLs:: pcr/sqwc/rbor/rbsr read from 0x1000E020/30/50/40 and overwritten
 * later; comment about 'dead loads' and external URLs. Without it: first
 * difference at body byte 0x0, 105 word(s) differ; object.text is 424
 * bytes, the body is 472 (reads of the 4 registers removed).
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/sceDmaPutEnv.c (commit
 * 3470a58cb).
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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
