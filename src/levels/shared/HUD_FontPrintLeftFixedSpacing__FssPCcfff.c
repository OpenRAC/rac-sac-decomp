/* HUD_FontPrintLeftFixedSpacing__FssPCcfff -- 772 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prints a scaled string from x to the right, centring every character in a
 * cell of fixed width, and stops past the right edge of the screen.
 */

struct Col {
    unsigned char a, b, c, d;   /* u, v, advance width, signed drop */
};

extern unsigned char D_FE_000FB458;     /* keep the colour of the last print */
extern unsigned int D_FE_000FB454;      /* colour of the last print */
extern unsigned int *D_FE_000FB63C;     /* default colour */
extern unsigned char D_FE_000FB480;     /* colour codes enabled */
extern unsigned int HUD_gFontColorEntry[];

extern int HUD_FontStringLength__FPCc(const char *str);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const char *p, unsigned int *used);
extern struct Col func_FE_028FE0(unsigned char idx, unsigned char sel);
extern void *GetFontTextureID__14DrawObjManagerUi(unsigned int index);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(void *texture, short x0, short y0, short x1, short y1,
    unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern unsigned int GetIconTextureID__14DrawObjManagerUi(unsigned int iconId);
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(unsigned int texture, short x0, short y0, short x1, short y1,
    unsigned int color);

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

static __inline__ void DrawCentred(struct Col glyph, int font, float x, short y, float spacing, float scaleX,
    float scaleY, short height, unsigned int color)
{
    float width = glyph.c * scaleX;
    short drop = (signed char)glyph.d * scaleY;
    float indent = (spacing - width) * 0.5f;

    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetFontTextureID__14DrawObjManagerUi(font),
        x + indent, y + drop - height, x + indent + width, y + drop,
        glyph.a, glyph.b, glyph.a + glyph.c, glyph.b + 16, color);
}

void HUD_FontPrintLeftFixedSpacing__FssPCcfff(short x, short y, const char *str, float spacing, float scaleX, float scaleY)
{
    unsigned int color;
    unsigned int used;
    unsigned int i;
    unsigned int len;
    unsigned int next;
    int sel;
    float penX;
    short height;
    unsigned char c;

    if (str == 0)
        return;
    if (D_FE_000FB458)
        color = D_FE_000FB454;
    else
        color = *D_FE_000FB63C;
    D_FE_000FB454 = color;

    penX = x;
    len = HUD_FontStringLength__FPCc(str);
    height = scaleY * 16.0f;
    for (i = 0; i < len; i++) {
        c = str[i];
        if (IsColorCode(c)) {
            i++;
            if (D_FE_000FB480)
                color = HUD_gFontColorEntry[str[i]];
            continue;
        }
        if (IsIconCode(c)) {
            next = i + 1;
            used = 0;
            HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(
                GetIconTextureID__14DrawObjManagerUi(LOCDBASE_Utf8ToU32__FPA6_UcPUi(str + next, &used)),
                x, y - 16, x + 16, y, 0xFFFFFFFF);
            penX += spacing;
            i = next + used;
        } else {
            sel = FontIndex(c);
            if (sel)
                i++;
            DrawCentred(func_FE_028FE0(str[i], sel), sel, penX, y, spacing, scaleX, scaleY, height, color);
            penX += spacing;
        }
        if (penX > 480.0f)
            break;
    }
    D_FE_000FB454 = color;
}
