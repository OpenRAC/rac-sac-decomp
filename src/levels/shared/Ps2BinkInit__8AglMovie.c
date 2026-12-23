/* Ps2BinkInit__8AglMovie -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the movie player once: gives it its allocator, loads the sound
 * library and sets up its heap, volumes and sound system on the IOP.
 */

extern unsigned char _8AglMovie$s_binkActive;
extern void *_8AglMovie$s_iop_addr;

extern void apePs2MemAcquireVolatile__Fv(void);
extern void *aglPs2MovieMalloc__FUi(unsigned int size);
extern void aglPs2MovieFree__FPv(void *allocation);
extern void BinkSetMemory(void *(*alloc)(unsigned int size), void (*release)(void *allocation));
extern int apePs2LoadIrx__FPCciT0(const char *name, int argc, const char *argv);
extern int RAD_IOPMemoryAmount(int streams);
extern void *sceSifAllocIopHeap(int size);
extern int sceSifFreeIopHeap(void *addr);
extern int RAD_IOPStartUp(int streams, int core, void *memory, int flags);
extern void RAD_IOPHardwareVolumes(int core, int left, int right, int effectLeft, int effectRight);
extern int BinkOpenRAD_IOP(int param);
extern int BinkSetSoundSystem(int (*open)(int param), int param);
extern const char D_FE_00112420[];

int Ps2BinkInit__8AglMovie(void)
{
    if (!_8AglMovie$s_binkActive) {
        int loaded;
        int core;
        int flags;

        apePs2MemAcquireVolatile__Fv();
        BinkSetMemory(aglPs2MovieMalloc__FUi, aglPs2MovieFree__FPv);
        loaded = apePs2LoadIrx__FPCciT0(D_FE_00112420, 0, 0);
        _8AglMovie$s_iop_addr = sceSifAllocIopHeap(RAD_IOPMemoryAmount(2));
        if (_8AglMovie$s_iop_addr == 0) {
            return 0;
        }
        core = -1;
        flags = 2;
        if (loaded == 0) {
            core = 3;
            flags = 0x12;
        }
        if (!RAD_IOPStartUp(1, core, _8AglMovie$s_iop_addr, flags)) {
            sceSifFreeIopHeap(_8AglMovie$s_iop_addr);
            return 0;
        }
        RAD_IOPHardwareVolumes(1, 0x3FFF, 0x3FFF, 0x7FFF, 0x7FFF);
        BinkSetSoundSystem(BinkOpenRAD_IOP, 1);
        _8AglMovie$s_binkActive++;
    }
    return 1;
}
