/* VSyncHandler__10McpLoadingi -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the loading screen from the vertical blank interrupt: loads the global pointer of the
 * program, keeps the floating-point registers of the interrupted code, counts the frame and
 * renders.
 */

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Lets the processor take interrupts. */
static __inline__ void EeEnableInterrupts(void)
{
    __asm__ __volatile__("ei");
}

typedef struct McpLoading McpLoading;

typedef struct PlatformGlobals {
    char pad_00[0x42C];
    int frameCount;                     /* 0x42C */
} PlatformGlobals;

extern volatile unsigned char _10McpLoading$s_InInterupt;
extern McpLoading _10McpLoading$s_mcpLoadObj;
extern PlatformGlobals gplatformGlobals;
extern int DIntr(void);
extern int EIntr(void);
extern void apePs2RestoreGP__Fv(void);
extern void apePs2StoreFPU__Fv(void);
extern void apePs2RestoreFPU__Fv(void);
extern void Render__10McpLoading(McpLoading *self);

int VSyncHandler__10McpLoadingi(int cause)
{
    DIntr();
    apePs2RestoreGP__Fv();
    apePs2StoreFPU__Fv();
    _10McpLoading$s_InInterupt++;
    gplatformGlobals.frameCount++;
    Render__10McpLoading(&_10McpLoading$s_mcpLoadObj);
    _10McpLoading$s_InInterupt--;
    apePs2RestoreFPU__Fv();
    EeSync();
    EeEnableInterrupts();
    EIntr();
    return 0;
}
