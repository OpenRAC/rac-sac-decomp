/* func_00176318 -- 36 bytes.
 *
 * A function of the boot executable at 0x00176318; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Flushes the caches after code was loaded or changed: it calls the cache
 * function with operation 0 and then with operation 2.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/snDllCacheFlush.c.
 */

extern void func_00190FE0(int mode);
void func_00176318(void) {
    func_00190FE0(0);
    func_00190FE0(2);
}
