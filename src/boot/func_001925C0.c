/* func_001925C0 -- 176 bytes.
 *
 * A function of the boot executable at 0x001925C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Collects characters in a 128-byte line and sends the line with func_0019C990
 * at a newline or when 126 characters are stored.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01ED2258.c.
 */

extern int D_001D0114;          /* characters in the line */
extern char D_0028FC40[0x80];   /* the line */
extern int func_0019C990(const char *message);

void func_001925C0(int ch)
{
    if (D_001D0114 >= 0x7E) {
        D_001D0114 = 0;
        D_0028FC40[0x7F] = 0;
        func_0019C990(D_0028FC40);
    }
    if (ch == '\n') {
        D_0028FC40[D_001D0114] = ch;
        D_0028FC40[D_001D0114 + 1] = 0;
        D_001D0114 = 0;
        func_0019C990(D_0028FC40);
    } else {
        D_0028FC40[D_001D0114++] = ch;
    }
}
