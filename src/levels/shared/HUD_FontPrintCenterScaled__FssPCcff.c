/* HUD_FontPrintCenterScaled__FssPCcff -- 856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a scaled string centred on x. The byte 0x90 selects a colour, 0x95
 * introduces an icon, and printing stops past the right side of the screen.
 */

struct AglTexture;
struct Glyph {
    unsigned char u;
    unsigned char v;
    unsigned char width;
    signed char drop;
};

extern unsigned char D_FE_000FB458;     /* keep the colour of the last print */
extern unsigned int D_FE_000FB454;      /* colour of the last print */
extern unsigned int *D_FE_000FB63C;     /* default colour */
extern unsigned char D_FE_000FB480;     /* colour codes enabled */
extern unsigned int HUD_gFontColorEntry[];

extern int HUD_FontStringPixelLength__FPCc(const char *text);
extern unsigned int HUD_FontStringLength__FPCc(const char *text);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *used);
extern struct AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int icon);
extern struct AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int font);
extern struct Glyph func_FE_028FE0(unsigned char ch, unsigned char page);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(struct AglTexture *texture, short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

static __inline__ int IsIconCode(unsigned char c)
{
    return c == 0x95;
}

static __inline__ int IsFontCode(unsigned char c)
{
    return (unsigned char)(c - 0x92) < 2;
}

static __inline__ int FontIndex(unsigned char c)
{
    return IsFontCode(c) ? c - 0x92 : 0;
}

static __inline__ unsigned int FontColor(int index)
{
    if ((unsigned char)index >= 16)
        return HUD_gFontColorEntry[0];
    return HUD_gFontColorEntry[index];
}

static __inline__ float DrawGlyph(struct Glyph glyph, int page, float x, short y, float scaleX, float scaleY,
    short height, float gap, unsigned int color)
{
    float width = glyph.width * scaleX;
    short drop = glyph.drop * scaleY;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(page),
        x, y + drop - height, x + width, y + drop,
        glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
    return width + gap;
}

void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY)
{
    unsigned int color;
    unsigned int length;
    unsigned int i;
    float penX;
    float gap;
    short height;
    short width;

    if (text == 0)
        return;
    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;

    i = 0;
    width = HUD_FontStringPixelLength__FPCc(text) * scaleX;
    length = HUD_FontStringLength__FPCc(text);
    x -= width >> 1;
    penX = x;
    height = scaleY * 16.0f;
    gap = scaleX * 0.0f;
    for (; i < length; i++) {
        unsigned char c = text[i];

        if (IsColorCode(c)) {
            i++;
            if (D_FE_000FB480)
                color = FontColor((unsigned char)text[i] - 1);
            continue;
        }
        if (IsIconCode(c)) {
            unsigned int start = i + 1;
            unsigned int used = 0;
            unsigned int icon = LOCDBASE_Utf8ToU32__FPA6_UcPUi(text + start, &used);

            HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetIconTextureID__14DrawObjManagerUi(icon), penX, y - 16, x + 16, y, 0xFFFFFFFF);
            i = start + used;
            penX += scaleX * 16.0f;
        } else {
            int page = FontIndex(c);

            if (page)
                i++;
            penX += DrawGlyph(func_FE_028FE0(text[i], page), page, penX, y, scaleX, scaleY, height, gap, color);
        }
        if (penX > 480.0f)
            break;
    }
    D_FE_000FB454 = color;
}
