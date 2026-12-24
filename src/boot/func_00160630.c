/* func_00160630 -- 28 bytes.
 *
 * A function of the boot executable at 0x00160630; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_001601A0 with its own argument and returns the result.
 */

extern int func_001601A0(void *self);

int func_00160630(void *self)
{
    return func_001601A0(self);
}
