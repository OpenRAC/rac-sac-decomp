/* sceGsExecLoadImage -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the prepared transfer packet and then the image data to the GS over the
 * GIF channel. Returns -1 when the channel does not come to rest.
 */

typedef struct {
    unsigned long long tags[10];        /* 0x00 */
    unsigned long long nloop : 15;      /* 0x50 */
    unsigned long long eop : 1;
    unsigned long long pad16 : 48;
    unsigned long long regs;
} sceGsLoadImage;

#define D2_CHCR     ((volatile unsigned int *)0x1000A000)
#define D2_MADR     ((volatile unsigned int *)0x1000A010)
#define D2_QWC      ((volatile unsigned int *)0x1000A020)

#define TIMEOUT     0x1000000

extern const char D_FE_0013DF60[];
extern int scePrintf(const char *, ...);

int sceGsExecLoadImage(sceGsLoadImage *lp, void *srcaddr)
{
    unsigned int timeout = 0;

    while (*D2_CHCR & 0x100) {
        if (timeout++ > TIMEOUT) {
            scePrintf(D_FE_0013DF60);
            return -1;
        }
    }
    *D2_QWC = 6;
    if (((unsigned int)lp & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)lp & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)lp & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    while (*D2_CHCR & 0x100) {
        if (timeout++ > TIMEOUT) {
            scePrintf(D_FE_0013DF60);
            return -1;
        }
    }
    *D2_QWC = lp->nloop;
    if (((unsigned int)srcaddr & 0x70000000) == 0x70000000) {
        *D2_MADR = ((unsigned int)srcaddr & 0x0FFFFFFF) | 0x80000000;
    } else {
        *D2_MADR = (unsigned int)srcaddr & 0x0FFFFFFF;
    }
    *D2_CHCR = 0x101;
    return 0;
}
