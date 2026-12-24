/* func_00169BE8 -- 72 bytes.
 *
 * A function of the boot executable at 0x00169BE8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Adds the 420 bytes of the object to kind 8 of a memory usage tracker, then
 * passes both on to func_001696F0 and returns its result.
 */

extern void func_001494C8(void *tracker, int kind, int size);
extern int func_001696F0(void *self, void *tracker);

int func_00169BE8(void *self, void *tracker)
{
    func_001494C8(tracker, 8, 420);
    return func_001696F0(self, tracker);
}
