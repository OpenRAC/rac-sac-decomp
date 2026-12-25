/* func_00195398 -- 124 bytes.
 *
 * A function of the boot executable at 0x00195398; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Counts the file slots that are in use, with the slot semaphore held.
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

int func_00195398(void)
{
    FileSlot *slot;
    int count = 0;

    func_00195328();
    func_00190DA0(D_001D01B0);
    for (slot = D_00292D40; slot < D_00292D40 + 32; ++slot) {
        if (slot->flags != 0)
            count++;
    }
    func_00190D80(D_001D01B0);
    return count;
}
