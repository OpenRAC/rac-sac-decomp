/* func_FE_041210 -- 156 bytes. FE.REL:0x041210 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x041230 (160 bytes linked)
 *
 * Ported from src/levels/shared/FRONTEND_01CA60.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

extern unsigned int strlen(const char *s);

void func_FE_041210(char *src, char *dst)
{
    unsigned int len;
    unsigned int i;

    len = strlen(src);
    i = 0;
    while (i < len && src[i] != 0) {
        if (src[i] == ':') {
            dst[i] = 0;
            break;
        }
        dst[i] = src[i];
        i++;
    }
    dst[len - 1] = 0;
}
