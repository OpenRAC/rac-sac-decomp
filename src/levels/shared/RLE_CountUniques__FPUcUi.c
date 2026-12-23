/* RLE_CountUniques__FPUcUi -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the leading bytes that do not start a run of equal bytes, up to 0x80.
 */

extern unsigned char RLE_CountRepeats__FPUcUi(const unsigned char *data, unsigned int maximum);

unsigned char RLE_CountUniques__FPUcUi(const unsigned char *data, unsigned int maximum)
{
    unsigned int n;
    unsigned int i;
    unsigned char count;

    if (maximum > 0x80) n = 0x80; else n = maximum;
    count = 0;
    for (i = 0; i < n; i++) {
        if (RLE_CountRepeats__FPUcUi(data + i, 2) == 0)
            count++;
        else
            break;
    }
    return count;
}
