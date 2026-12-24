/* func_00152490 -- 120 bytes.
 *
 * A function of the boot executable at 0x00152490; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Translates 8, 16, 24 or 32 into 1, 2, 3 or 4 and stores it through the
 * result pointer; any other value returns the code 25.
 */

int func_00152490(int bits, int *result)
{
    switch (bits) {
    case 8:
        *result = 1;
        break;
    case 16:
        *result = 2;
        break;
    case 24:
        *result = 3;
        break;
    case 32:
        *result = 4;
        break;
    default:
        return 25;
    }
    return 0;
}
