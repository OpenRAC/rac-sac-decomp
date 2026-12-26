/* func_FE_0818D8 -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The vertical blank interrupt of the engine: loads the global pointer of the program and counts
 * the frame.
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

typedef struct PlatformGlobals {
    char pad_00[0x42C];
    int frameCount;                     /* 0x42C */
} PlatformGlobals;

extern PlatformGlobals gplatformGlobals;
extern int DIntr(void);
extern int EIntr(void);
extern void apePs2RestoreGP__Fv(void);

int func_FE_0818D8(int cause)
{
    DIntr();
    apePs2RestoreGP__Fv();
    gplatformGlobals.frameCount++;
    EeSync();
    EeEnableInterrupts();
    EIntr();
    return 0;
}
