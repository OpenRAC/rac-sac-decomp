/* func_0015C190 -- 32 bytes.
 *
 * A function of the boot executable at 0x0015C190; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the result to 0. Returns 37 if the result pointer or the second
 * argument is null, otherwise 50.
 */

int func_0015C190(void *self, void *argument_1, void **result)
{
    if (!result) return 37;
    *result = 0;
    if (!argument_1) return 37;
    return 50;
}
