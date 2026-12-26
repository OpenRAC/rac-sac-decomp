/* HUD_FontPrintLeftScaledBounded__FssPCciff -- 1212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a scaled string from left to right, with its colour changes and icons, inside a given width.
 * When the string is wider, drawing stops early and an ellipsis takes the place of the rest. The retail
 * code also adds a spacing that is the scale times zero.
 */

extern "C" {

struct AglTexture;
struct DrawObj;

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
extern int HUD_FontStringLength__FPCc(const char *text);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *used);
extern AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int icon);
extern AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int font);
extern int HUD_FontStringPixelLength__FPCc(const char *text);
extern Glyph func_FE_028FE0(unsigned char ch, unsigned char page);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);
extern DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

static __inline__ int IsIconCode(unsigned char c)
{
    return c == 0x95;
}

/* The two codes before a character that name its font page. */
static __inline__ int IsPageCode(unsigned char c)
{
    return (unsigned char)(c - 0x92) < 2;
}

static __inline__ int GetPage(unsigned char c)
{
    int page = c - 0x92;

    return IsPageCode(c) ? page : 0;
}

void HUD_FontPrintLeftScaledBounded__FssPCciff(short x, short y, const char *text, int maxWidth, float scaleX, float scaleY)
{
    unsigned int color;
    float penX;
    unsigned int length;
    unsigned int i;
    short height;
    float spacing;
    float limit;
    float end;
    int tooWide;
    int cut;

    if (text == 0)
        return;

    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;

    penX = x;
    length = HUD_FontStringLength__FPCc(text);
    tooWide = 1;
    spacing = scaleX * 0.0f;
    height = scaleY * 16.0f;
    Glyph ellipsis = func_FE_028FE0(0x89, 0);
    limit = maxWidth * scaleX;
    end = limit * scaleX + penX - ellipsis.width;
    if (!(limit < (short)HUD_FontStringPixelLength__FPCc(text) * scaleX))
        tooWide = 0;
    cut = 0;
    i = 0;
    if (length != 0) {
        do {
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
                unsigned int used;

                if (end < penX) {
                    cut = 1;
                    break;
                }
                used = 0;
                HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(GetIconTextureID__14DrawObjManagerUi(LOCDBASE_Utf8ToU32__FPA6_UcPUi(text + start, &used)), penX, y - 16, x + 16, y, 0xFFFFFFFF);
                penX += scaleX * 16.0f;
                i = start + used;
            } else {
                int page = GetPage(c);
                float width;
                short drop;

                if (page)
                    i++;
                Glyph glyph = func_FE_028FE0(text[i], page);
                width = glyph.width * scaleX;
                drop = glyph.drop * scaleY;
                if (tooWide && end < penX + width) {
                    cut = 1;
                    break;
                }
                HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(page),
                    penX, y + drop - height, penX + width, y + drop,
                    glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
                penX += width + spacing;
            }
            if (penX > 480.0f)
                break;
        } while (++i < length);
    }
    if (cut) {
        float width = ellipsis.width * scaleX;
        short drop = ellipsis.drop * scaleY;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(0),
            penX, y + drop - height, penX + width, y + drop,
            ellipsis.u, ellipsis.v, ellipsis.u + ellipsis.width, ellipsis.v + 16, color);
    }
    D_FE_000FB454 = color;
}

}
