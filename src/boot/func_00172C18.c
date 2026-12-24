/* func_00172C18 -- 24 bytes.
 *
 * A function of the boot executable at 0x00172C18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Writes zero through the second argument and returns 0; returns 37 when
 * that pointer is null. The first argument is not used.
 */

int func_00172C18(void *object, int *value)
{
    if (value == 0) {
        return 37;
    }
    *value = 0;
    return 0;
}
