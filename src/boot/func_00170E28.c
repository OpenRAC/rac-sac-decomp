/* func_00170E28 -- 28 bytes.
 *
 * A function of the boot executable at 0x00170E28; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores 1 through the pointer and returns 0; returns 37 when there is no
 * pointer. The first argument is not used.
 */

int func_00170E28(void *self, int *out)
{
    if (!out)
        return 37;
    *out = 1;
    return 0;
}
