/* DrawPlanetCursor__Fv -- 1280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the cursor around the selected planet of the galaxy map: four pieces, each at its own place on a
 * circle around the planet and turned with the running angle. Then moves the pieces one step along the circle.
 *
 * As in the retail code, each step counter is stored once after it is counted up and again, before anything
 * reads it, after its remainder by 60 is taken.
 */

typedef struct HUD_BoundingBox16 {
    short x0;
    short y0;
    short x1;
    short y1;
    short unk_08;
    short unk_0A;
    short unk_0C;
} HUD_BoundingBox16;

typedef struct CirclePoint {
    float x;
    float y;
} CirclePoint;

typedef struct tHUDCYCLEFX tHUDCYCLEFX;
extern unsigned int D_L01_002623A0;
extern unsigned int D_L01_002623A4;
extern unsigned int D_L01_002623A8;
extern unsigned int D_L01_002623AC;
extern int D_L01_00262388;
extern int D_L01_0025EF14;
extern HUD_BoundingBox16 D_L01_003A6548;
extern const CirclePoint D_L01_003A65B0[60];
extern tHUDCYCLEFX PAUSEMODE_G_CursorCycleFx;
extern int GetHeight__17HUD_BoundingBox16(const HUD_BoundingBox16 *box);
extern int GetCenterX__17HUD_BoundingBox16(const HUD_BoundingBox16 *box);
extern int GetCenterY__17HUD_BoundingBox16(const HUD_BoundingBox16 *box);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUD_SetColorTargetColor__FUi(unsigned int color);

extern void HUD_DrawWidget3d__FUiUciifffUif(unsigned int widget, unsigned char mode, int x, int y, float scaleX,
                                            float scaleY, float angle, unsigned int color, float depth);

static __inline__ float WrapAngle(float angle)
{
    float half = angle >= 0.0f ? 3.14159274f : -3.14159274f;
    float turns;

    angle += half;
    turns = angle / 6.28318548f;
    turns = (float)(int)turns;
    angle -= turns * 6.28318548f;
    return angle - half;
}

static __inline__ void DrawPiece(unsigned int widget, float x, float y, float radius, unsigned int step, float angle)
{
    HUD_DrawWidget3d__FUiUciifffUif(widget, 5, (int)(x + radius * D_L01_003A65B0[step].x),
                                    (int)(y + radius * D_L01_003A65B0[step].y), 1.0f, 1.0f, WrapAngle(angle),
                                    0xFFFFFFFF, 0.0f);
}

void DrawPlanetCursor__Fv(void)
{
    float turn = D_L01_002623A0 * 0.104719758f;
    int radius;
    int x;
    int y;

    if (D_L01_00262388 == 2)
        radius = GetHeight__17HUD_BoundingBox16(&D_L01_003A6548) + D_L01_0025EF14 * D_L01_0025EF14;
    else
        radius = (int)((float)GetHeight__17HUD_BoundingBox16(&D_L01_003A6548) + D_L01_003A65B0[D_L01_002623A0].x * 5.0f);
    x = GetCenterX__17HUD_BoundingBox16(&D_L01_003A6548);
    y = GetCenterY__17HUD_BoundingBox16(&D_L01_003A6548);
    HUD_SetColorTargetColor__FUi(HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&PAUSEMODE_G_CursorCycleFx));
    DrawPiece(0x23D, x, y, radius, D_L01_002623A0, -turn);
    DrawPiece(0x23E, x, y, radius, D_L01_002623A4, -turn);
    DrawPiece(0x23C, x, y, radius, D_L01_002623A8, -turn);
    DrawPiece(0x23B, x, y, radius, D_L01_002623AC, -turn);
    D_L01_002623A0++;
    D_L01_002623A4++;
    D_L01_002623A8++;
    D_L01_002623AC++;
    D_L01_002623A0 %= 60;
    D_L01_002623A4 %= 60;
    D_L01_002623A8 %= 60;
    D_L01_002623AC %= 60;
}
