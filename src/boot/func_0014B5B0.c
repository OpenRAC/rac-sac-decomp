/* func_0014B5B0 -- 40 bytes.
 *
 * A function of the boot executable at 0x0014B5B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the object through the second argument and returns 0. Returns 37
 * without a place for the result and 36 without an object.
 */

int func_0014B5B0(void *self, void **result)
{
    if (!result) return 37;
    if (!self) return 36;
    *result = self;
    return 0;
}
