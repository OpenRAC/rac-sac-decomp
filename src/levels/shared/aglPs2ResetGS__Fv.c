/* aglPs2ResetGS__Fv -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the GS path and graph state for the current display mode, programs
 * the three GS parameter words, and then clears VRAM and reinitialises the
 * GS registers.
 */

struct PlatformGlobals {
    unsigned char pad_000[0x438];
    union {                         /* 0x438 */
        unsigned long long wide;
        short s16;
        unsigned short u16;
    } mode;
};

extern struct PlatformGlobals gplatformGlobals;
extern void sceGsResetPath(void);
extern void sceGsSyncV(int mode);
extern void sceGsResetGraph(unsigned int a, int b, int c, int d);
extern int sceGsGetGParam(void);
extern void sceGsSyncVCallback(void *cb);
extern void aglPs2ClearVRAM__FRC7ApeRGBA(const void *color);
extern void aglPs2InitGsRegisters__Fv(void);
extern char func_FE_0818D8[];
extern unsigned char _12ApeRGBAConst$BLACK[];

void aglPs2ResetGS__Fv(void)
{
    unsigned int field;

    field = (unsigned int)(gplatformGlobals.mode.wide >> 37) & 1;
    sceGsResetPath();
    sceGsSyncV(0);
    sceGsResetGraph(field, 1, gplatformGlobals.mode.s16, 0);
    ((short *)sceGsGetGParam())[0] = 1;
    ((short *)sceGsGetGParam())[1] = gplatformGlobals.mode.u16;
    ((short *)sceGsGetGParam())[2] = 0;
    sceGsSyncVCallback(func_FE_0818D8);
    aglPs2ClearVRAM__FRC7ApeRGBA(_12ApeRGBAConst$BLACK);
    aglPs2InitGsRegisters__Fv();
}
