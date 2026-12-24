/* func_00169A08 -- 72 bytes.
 *
 * A function of the boot executable at 0x00169A08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Reports the memory of the object, 416 bytes, to a tracker, then that of its
 * buffers through func_001696F0. Returns the result of the latter.
 */

extern void func_001494C8(void *tracker, int kind, int size);
extern int func_001696F0(void *self, void *tracker);

int func_00169A08(void *self, void *tracker)
{
    func_001494C8(tracker, 8, 416);
    return func_001696F0(self, tracker);
}
