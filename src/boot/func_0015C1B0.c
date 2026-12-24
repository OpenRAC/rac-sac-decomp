/* func_0015C1B0 -- 40 bytes.
 *
 * A function of the boot executable at 0x0015C1B0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the value behind the third argument to 0 when the fourth is not null;
 * the value behind the fourth is not touched. Returns 37 if the second or
 * the third argument is null, otherwise 50.
 */

int func_0015C1B0(void *self, void *argument_1, void **first, void **second)
{
    if (!first) return 37;
    if (second) *first = 0;
    if (!argument_1) return 37;
    return 50;
}
