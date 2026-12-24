/* func_0013DB70 -- 40 bytes.
 *
 * A function of the boot executable at 0x0013DB70; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks an object and gives it back through a pointer. Returns 36 without an
 * object, 37 without a place for the result, otherwise 0.
 */

int func_0013DB70(void *self, void **out)
{
    if (!self) return 36;
    if (!out) return 37;
    *out = self;
    return 0;
}
