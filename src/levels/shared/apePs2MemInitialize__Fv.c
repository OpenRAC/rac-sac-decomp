/* apePs2MemInitialize__Fv -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * On first call, sets up the memory heaps and records the free region
 * between the end of the program stack and the top of the 32 MB of RAM.
 */

struct PlatformGlobals {
    char pad_000[0x44C];
    unsigned int freeStart;     /* 0x44C */
    unsigned int freeSize;      /* 0x450 */
};

extern unsigned char D_FE_0010A52C;
extern struct PlatformGlobals gplatformGlobals;
extern char _end[];
extern char _stack_size[];
extern unsigned int apePs2MemFullAllocAndFree__Fv(void);
extern void apePs2MemInitHeaps__FUi(unsigned int size);

void apePs2MemInitialize__Fv(void)
{
    unsigned int start;

    if (D_FE_0010A52C == 0) {
        D_FE_0010A52C = 1;
        apePs2MemInitHeaps__FUi(apePs2MemFullAllocAndFree__Fv());
        start = (unsigned int)_end + (unsigned int)_stack_size;
        gplatformGlobals.freeStart = start;
        gplatformGlobals.freeSize = 0x2000000 - start;
    }
}
