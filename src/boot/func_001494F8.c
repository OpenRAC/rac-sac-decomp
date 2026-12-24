/* func_001494F8 -- 44 bytes.
 *
 * A function of the boot executable at 0x001494F8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Returns the sum of 48 words.
 */

int func_001494F8(int *items)
{
    int i, sum = 0;
    for (i = 0; i < 48; i++) sum += items[i];
    return sum;
}
