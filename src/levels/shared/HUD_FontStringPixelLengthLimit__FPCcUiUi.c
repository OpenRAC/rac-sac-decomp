/* HUD_FontStringPixelLengthLimit__FPCcUiUi -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks a font control-byte string, summing glyph advance widths, and stops
 * at the character count or when the pixel width passes the limit.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0A96E8.c.
 */
struct FontGlyph {
    unsigned char a, b, c, d;   /* 0x0..0x3; c is the advance width */
};
extern struct FontGlyph func_FE_028FE0(unsigned char ch, unsigned char sel);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned *out);

int HUD_FontStringPixelLengthLimit__FPCcUiUi(const char *str, unsigned len, unsigned limit)
{
    unsigned i;
    unsigned n;
    unsigned short width;
    unsigned cp;
    unsigned char c;
    int sel;
    int adv;

    if (str == 0)
        return 0;
    width = 0;
    i = 0;
    n = 0;
    while (n < len) {
        c = str[i];
        if ((c ^ 0x90) == 0) {
            i++;
        } else {
            if ((c ^ 0x95) == 0) {
                i++;
                cp = 0;
                LOCDBASE_Utf8ToU32__FPA6_UcPUi(str + i, &cp);
                n++;
                i += cp;
                adv = 16;
            } else {
                sel = c - 0x92;
                if ((unsigned char)(c - 0x92) >= 2)
                    sel = 0;
                n++;
                if (sel)
                    i++;
                adv = func_FE_028FE0(str[i], sel).c;
            }
            width += adv;
            if (limit < width)
                return (unsigned short)i;
        }
        i++;
    }
    return (unsigned short)len;
}
