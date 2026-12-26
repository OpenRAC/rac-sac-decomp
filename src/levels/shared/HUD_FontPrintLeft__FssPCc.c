/* HUD_FontPrintLeft__FssPCc -- 604 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a string that starts at the given position, with its colour changes
 * and icons.
 */

struct Glyph {
    unsigned char u;                        /* 0x00 */
    unsigned char v;                        /* 0x01 */
    unsigned char width;                    /* 0x02 */
    unsigned char drop;                     /* 0x03, signed */
};

typedef struct AglTexture AglTexture;

extern unsigned char D_FE_000FB458;
extern unsigned int D_FE_000FB454;
extern unsigned int *D_FE_000FB63C;
extern unsigned char D_FE_000FB480;
extern unsigned int HUD_gFontColorEntry[];

extern int HUD_FontStringLength__FPCc(const char *text);
extern int LOCDBASE_Utf8ToU32__FPA6_UcPUi(const unsigned char *text, unsigned int *used);
extern struct Glyph func_FE_028FE0(unsigned char ch, unsigned char page);
extern AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int page);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture,
    short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0,
    unsigned short u1, unsigned short v1, unsigned int color);

extern AglTexture *GetIconTextureID__14DrawObjManagerUi(unsigned int icon);
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(AglTexture *texture,
    short x0, short y0, short x1, short y1, unsigned int color);

/* Bytes that control the drawing of a string. */
static __inline__ int IsColorCode(unsigned char ch)
{
    return ch == 0x90;
}

static __inline__ int IsIconCode(unsigned char ch)
{
    return ch == 0x95;
}

/* The two codes before a character that name its font page. */
static __inline__ int IsPageCode(unsigned char ch)
{
    return (unsigned char)(ch - 0x92) < 2;
}

static __inline__ int GetPage(unsigned char ch)
{
    int page = ch - 0x92;

    return IsPageCode(ch) ? page : 0;
}

/* Draws a character and returns the position after it. */
static __inline__ int DrawGlyph(struct Glyph glyph, int page, int x, short y, unsigned int color)
{
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        GetFontTextureID__14DrawObjManagerUi(page),
        x, y + (signed char)glyph.drop - 16, glyph.width + x, y + (signed char)glyph.drop,
        glyph.u, glyph.v, glyph.u + glyph.width, glyph.v + 16, color);
    return glyph.width + x;
}

void HUD_FontPrintLeft__FssPCc(short x, short y, const char *string)
{
    const unsigned char *text = (const unsigned char *)string;
    unsigned int color;
    unsigned int length;
    unsigned int i;

    if (text == 0) {
        return;
    }
    if (D_FE_000FB458) {
        color = D_FE_000FB454;
    } else {
        color = *D_FE_000FB63C;
    }
    D_FE_000FB454 = color;

    length = HUD_FontStringLength__FPCc(string);
    for (i = 0; i < length; i++) {
        unsigned char ch = text[i];

        if (IsColorCode(ch)) {
            /* Colour change. */
            i++;
            if (D_FE_000FB480) {
                int entry = text[i] - 1;

                if ((unsigned char)entry >= 16) {
                    color = HUD_gFontColorEntry[0];
                } else {
                    color = HUD_gFontColorEntry[entry];
                }
            }
        } else if (IsIconCode(ch)) {
            /* Icon. */
            unsigned int used = 0;
            short right;
            AglTexture *icon;

            i++;
            icon = GetIconTextureID__14DrawObjManagerUi(
                LOCDBASE_Utf8ToU32__FPA6_UcPUi(text + i, &used));
            right = x + 16;
            HUD_DrawTextureSimpleArea__FP10AglTexturessssUi(icon, x, y - 16, right, y, 0xFFFFFFFF);
            x = right;
            i += used;
        } else {
            int page = GetPage(ch);

            if (page != 0) {
                i++;
            }
            x = DrawGlyph(func_FE_028FE0(text[i], page), page, x, y, color);
        }
    }
    D_FE_000FB454 = color;
}
