/* HUDGENHEALTHBAR_Init__FUi -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up one 0x20-byte health bar element: clears it, measures the panel
 * bounds, positions the element's rectangle inside them, writes its colour
 * words, then resets its key value and terminates it.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_0B2FF0.c.
 */

typedef struct {
    char pad00[0x08];
    unsigned int w08;
    unsigned int w0C;
    char pad10[0x18 - 0x10];
    int w18;
    int w1C;
} HealthBarElem;

typedef struct {
    int w00;
    int w04;
    int w08;
    int w0C;
} HUD_BoundingBox;

typedef struct {
    short x;
    short y;
    short w;
    short h;
} Rect;

extern HealthBarElem HUDGENHEALTHBAR_g_Data[];
extern HUD_BoundingBox D_L01_003A2E98;

extern void *memset(void *, int, unsigned int);
extern int HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(int id, Rect *r, float f);
extern int GetWidth__17HUD_BoundingBox16(Rect *r);
extern int GetHeight__17HUD_BoundingBox16(Rect *r);
extern void ModifyMarginsByOffset__17HUD_BoundingBox16ss(HUD_BoundingBox *w, short x, short y);
extern void ConstrainTheseXY__17HUD_BoundingBox16PiT1(HUD_BoundingBox *w, int *a, int *b);
extern void HUDGENHEALTHBAR_SetKeyValue__FUif(int index, float f);
extern void HUDGENHEALTHBAR_Terminate__FUi(int index);

void HUDGENHEALTHBAR_Init__FUi(int index)
{
    Rect r;

    memset(&HUDGENHEALTHBAR_g_Data[index], 0, 0x20);
    HUD_GetBoundingBox__FUiP17HUD_BoundingBox16f(0x2C, &r, 0.0f);
    D_L01_003A2E98.w00 = 0;
    D_L01_003A2E98.w08 = 0x1E0;
    D_L01_003A2E98.w0C = 0x110;
    D_L01_003A2E98.w04 = 0;
    ModifyMarginsByOffset__17HUD_BoundingBox16ss(&D_L01_003A2E98,
        (short)-GetWidth__17HUD_BoundingBox16(&r),
        (short)-GetHeight__17HUD_BoundingBox16(&r));
    HUDGENHEALTHBAR_g_Data[index].w18 = 0xF0;
    HUDGENHEALTHBAR_g_Data[index].w1C = 0x88;
    ConstrainTheseXY__17HUD_BoundingBox16PiT1(&D_L01_003A2E98,
        &HUDGENHEALTHBAR_g_Data[index].w18, &HUDGENHEALTHBAR_g_Data[index].w1C);
    HUDGENHEALTHBAR_g_Data[index].w08 = 0xFFFFFFFFu;
    HUDGENHEALTHBAR_g_Data[index].w0C = 0xFFFBD22Du;
    HUDGENHEALTHBAR_SetKeyValue__FUif(index, 0.0f);
    HUDGENHEALTHBAR_Terminate__FUi(index);
}
