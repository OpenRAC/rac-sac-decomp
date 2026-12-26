/* HUD_FontPrintCenter__FssPCc -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a string centred on x, handling the inline colour, icon and alternate
 * font codes, and keeps the last colour as the current font colour.
 */

typedef struct AglTexture AglTexture;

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

extern int HUD_FontStringPixelLength__FPCc(const char *str);
extern int HUD_FontStringLength__FPCc(const char *str);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *out);
extern AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int index);
extern struct FontGlyph func_FE_028FE0(unsigned char ch, unsigned char sel);
extern void HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned int color);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

static __inline__ int IsColorCode(unsigned char c)
{
    return c == 0x90;
}

static __inline__ int IsIconCode(unsigned char c)
{
    return c == 0x95;
}

static __inline__ int DrawGlyph(int x, short y, struct FontGlyph glyph, unsigned int font, unsigned int color)
{
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetFontTextureID__14DrawObjManagerUi(font),
        x, y + glyph.drop - 16, glyph.width + x, y + glyph.drop,
        glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
    return glyph.width + x;
}

void HUD_FontPrintCenter__FssPCc(short x, short y, const char *str)
{
    unsigned int i;
    unsigned int len;
    unsigned int color;
    short width;
    unsigned int used;
    AglTexture *icon;
    unsigned char c;
    int entry;
    int sel;

    if (str == 0)
        return;
    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;
    width = HUD_FontStringPixelLength__FPCc(str);
    len = HUD_FontStringLength__FPCc(str);
    x -= width >> 1;
    for (i = 0; i < len; i++) {
        c = str[i];
        if (IsColorCode(c)) {
            i++;
            if (D_FE_000FB480) {
                entry = (unsigned char)str[i] - 1;
                if ((unsigned char)entry >= 16)
                    color = HUD_gFontColorEntry[0];
                else
                    color = HUD_gFontColorEntry[entry];
            }
        } else if (IsIconCode(c)) {
            i++;
            used = 0;
            icon = GetIconTextureID__14DrawObjManagerUi(LOCDBASE_Utf8ToU32__FPA6_UcPUi(str + i, &used));
            HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(icon, x, y - 16, x + 16, y, 0xFFFFFFFF);
            x += 16;
            i += used;
        } else {
            sel = c - 0x92;
            if ((unsigned char)(c - 0x92) >= 2)
                sel = 0;
            if (sel)
                i++;
            x = DrawGlyph(x, y, func_FE_028FE0(str[i], sel), sel, color);
        }
    }
    D_FE_000FB454 = color;
}
