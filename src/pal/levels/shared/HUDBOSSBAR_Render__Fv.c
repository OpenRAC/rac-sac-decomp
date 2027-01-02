/* HUDBOSSBAR_Render__Fv -- 1416 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the boss bar: icon, frame, the health bar and the shield bar, each
 * growing towards its value at a limited speed, and the name of the boss.
 * The box of the bar is asked for a second time before the shield is drawn,
 * and the bar colour is worked out twice from the same values.
 */

typedef struct {
    int left;               /* 0x0 */
    int top;                /* 0x4 */
    int right;              /* 0x8 */
    int bottom;             /* 0xC */
} HUD_BoundingBox16;

extern int D_L01_0025CAB0;
extern int D_L01_0025CAB4;
extern float D_L01_0025CAB8;
extern float D_L01_0025CABC;
extern float D_L01_0025CAC0;
extern float D_L01_0025CAC4;
extern unsigned int D_L01_0025CAC8;
extern float D_L01_0025CACC;
extern float D_L01_0025CAD0;
extern unsigned int D_L01_0025CAD4;
extern unsigned int D_L01_0025CAD8;
extern float D_L01_0025CADC;
extern unsigned char D_L01_0025CB60;
extern float D_L01_0025CB64;
extern float D_L01_0025CB68;
extern char HUDBOSSBAR_G_Textbuffer[];

extern char *GetStr__Fi(int id);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX, float scaleY, float angle, unsigned int color, float time);
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintLeft__FssPCc(short x, short y, const char *text);
extern void HUD_SetUseEncodedTextColorTo__Fb(int use);

/* Moves an alpha value to its place in a packed colour. */
static __inline__ unsigned int AlphaBits(unsigned char alpha)
{
    return alpha << 24;
}

/* Multiplies two packed colours, component by component. */
static __inline__ unsigned int MultiplyColors(unsigned int a, unsigned int b)
{
    unsigned int out = (((a >> 24) * ((b >> 24) + 1)) >> 8) << 24 | (((a >> 16 & 0xFF) * ((b >> 16 & 0xFF) + 1)) >> 8) << 16;

    out |= (((a >> 8 & 0xFF) * ((b >> 8 & 0xFF) + 1)) >> 8) << 8;
    out |= ((a & 0xFF) * ((b & 0xFF) + 1)) >> 8;
    return out;
}

static __inline__ void DrawWidget(unsigned int widget, unsigned char mode)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, mode, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ const float *Clamp(const float *v, const float *lo, const float *hi)
{
    return *v < *lo ? lo : *hi < *v ? hi : v;
}

void HUDBOSSBAR_Render__Fv(void)
{
    HUD_BoundingBox16 box;

    if (D_L01_0025CAC8 != 0) {
        unsigned int color;
        unsigned int tint;
        int filled;
        float target;
        float step;

        D_L01_0025CACC += D_L01_0025CAD0;
        if (D_L01_0025CACC > 1.0f) {
            D_L01_0025CACC = 1.0f;
        }
        DrawWidget(0x371, 0);
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x48, &box, 0.0f);
        HUD_DrawRectangleSimpleArea__FssssUi(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1, AlphaBits(D_L01_0025CAC8));

        color = MU_LerpColor__FUiUif(D_L01_0025CAD4, 0xAD612D, D_L01_0025CACC);
        tint = MultiplyColors(color | 0x80000000, (D_L01_0025CAC8 << 24) | 0xFFFFFF);
        HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, tint);
        {
            float delta;
            float lowest;

            target = GetWidth__17HUD_BoundingBox16(&box) - 4.0f;
            target *= D_L01_0025CABC / D_L01_0025CAB8;
            delta = target - D_L01_0025CB64;
            lowest = -D_L01_0025CADC;
            step = *Clamp(&delta, &lowest, &D_L01_0025CADC);
            D_L01_0025CB64 += step;
        }
        filled = (int)D_L01_0025CB64 + 2;
        HUD_DrawRectangleSimpleArea__FssssUi(box.left + 2, box.top + 2, box.left + filled, box.bottom - 2,
                                             MultiplyColors(color | 0x80000000, (D_L01_0025CAC8 << 24) | 0xFFFFFF));

        if (D_L01_0025CAB0 != 0) {
            {
                float delta;
                float lowest;

                target = GetWidth__17HUD_BoundingBox16(&box);
                target *= D_L01_0025CAC4 / D_L01_0025CAC0;
                delta = target - D_L01_0025CB68;
                lowest = -D_L01_0025CADC;
                step = *Clamp(&delta, &lowest, &D_L01_0025CADC);
                D_L01_0025CB68 += step;
            }
            HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x48, &box, 0.0f);
            HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.left + D_L01_0025CB68, box.bottom,
                                                 MultiplyColors(D_L01_0025CAD8, (D_L01_0025CAC8 << 24) | 0xFFFFFF));
        }

        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x49, &box, 0.0f);
        HUD_FontSetColor__FUi(AlphaBits(D_L01_0025CAC8) | 0xFFFFFF);
        if (D_L01_0025CB60) {
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, HUDBOSSBAR_G_Textbuffer);
        } else {
            if (D_L01_0025CAB4 == 0x7AB) {
                HUD_SetUseEncodedTextColorTo__Fb(0);
            }
            HUD_FontPrintLeft__FssPCc(box.left, box.bottom, GetStr__Fi(D_L01_0025CAB4));
            HUD_SetUseEncodedTextColorTo__Fb(1);
        }
    }
}
