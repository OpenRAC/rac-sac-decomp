/* func_0016C538 -- 28 bytes.
 *
 * A function of the boot executable at 0x0016C538; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Stores 17 through the pointer and returns 0, or returns 37 for a null
 * pointer.
 */

int func_0016C538(int *out)
{
    if (!out)
        return 37;
    *out = 17;
    return 0;
}
