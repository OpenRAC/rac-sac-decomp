/* sceGsSetDefLoadImage -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the packet that sends an image of the given size to a place in the
 * memory of the graphics synthesizer. Returns 6, the size of the packet, or 0
 * with a message when the image is too big for one transfer.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00138E08.c (GPL-3.0).
 */

typedef int Quad __attribute__((mode(TI)));

typedef struct {
    unsigned long nloop : 15;
    unsigned long eop : 1;
    unsigned long f16 : 16;
    unsigned long id : 14;
    unsigned long pre : 1;
    unsigned long prim : 11;
    unsigned long flg : 2;
    unsigned long nreg : 4;
    unsigned long regs0 : 4;
    unsigned long regs1 : 60;
} GifTag;

typedef struct {
    GifTag f0;
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    long f40;
    long f48;
    GifTag f50;
} LoadImage;

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

extern char D_FE_0013DE40[];

int sceGsSetDefLoadImage(LoadImage *load, short dbp, short dbw, short dpsm, short x, short y, short w, short h) {
    extern int scePrintf();
    int qwc;
    qwc = 0;
    switch (dpsm) {
    case 0:
    case 0x30:
        qwc = (w * h) >> 2;
        break;
    case 1:
    case 0x31:
        qwc = (w * h * 3) >> 4;
        break;
    case 2:
    case 10:
    case 0x32:
    case 0x3A:
        qwc = (w * h) >> 3;
        break;
    case 0x13:
    case 0x1B:
        qwc = (w * h) >> 4;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 5;
        break;
    }
    if (qwc > 0x7FFF) {
        scePrintf(D_FE_0013DE40);
        return 0;
    }
    *(Quad *)&load->f50 = 0;
    *(Quad *)&load->f0 = 0;
    load->f50.nloop = qwc;
    load->f0.nloop = 4;
    load->f0.nreg = 1;
    load->f0.regs0 = 0xE;
    load->f10 = ((long)dbp << 32) | ((long)dbw << 48) | ((long)dpsm << 56);
    load->f18 = 0x50;
    load->f20 = ((long)x << 32) | ((long)y << 48);
    load->f28 = 0x51;
    load->f30 = (long)w | ((long)h << 32);
    load->f38 = 0x52;
    load->f40 = 0;
    load->f48 = 0x53;
    load->f50.eop = 1;
    load->f50.flg = 2;
    EeSync();
    return 6;
}
