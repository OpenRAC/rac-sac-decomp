/* func_0015BD50 -- 28 bytes.
 *
 * A function of the boot executable at 0x0015BD50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001597C0 on the object with a second argument of 0 and returns the
 * result.
 */

extern int func_001597C0(void *self, int second);

int func_0015BD50(void *self)
{
    return func_001597C0(self, 0);
}
