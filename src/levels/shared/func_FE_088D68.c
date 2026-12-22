/* func_FE_088D68 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the width in blocks of 64 pixels of a texture buffer: rounded up, and to an even
 * number for the 8-bit and 4-bit formats.
 */

int func_FE_088D68(int format, int width)
{
    switch (format) {
    case 0:
    case 1:
    case 2:
    case 10:
    case 27:
    case 36:
    case 44:
    case 48:
    case 49:
    case 50:
    case 58:
        return (width + 63) / 64;
    case 19:
    case 20:
        width = (width + 63) / 64;
        return width + (width & 1);
    default:
        return 0;
    }
}
