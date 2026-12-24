/* func_001696F0 -- 92 bytes.
 *
 * A function of the boot executable at 0x001696F0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the memory of the object's buffers to a tracker: D_001B7E60 bytes when
 * the pointer at 0x180 is set, and the block size. Returns 0.
 */

typedef struct Object {
    char pad_00[0x154];
    int blockSize;              /* 0x154 */
    char pad_158[0x28];
    void *unk_180;              /* 0x180 */
} Object;

extern int D_001B7E60;

extern void func_001494C8(void *tracker, int kind, int size);

int func_001696F0(Object *self, void *tracker)
{
    if (self->unk_180) {
        func_001494C8(tracker, 8, D_001B7E60);
    }
    func_001494C8(tracker, 8, self->blockSize);
    return 0;
}
