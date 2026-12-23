/* MCPFONT_FontPrintCenterScaled__FssPCcff -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a scaled string centred on x. Colour codes return to the default
 * colour and font page codes select the texture of the next character; the
 * line stops at the right edge of the screen.
 */

struct FontGlyph {
    unsigned char u;        /* 0x0 */
    unsigned char v;        /* 0x1 */
    unsigned char width;    /* 0x2 */
    signed char drop;       /* 0x3 */
};

extern unsigned int D_FE_00108694;      /* current font colour */
extern unsigned int D_FE_001BEE38[];    /* texture of each font page */

extern int MCPFONT_FontStringPixelLength__FPCc(const char *text);
extern int MCPFONT_FontStringLength__FPCc(const char *text);
extern struct FontGlyph func_FE_03ED28(unsigned char idx, unsigned char page);
extern void MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(unsigned int texture,
    short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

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

/* Draws a glyph with its bottom at y and returns its scaled width. */
static __inline__ float DrawGlyph(struct FontGlyph glyph, int page, float x, short y, short height,
                                  float scaleX, float scaleY, unsigned int color)
{
    float width = glyph.width * scaleX;
    short drop = glyph.drop * scaleY;

    MCPFONT_DrawTextureSimpleArea__FUissssUsUsUsUsUi(D_FE_001BEE38[page],
        x, y + drop - height, x + width, y + drop,
        glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
    return width;
}

void MCPFONT_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY)
{
    unsigned int color;
    unsigned int i;
    unsigned int length;
    short width;
    short height;
    float penX;
    float gap;

    if (text == 0)
        return;
    color = D_FE_00108694;
    width = MCPFONT_FontStringPixelLength__FPCc(text) * scaleX;
    length = MCPFONT_FontStringLength__FPCc(text);
    x -= width >> 1;
    penX = x;
    height = scaleY * 16.0f;
    gap = scaleX * 0.0f;
    for (i = 0; i < length; i++) {
        unsigned char c = text[i];

        if (IsColorCode(c)) {
            color = D_FE_00108694;
        } else {
            int page = GetFontPage(c);

            if (page)
                i++;
            penX += DrawGlyph(func_FE_03ED28(text[i], page), page, penX, y, height, scaleX, scaleY, color) + gap;
            if (penX > 480.0f)
                break;
        }
    }
}
