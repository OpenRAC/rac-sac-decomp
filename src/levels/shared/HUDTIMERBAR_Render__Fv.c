/* HUDTIMERBAR_Render__Fv -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the timer bar: a black frame, a dark red background and a red bar whose
 * length moves towards the remaining share by at most ten pixels a frame.
 */

typedef struct HUD_BoundingBox16 {
    int left;                       /* 0x00 */
    int top;                        /* 0x04 */
    int right;                      /* 0x08 */
    int bottom;                     /* 0x0C */
} HUD_BoundingBox16;

typedef struct TimerBarLength {
    float value;                    /* 0x00 */
} TimerBarLength;

extern float D_L01_0025CD00;
extern unsigned int D_L01_0025CD04;
extern TimerBarLength D_L01_0025CD08;

extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(unsigned int widget, HUD_BoundingBox16 *box, float time);
struct DrawObj;
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern int GetWidth__17HUD_BoundingBox16(HUD_BoundingBox16 *box);

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    return *value < *low ? low : *high < *value ? high : value;
}

static __inline__ unsigned int ModulateColor(unsigned int a, unsigned int b)
{
    return ((((a >> 24) + 1) * (b >> 24) >> 8) << 24) |
           ((((a >> 16 & 0xFF) + 1) * (b >> 16 & 0xFF) >> 8) << 16) |
           ((((a >> 8 & 0xFF) + 1) * (b >> 8 & 0xFF) >> 8) << 8) |
           (((a & 0xFF) + 1) * (b & 0xFF) >> 8);
}

void HUDTIMERBAR_Render__Fv(void)
{
    HUD_BoundingBox16 box;
    unsigned int color;
    int length;

    if (D_L01_0025CD04 != 0) {
        HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x48, &box, 0.0f);
        box.bottom -= 50;
        box.top -= 50;
        HUD_DrawRectangleSimpleArea__FssssUi(box.left - 1, box.top - 1, box.right + 1, box.bottom + 1,
                                             (D_L01_0025CD04 & 0xFF) << 24);
        color = ModulateColor(D_L01_0025CD04 << 24 | 0xFFFFFF, 0x8000007F);
        HUD_DrawRectangleSimpleArea__FssssUi(box.left, box.top, box.right, box.bottom, color);
        {
            float delta = (GetWidth__17HUD_BoundingBox16(&box) - 4.0f) * D_L01_0025CD00 - D_L01_0025CD08.value;
            float low = -10.0f;
            float high = 10.0f;

            D_L01_0025CD08.value += *Clamp(&delta, &low, &high);
        }
        length = (int)D_L01_0025CD08.value + 2;
        HUD_DrawRectangleSimpleArea__FssssUi(box.right - length, box.top + 2, box.right - 2,
                                             box.bottom - 2, ModulateColor(D_L01_0025CD04 << 24 | 0xFFFFFF, 0x800000FF));
    }
}
