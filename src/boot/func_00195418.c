/* func_00195418 -- 136 bytes.
 *
 * A function of the boot executable at 0x00195418; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reserves a free file slot. With the slot semaphore held it looks for the
 * first of the 32 slots whose flags are 0 and marks it with 0x10000000.
 * Returns the slot, or 0 when none is free.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/H_slotalloc.c.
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

FileSlot *func_00195418(void) {
    FileSlot *slot;
    func_00195328();
    func_00190DA0(D_001D01B0);
    for (slot = D_00292D40; slot < D_00292D40 + 32; ++slot) {
        if (slot->flags == 0) {
            slot->flags = 0x10000000;
            func_00190D80(D_001D01B0);
            return slot;
        }
    }
    func_00190D80(D_001D01B0);
    return 0;
}
