/* func_00168E58 -- 28 bytes.
 *
 * A function of the boot executable at 0x00168E58; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Calls func_00168E78 with its own argument and returns the result.
 */

extern int func_00168E78(void *self);

int func_00168E58(void *self)
{
    return func_00168E78(self);
}
