/* func_FE_041170 -- 160 bytes. FE.REL:0x041170 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x04118D (164 bytes linked)
 *
 * Ported from src/levels/shared/FRONTEND_01C9C0.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

extern unsigned int strlen(const char *);

char *func_FE_041170(const char *src, char *dst)
{
    unsigned int n = strlen(src) + 1;
    unsigned int i;

    for (i = 0; i < n - 1 && src[i] != 0; i++) {
        unsigned char c = src[i];
        if ((unsigned int)(c - 'A') < 26) {
            dst[i] = c + 0x20;
        } else {
            dst[i] = c;
        }
    }
    dst[n - 1] = 0;
    return &dst[n];
}
