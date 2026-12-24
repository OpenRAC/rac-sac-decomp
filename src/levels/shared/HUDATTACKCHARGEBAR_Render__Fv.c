/* HUDATTACKCHARGEBAR_Render__Fv -- 1128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the attack charge bar while it is visible: a black border, a tinted
 * background that blinks when the bar is full, and the filled part, whose
 * color fades toward one of two others. The font color ends up white with the
 * opacity of the bar.
 * The background has the same tint while the bar is not full and in the first
 * part of the blink; the retail contains both copies of that code.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B1818.c.
 */

typedef struct {
    int left;       /* 0x0 */
    int top;        /* 0x4 */
    int right;      /* 0x8 */
    int bottom;     /* 0xC */
} HUD_BoundingBox16;

typedef struct DrawObj DrawObj;

extern float D_L01_0025CA94;            /* full charge */
extern float D_L01_0025CA98;            /* current charge */
extern unsigned int D_L01_0025CA9C;     /* opacity */
extern float D_L01_0025CAA0;            /* color fade */
extern unsigned char D_L01_0025CAA8;    /* selects the second bar color */
extern unsigned char D_L01_0025CAA9;    /* blink counter */

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern unsigned int fptoui(float x);
extern void HUD_FontSetColor__FUi(unsigned int color);

static __inline__ unsigned int WithAlpha(unsigned int rgb, unsigned char alpha)
{
    return (alpha << 24) | rgb;
}

static __inline__ unsigned int Tint(unsigned int color, unsigned int tint)
{
    return (((((color >> 24) + 1) * (tint >> 24)) >> 8) << 24)
        | (((((color >> 16 & 0xFF) + 1) * (tint >> 16 & 0xFF)) >> 8) << 16)
        | (((((color >> 8 & 0xFF) + 1) * (tint >> 8 & 0xFF)) >> 8) << 8)
        | (((color & 0xFF) + 1) * (tint & 0xFF)) >> 8;
}

static __inline__ unsigned int Mix(int from, int to, float t)
{
    return fptoui(t * (float)(to - from) + (float)from);
}

static __inline__ unsigned int MixColor(unsigned int from, unsigned int to, float t)
{
    unsigned int color;

    color = Mix(from >> 24, to >> 24, t) << 24;
    color |= Mix(from >> 16 & 0xFF, to >> 16 & 0xFF, t) << 16;
    color |= Mix(from >> 8 & 0xFF, to >> 8 & 0xFF, t) << 8;
    color |= Mix(from & 0xFF, to & 0xFF, t);
    return color;
}

static __inline__ void FillBox(const HUD_BoundingBox16 *box, unsigned int color)
{
    HUD_DrawRectangleSimpleArea__FssssUi(box->left, box->top, box->right, box->bottom, color);
}

void HUDATTACKCHARGEBAR_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    int width;
    unsigned int color;

    if (D_L01_0025CA9C == 0)
        return;
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x26, &box, 0.0f);
    HUD_DrawRectangleSimpleArea__FssssUi(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1, WithAlpha(0, D_L01_0025CA9C));
    if (D_L01_0025CA94 == D_L01_0025CA98) {
        if (D_L01_0025CAA9 < 13)
            FillBox(&box, Tint((D_L01_0025CA9C << 24) | 0xFFFFFF, 0x8009A5D0));
        else
            FillBox(&box, Tint((D_L01_0025CA9C << 24) | 0xFFFFFF, 0xB0AEE4FF));
    } else {
        FillBox(&box, Tint((D_L01_0025CA9C << 24) | 0xFFFFFF, 0x8009A5D0));
    }
    width = (int)(((float)GetWidth__17HUD_BoundingBox16(&box) - 4.0f) * (D_L01_0025CA98 / D_L01_0025CA94)) + 2;
    color = D_L01_0025CAA8 ? 0xFFFF7003 : 0xFF0370FF;
    HUD_DrawRectangleSimpleArea__FssssUi(box.left + 2, box.top + 2, box.left + width, box.bottom - 2, MixColor(0xFF09A5D0, color, D_L01_0025CAA0));
    HUD_FontSetColor__FUi(WithAlpha(0xFFFFFF, D_L01_0025CA9C));
}
