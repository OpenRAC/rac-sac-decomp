/* func_0014E158 -- 40 bytes.
 *
 * A function of the boot executable at 0x0014E158; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes the object itself through the second argument. Returns 36 without an
 * object, 37 without a place for the result, otherwise 0.
 */

int func_0014E158(void *self, void **out)
{
    if (!self) return 36;
    if (!out) return 37;
    *out = self;
    return 0;
}
