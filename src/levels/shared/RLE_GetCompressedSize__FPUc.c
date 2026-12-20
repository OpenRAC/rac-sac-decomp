/* RLE_GetCompressedSize__FPUc -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the size stored in an "RE00" compressed block header, or -1.
 */

int RLE_GetCompressedSize__FPUc(unsigned char *data)
{
    int valid;

    if (data == 0)
        return -1;
    valid = 1;
    if (data[0] != 'R')
        valid = 0;
    if (data[1] != 'E')
        valid = 0;
    if (data[2] != '0')
        valid = 0;
    if (data[3] != '0')
        valid = 0;
    if (!valid)
        return -1;
    return *(int *)(data + 8);
}
