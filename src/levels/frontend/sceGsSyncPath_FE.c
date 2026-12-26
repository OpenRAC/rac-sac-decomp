/* sceGsSyncPath -- 788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits until the paths to the graphics synthesizer are idle, or only reports their state. In the first mode it
 * waits in turn for DMA channels 1 and 2, the second vector interface, vector unit 1 and the graphics interface,
 * returns 0, or prints the registers and returns -1 when one of them does not finish. In the second mode it returns
 * one bit for each of the five that is still busy.
 */

/* Reads the status register of the vector units. The assembler must not add a wait after it. */
static __inline__ unsigned int EeVuStatus(void)
{
    unsigned int r;

    __asm__ __volatile__(".set noreorder\n\tcfc2.ni %0,$vi29\n\t.set reorder" : "=r"(r));
    return r;
}

#define REG(address) (*(volatile unsigned int *)(address))

extern void scePrintf(const char *, ...);

extern char D_FE_0013DCB0[];
extern char D_FE_0013DD90[];
extern char D_FE_0013DDC0[];
extern char D_FE_0013DDF0[];
extern char D_FE_0013DE18[];
extern char D_FE_0013DCE0[];
extern char D_FE_0013DCF0[];
extern char D_FE_0013DD00[];
extern char D_FE_0013DD10[];
extern char D_FE_0013DD20[];
extern char D_FE_0013DD30[];
extern char D_FE_0013DD40[];
extern char D_FE_0013DD50[];
extern char D_FE_0013DD60[];
extern char D_FE_0013DD78[];

/* Prints which path is stuck and the registers of all of them. */
static __inline__ int ReportTimeout(const char *message)
{
    scePrintf(message);
    scePrintf(D_FE_0013DCE0, REG(0x10009000));
    scePrintf(D_FE_0013DCF0, REG(0x10009030));
    scePrintf(D_FE_0013DD00, REG(0x10009010));
    scePrintf(D_FE_0013DD10, REG(0x10009020));
    scePrintf(D_FE_0013DD20, REG(0x1000A000));
    scePrintf(D_FE_0013DD30, REG(0x1000A030));
    scePrintf(D_FE_0013DD40, REG(0x1000A010));
    scePrintf(D_FE_0013DD50, REG(0x1000A020));
    scePrintf(D_FE_0013DD60, REG(0x10003C00));
    scePrintf(D_FE_0013DD78, REG(0x10003020));
    return -1;
}

int sceGsSyncPath(int mode, unsigned short timeout)
{
    unsigned int count = 0;
    unsigned int status;
    int busy;

    if (mode == 0) {
        while (REG(0x10009000) & 0x100) {
            if (count++ > 0x1000000) {
                return ReportTimeout(D_FE_0013DCB0);
            }
        }
        while (REG(0x1000A000) & 0x100) {
            if (count++ > 0x1000000) {
                return ReportTimeout(D_FE_0013DD90);
            }
        }
        while (REG(0x10003C00) & 0x1F000003) {
            if (count++ > 0x1000000) {
                return ReportTimeout(D_FE_0013DDC0);
            }
        }
        status = EeVuStatus();
        while (status & 0x100) {
            if (count++ > 0x1000000) {
                return ReportTimeout(D_FE_0013DDF0);
            }
            status = EeVuStatus();
        }
        while (REG(0x10003020) & 0xC00) {
            if (count++ > 0x1000000) {
                return ReportTimeout(D_FE_0013DE18);
            }
        }
        return 0;
    }
    busy = 0;
    if (REG(0x10009000) & 0x100) {
        busy = 1;
    }
    if (REG(0x1000A000) & 0x100) {
        busy |= 2;
    }
    if (REG(0x10003C00) & 0x1F000003) {
        busy |= 4;
    }
    status = EeVuStatus();
    if (status & 0x100) {
        busy |= 8;
    }
    if (REG(0x10003020) & 0xC00) {
        busy |= 0x10;
    }
    return busy;
}
