/* HUD_FontPrintLeftScaled__FssPCcff -- 808 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a string from left to right at a given scale. The byte 0x90 selects a colour,
 * 0x95 introduces an icon, and printing stops past the right side of the screen.
 */

struct AglTexture;
struct Glyph {
    unsigned char u;
    unsigned char v;
    unsigned char width;
    signed char drop;
};
extern unsigned char D_FE_000FB458;
extern unsigned int D_FE_000FB454;
extern unsigned int *D_FE_000FB63C;
extern unsigned char D_FE_000FB480;
extern unsigned int HUD_gFontColorEntry[];
extern unsigned int HUD_FontStringLength__FPCc(const char *text);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *used);
extern struct AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int icon);
extern struct AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int font);
extern struct Glyph func_FE_028FE0(unsigned char ch, unsigned char page);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(struct AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

static __inline__ int IsIconCode(unsigned char c)
{
    return c == 0x95;
}

/* Draws one glyph on the base line y and returns its width on the screen. */
static __inline__ float DrawGlyph(struct Glyph glyph, unsigned int page, float x, short y, short height, float scaleX, float scaleY, unsigned int color)
{
    float width = glyph.width * scaleX;
    short drop = glyph.drop * scaleY;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(page), x, y + drop - height, x + width, y + drop, glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
    return width;
}

void HUD_FontPrintLeftScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY)
{
    unsigned int color;
    float penX;
    unsigned int length;
    unsigned int i;
    short height;
    float spacing;

    if (text == 0)
        return;

    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;

    penX = x;
    length = HUD_FontStringLength__FPCc(text);
    height = scaleY * 16.0f;
    spacing = scaleX * 0.0f;
    for (i = 0; i < length; i++) {
        unsigned char c = text[i];

        if (IsColorCode(c)) {
            i++;
            if (D_FE_000FB480) {
                int entry = (unsigned char)text[i] - 1;

                if ((unsigned char)entry >= 16)
                    color = HUD_gFontColorEntry[0];
                else
                    color = HUD_gFontColorEntry[entry];
            }
            continue;
        }
        if (IsIconCode(c)) {
            unsigned int start = i + 1;
            unsigned int used = 0;
            unsigned int icon = LOCDBASE_Utf8ToU32__FPA6_UcPUi(text + start, &used);

            HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetIconTextureID__14DrawObjManagerUi(icon), penX, y - 16, x + 16, y, 0xFFFFFFFF);
            penX += scaleX * 16.0f;
            i = start + used;
        } else {
            int page = c - 0x92;

            if ((unsigned char)(c - 0x92) >= 2)
                page = 0;
            if (page)
                i++;
            penX += DrawGlyph(func_FE_028FE0(text[i], page), page, penX, y, height, scaleX, scaleY, color) + spacing;
        }
        if (penX > 480.0f)
            break;
    }
    D_FE_000FB454 = color;
}
