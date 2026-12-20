/* BUF_fgets__FPciPPUcPUi -- 188 bytes. FE.REL 0x042E68 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x60; 2 of 47 words differ.
 * The compiled end-of-input check branches with an empty delay slot and
 * jumps further, folding the tail test into that path, while retail fills
 * the delay slot with the load of minus one and tests the tail against that
 * register. This is a branch layout and delay slot mismatch.
 *
 * Reads characters from a buffered source into the caller's buffer until
 * size minus one characters, a newline, or end of input, terminates the
 * string, and returns the buffer, or zero if end of input hit before any
 * character was read.
 *
 * Reopen with a restructured loop such as a while loop with the
 * end-of-input test in the condition, or a single exit with one final test
 * of the last character, which may make the compiler keep minus one in a
 * register for the tail comparison.
 */
extern int BUF_fgetc__FPPUcPUi(unsigned char **src, unsigned int *pos);

char *BUF_fgets__FPciPPUcPUi(char *buf, int size, unsigned char **src, unsigned int *pos)
{
    char *p;
    int c;
    int n;

    p = buf;
    c = 0;
    n = size;
    for (;;) {
        n--;
        if (n <= 0) {
            break;
        }
        c = BUF_fgetc__FPPUcPUi(src, pos);
        if (c == -1) {
            break;
        }
        *p = c;
        p++;
        if (c == '\n') {
            break;
        }
    }
    if (c != -1) {
        *p = 0;
        return buf;
    }
    if (p != buf) {
        *p = 0;
        return buf;
    }
    return 0;
}
