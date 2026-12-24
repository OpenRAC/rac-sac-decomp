/* func_00149098 -- 40 bytes.
 *
 * A function of the boot executable at 0x00149098; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores the object where the caller asks. Returns 37 without a place for
 * the result, 36 without an object, otherwise 0.
 */

int func_00149098(void *self, void **out)
{
    if (!out) return 37;
    if (!self) return 36;
    *out = self;
    return 0;
}
