/* MCPFONT_FontStringPixelLength__FPCcUi -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds up the pixel widths of the first characters of a font string. A colour
 * code takes two bytes and no width; a font page code selects the page of the
 * character behind it.
 */

struct Col {
    unsigned char a, b, c, d;   /* u, v, advance width, signed drop */
};

extern struct Col func_FE_03ED28(unsigned char idx, unsigned char page);

/* The code that is followed by the number of a colour. */
static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

/* The two codes that select the font page of the next character. */
static __inline__ int IsFontCode(unsigned char c)
{
    return (unsigned char)(c - 0x92) < 2;
}

/* Page selected by a font page code, 0 for any other character. */
static __inline__ int GetFontPage(unsigned char c)
{
    return IsFontCode(c) ? c - 0x92 : 0;
}

unsigned short MCPFONT_FontStringPixelLength__FPCcUi(const char *text, unsigned int count)
{
    unsigned int i;
    unsigned short width;

    if (text == 0)
        return 0;
    width = 0;
    for (i = 0; i < count; i++) {
        unsigned char c = text[i];

        if (IsColorCode(c)) {
            i++;
        } else {
            int page = GetFontPage(c);

            if (page)
                i++;
            width += func_FE_03ED28(text[i], page).c;
        }
    }
    return width;
}
