/* func_0011D690 -- 68 bytes.
 *
 * A function of the boot executable at 0x0011D690; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Copies a string, its end mark included, into a fixed buffer, the text of
 * the movie library's last error. Each character is read a second time to test
 * for the end mark, as in the retail code.
 */

extern char D_00288708[];

void func_0011D690(const char *text)
{
    char *out = D_00288708;

    *out = *text;
    while (*text) {
        text++;
        out++;
        *out = *text;
    }
}
