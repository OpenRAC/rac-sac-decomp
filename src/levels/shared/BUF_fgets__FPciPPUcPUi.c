/* BUF_fgets__FPciPPUcPUi -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one line of text from a memory buffer, like the standard fgets.
 */

extern int BUF_fgetc__FPPUcPUi(unsigned char **data, unsigned int *remaining);

char *BUF_fgets__FPciPPUcPUi(char *line, int size, unsigned char **data, unsigned int *remaining)
{
    int c = 0;
    char *out = line;

    while (--size > 0 && (c = BUF_fgetc__FPPUcPUi(data, remaining)) != -1) {
        *out++ = c;
        if (c == '\n') {
            break;
        }
    }
    if (c == -1 && out == line) {
        return 0;
    }
    *out = 0;
    return line;
}
