/* HUD_FontStringPixelLength__FPCcUi -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a UTF-8 style string and accumulates its pixel width: 0x90 is skipped,
 * 0x95 decodes a multi-byte code point, and the other bytes add a glyph width.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A96E8.c.
 */

struct Col {
    unsigned char a, b, c, d;
};
extern struct Col func_FE_028FE0(unsigned char idx, unsigned char sel);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(void *p, unsigned int *out);

unsigned short HUD_FontStringPixelLength__FPCcUi(const unsigned char *str, unsigned int len)
{
    unsigned int i;
    unsigned int n;
    unsigned short total;
    unsigned int used;
    unsigned char c;
    int sel;

    if (str == 0)
        return 0;
    i = 0;
    total = 0;
    while (i < len) {
        c = str[i];
        if ((c ^ 0x90) == 0) {
            i++;
        } else if ((c ^ 0x95) == 0) {
            n = i + 1;
            used = 0;
            LOCDBASE_Utf8ToU32__FPA6_UcPUi(str + n, &used);
            total += 0x10;
            i = n + used;
        } else {
            sel = c - 0x92;
            if ((unsigned char)(c - 0x92) >= 2)
                sel = 0;
            if (sel)
                i++;
            total = total + func_FE_028FE0(str[i], sel).c;
        }
        i++;
    }
    return total;
}
