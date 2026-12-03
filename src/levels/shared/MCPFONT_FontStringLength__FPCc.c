/* Adapted from OpenRAC/rac5-sm-decomp, 6772c31caa36.
 * src/boot/MCPFONT_FontStringLength__FPCc.c
 */

int MCPFONT_FontStringLength__FPCc(const char *text) {
    int count;
    if (!text) return 0;
    count = 0;
    if (*text) {
        do {
            ++count;
        } while (text[count]);
    }
    return count;
}
