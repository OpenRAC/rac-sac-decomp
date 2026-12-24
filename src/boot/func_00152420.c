/* func_00152420 -- 108 bytes.
 *
 * A function of the boot executable at 0x00152420; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Gives the number of bits per sample of a sound format: 8, 16, 24 or 32 for
 * the formats 1 to 5 and 0 for the formats 0 and 6 to 10. Returns 25 for an
 * unknown format, otherwise 0.
 */

int func_00152420(int format, int *bits)
{
    switch (format) {
    case 1:
        *bits = 8;
        break;
    case 2:
        *bits = 16;
        break;
    case 3:
        *bits = 24;
        break;
    case 4:
    case 5:
        *bits = 32;
        break;
    case 0:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
        *bits = 0;
        break;
    default:
        return 25;
    }
    return 0;
}
