/* HUD_DrawHangulJamo__FUcssUi -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws one Hangul jamo from the font texture, its cell ending two pixels below
 * the given height, and returns its width in pixels.
 */

typedef struct AglTexture AglTexture;

/* Place of a glyph in the font texture: a 16-pixel cell and an offset in it. */
typedef struct JamoGlyph {
    unsigned char column;                   /* 0x00 */
    unsigned char row;                      /* 0x01 */
    unsigned char offset;                   /* 0x02 */
    unsigned char width;                    /* 0x03 */
} JamoGlyph;

extern JamoGlyph D_FE_000F6738[];

extern AglTexture *GetFontTextureID__14DrawObjManagerUi(unsigned int index);
struct DrawObj;
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
    AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0,
    unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);

unsigned int HUD_DrawHangulJamo__FUcssUi(unsigned char code, short x, short y, unsigned int color)
{
    JamoGlyph *glyph = &D_FE_000F6738[(unsigned char)(code - 0x31)];
    int u = glyph->column * 16;
    int v = glyph->row * 16;
    AglTexture *texture = GetFontTextureID__14DrawObjManagerUi(1);
    int bottom = y + 2;

    u += glyph->offset;
    HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(
        texture, x, bottom - 16, x + glyph->width, bottom,
        u, v, u + glyph->width, v + 16, color);
    return glyph->width;
}
