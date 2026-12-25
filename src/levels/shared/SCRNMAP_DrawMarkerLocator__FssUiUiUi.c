/* SCRNMAP_DrawMarkerLocator__FssUiUiUi -- 376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the player's arrow on the map at the given screen position, turned the
 * way the player faces (mirrored with the mirror cheat) and scaled with the zoom.
 * The three colour parameters are not used, and the y and w components of the
 * direction are copied but never read.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct tHUDCYCLEFX tHUDCYCLEFX;

extern VEC4 g_DirVector;
extern float g_ZoomFactor;
extern tHUDCYCLEFX D_L01_00263080;
extern unsigned short D_L01_002630E8;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern float atan2f(float y, float x);
extern unsigned int HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(tHUDCYCLEFX *fx);
extern void HUD_DrawIcon__FUissUsUsffUiUiUiUif(unsigned int icon, short x, short y, unsigned short w,
    unsigned short h, float scaleX, float scaleY, unsigned int color0, unsigned int color1,
    unsigned int color2, unsigned int color3, float angle);
extern void HUD_DisableScissoring__Fv(void);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Wraps an angle into the range from -pi to pi. */
static __inline__ float WrapAngle(float angle)
{
    float half = angle >= 0.0f ? 3.14159274f : -3.14159274f;
    float turns;

    angle += half;
    turns = angle / 6.28318548f;
    turns = (float)(int)turns * 6.28318548f;
    angle -= turns;
    return angle - half;
}

void SCRNMAP_DrawMarkerLocator__FssUiUiUi(short x, short y, unsigned int color0, unsigned int color1, unsigned int color2)
{
    VEC4 dir;
    float angle;
    float scale;
    unsigned int color;
    int mirrored = CHEAT_IsActive__FUi(3);

    CopyVec4(&dir, &g_DirVector);
    if (mirrored) {
        angle = atan2f(dir.z, -dir.x) + 1.57079637f;
    } else {
        angle = atan2f(dir.z, dir.x) + 1.57079637f;
    }
    scale = g_ZoomFactor * 0.5f;
    color = HUDFXCYCLE_GetCurrentColor__FP11tHUDCYCLEFX(&D_L01_00263080);
    HUD_DrawIcon__FUissUsUsffUiUiUiUif(0x26, x, y, D_L01_002630E8, D_L01_002630E8, scale, scale,
        color, color, color, color, WrapAngle(angle));
    HUD_DisableScissoring__Fv();
}
