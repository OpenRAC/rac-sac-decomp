/* sceGsPutDispEnv -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a display environment to the GS privileged registers; the display
 * circuit used depends on the GS version.
 */

typedef struct {
    unsigned long pmode, smode2, dispfb, display, bgcolor;
} sceGsDispEnv;

typedef struct {
    short sceGsInterMode, sceGsOutMode, sceGsFFMode, sceGsVersion;
} sceGsGParam;

extern sceGsGParam *sceGsGetGParam(void);

#define GS_REG(a) (*(volatile unsigned long *)(a))

void sceGsPutDispEnv(sceGsDispEnv *disp)
{
    if (sceGsGetGParam()->sceGsVersion == 1) {
        GS_REG(0x12000000) = disp->pmode;
        GS_REG(0x12000070) = disp->dispfb;
        GS_REG(0x12000080) = disp->display;
        GS_REG(0x120000C0) = disp->bgcolor;
    } else {
        GS_REG(0x12000000) = disp->pmode;
        GS_REG(0x12000020) = disp->smode2;
        GS_REG(0x12000090) = disp->dispfb;
        GS_REG(0x120000A0) = disp->display;
        GS_REG(0x120000E0) = disp->bgcolor;
    }
}
