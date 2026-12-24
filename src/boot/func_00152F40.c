/* func_00152F40 -- 28 bytes.
 *
 * A function of the boot executable at 0x00152F40; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Passes its two arguments on to func_00152F60, which stores the value in the
 * object, and returns its result.
 */

extern int func_00152F60(void *self, int value);

int func_00152F40(void *self, int value)
{
    return func_00152F60(self, value);
}
