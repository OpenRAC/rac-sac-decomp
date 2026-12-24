/* func_00195590 -- 108 bytes.
 *
 * A function of the boot executable at 0x00195590; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the file slot of a descriptor, or 0 when the descriptor is not below
 * 32. The slot semaphore is taken and released on both paths.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/F_iob_lookup.c.
 */

typedef struct {
    int handle;
    int flags;
    int reserved8;
    int reservedC;
} FileSlot;

extern FileSlot D_00292D40[32];
extern int D_001D01B0;
extern void func_00195328(void);
extern int func_00190DA0(int id);
extern int func_00190D80(int id);

FileSlot *func_00195590(unsigned int descriptor) {
    FileSlot *slot;
    func_00195328();
    func_00190DA0(D_001D01B0);
    if (descriptor >= 32) {
        func_00190D80(D_001D01B0);
        return 0;
    }
    slot = &D_00292D40[descriptor];
    func_00190D80(D_001D01B0);
    return slot;
}
