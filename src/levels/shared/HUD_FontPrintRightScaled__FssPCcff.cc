/* HUD_FontPrintRightScaled__FssPCcff -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a scaled string that ends at x, going through it from the last character to the first. The colour,
 * icon and alternate font codes are looked for before the character they apply to; an icon is skipped:
 * nothing is drawn for it and it takes no room. Stops once a glyph would be left of the screen. The
 * retail code also tests the font code a second time after the first test has passed, and adds a
 * spacing that is the scale times zero.
 */

extern "C" {

struct AglTexture;
struct DrawObj;

struct FontGlyph {
    unsigned char u;        /* 0x0 */
    unsigned char v;        /* 0x1 */
    unsigned char width;    /* 0x2 */
    signed char drop;       /* 0x3 */
};

extern unsigned char D_FE_000FB458;
extern unsigned int D_FE_000FB454;
extern unsigned int *D_FE_000FB63C;
extern unsigned char D_FE_000FB480;
extern unsigned int HUD_gFontColorEntry[];
extern int HUD_FontStringLength__FPCc(const char *str);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *out);
extern AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int index);
extern FontGlyph func_FE_028FE0(unsigned char ch, unsigned char sel);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

static __inline__ int IsIconCode(unsigned char c)
{
    return c == 0x95;
}

/* The two codes before a character that name its font. */
static __inline__ int IsFontCode(unsigned char c)
{
    return (unsigned char)(c - 0x92) < 2;
}

static __inline__ int GetFont(unsigned char c, bool isFontCode)
{
    return isFontCode ? c - 0x92 : 0;
}

static __inline__ unsigned int FontColor(int index)
{
    if ((unsigned char)index >= 16)
        return HUD_gFontColorEntry[0];
    return HUD_gFontColorEntry[index];
}

void HUD_FontPrintRightScaled__FssPCcff(short startX, short y, const char *str, float scaleX, float scaleY)
{
    unsigned int color;
    int i;
    float x;
    float spacing;
    short height;

    if (str == 0)
        return;
    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;
    i = HUD_FontStringLength__FPCc(str) - 1;
    x = startX;
    height = scaleY * 16.0f;
    spacing = scaleX * 0.0f;
    for (; i >= 0; i--) {
        unsigned char c = str[i];
        int font = 0;

        if (i > 0) {
            unsigned char code = str[i - 1];
            int isFontCode;

            if (IsColorCode(code)) {
                if (D_FE_000FB480)
                    color = FontColor(c - 1);
                i--;
                continue;
            }
            if (IsIconCode(code)) {
                unsigned int used = 0;

                LOCDBASE_Utf8ToU32__FPA6_UcPUi(str + (i + 1), &used);
                i--;
                i -= used;
                continue;
            }
            isFontCode = IsFontCode(code);
            if (isFontCode) {
                i--;
                font = GetFont(code, isFontCode);
            }
        }
        {
            FontGlyph glyph = func_FE_028FE0(c, font);
            float width;
            short drop;

            width = glyph.width * scaleX;
            drop = glyph.drop * scaleY;
            x -= width + spacing;
            if (x < 0.0f && x + width < 0.0f)
                break;
            HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
                GetFontTextureID__14DrawObjManagerUi(font),
                x, y + drop - height, x + width, y + drop,
                glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
        }
    }
    D_FE_000FB454 = color;
}

}
