/* BUF_fgetc__FPPUcPUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one character from a text buffer cursor, mapping a carriage return
 * to a line feed and consuming the pair, and decrements the remaining count.
 * Returns -1 when the buffer is exhausted.
 */
int BUF_fgetc__FPPUcPUi(unsigned char **cursor, unsigned int *remain)
{
    unsigned char c;

    if (*remain == 0) {
        return -1;
    }
    c = **cursor;
    if (c == 0xD) {
        *cursor = *cursor + 1;
        *remain = *remain - 1;
        c = 0xA;
    }
    *cursor = *cursor + 1;
    *remain = *remain - 1;
    return c;
}
