/* Kingpin_DrawDistanceMeter__FPv -- 1520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the meter that shows how far the player is from the kingpin: a picture of the kingpin over
 * a vertical scale with a line for every metre, and a marker with the distance on it. The scale is
 * longer once the part with the guard is over. The marker turns orange, then red, when the player
 * falls behind, is red too when he is too near, and flashes at both ends.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

typedef struct AglTexture {
    char pad_00[0x34];
    unsigned short width;                   /* 0x34 */
    unsigned short height;                  /* 0x36 */
} AglTexture;

typedef struct HUD_BoundingBox16 {
    int left;                               /* 0x0 */
    int top;                                /* 0x4 */
    int right;                              /* 0x8 */
    int bottom;                             /* 0xC */
} HUD_BoundingBox16;

struct DrawObj;

extern PLAYER *g_pActivePlayer;
extern unsigned int g_frameCount;
/* The format of a whole number. */
extern const char D_L10_002AAD08[];

extern float sqrtf(float x);
extern int sprintf(char *text, const char *format, ...);
extern unsigned char Jack_IsGuardSegmentComplete__Fv(void);
extern AglTexture *GetTextureIDUseTxtName__14DrawObjManagerUi(unsigned int name);
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(AglTexture *texture, HUD_BoundingBox16 *box, unsigned int color);
extern struct DrawObj *HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(AglTexture *texture, short x0, short y0, short x1, short y1, unsigned short u0, unsigned short v0, unsigned short u1, unsigned short v1, unsigned int color);
extern struct DrawObj *HUD_DrawRectangleSimpleArea__FssssUi(short x0, short y0, short x1, short y1, unsigned int color);
extern void HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(HUD_BoundingBox16 *box, unsigned int color);
extern void HUD_FontSetColor__FUi(unsigned int color);
extern void HUD_FontPrintCenterScaled__FssPCcff(short x, short y, const char *text, float scaleX, float scaleY);

#define KINGPIN_ICON 0x064D1C98
#define MARKER_ARROW 0x9D20E1D5

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return Sqrt(dx * dx + dz * dz);
}

static __inline__ const float *Clamp(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

static __inline__ float Clamp01(float value)
{
    float low = 0.0f;
    float high = 1.0f;

    return *Clamp(&value, &low, &high);
}

static __inline__ unsigned int SetAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ void FillBox(const HUD_BoundingBox16 *box, unsigned int color)
{
    HUD_DrawRectangleSimpleArea__FssssUi(box->left, box->top, box->right, box->bottom, color);
}

void Kingpin_DrawDistanceMeter__FPv(void *data)
{
    Moby *self = data;
    float distance = DistanceXZ(&g_pActivePlayer->pos, &self->pos);
    float range = Jack_IsGuardSegmentComplete__Fv() ? 80.0f : 30.0f;
    float fraction = Clamp01((range - distance) / range);
    float inverse;
    HUD_BoundingBox16 icon;
    HUD_BoundingBox16 scale;
    HUD_BoundingBox16 mark;
    unsigned int color;
    unsigned int solidColor;
    unsigned int metre;
    int markY;
    int flash;

    icon.top = 50;
    icon.bottom = 90;
    icon.left = 430;
    icon.right = 470;
    HUD_DrawTextureSimpleArea__FP10AglTextureP17HUD_BoundingBox16Ui(GetTextureIDUseTxtName__14DrawObjManagerUi(KINGPIN_ICON), &icon, 0xFFFFFFFF);
    HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&icon, 0xFFFFFFFF);

    scale.left = 470;
    scale.right = 471;
    scale.top = icon.bottom + 10;
    scale.bottom = icon.bottom + 131;
    FillBox(&scale, 0xFFFFFFFF);

    inverse = 1.0f / range;
    HUD_FontSetColor__FUi(0xFFFFFFFF);
    for (metre = 0; metre <= (unsigned int)range; metre++) {
        float part = (range - metre) * inverse;
        int last = scale.bottom - 1;
        int y = (int)((last - scale.top) * part) + scale.top;

        mark.top = y;
        mark.bottom = y + 1;
        if (metre % 10 == 0) {
            char text[16];

            mark.left = 461;
            mark.right = 470;
            sprintf(text, D_L10_002AAD08, metre);
            HUD_FontPrintCenterScaled__FssPCcff(449, y + 4, text, 0.9f, 0.9f);
        } else {
            int length = (metre & 1) ? 5 : 7;

            mark.right = 470;
            mark.left = 470 - length;
        }
        FillBox(&mark, 0xFFFFFFFF);
    }

    markY = (int)((scale.bottom - scale.top) * fraction) + scale.top;
    color = 0xFFFFFFFF;
    if (fraction < 1.0f / 3.0f) {
        color = 0xFF00CCFF;
    }
    if (fraction < 1.0f / 6.0f || fraction > 0.8f) {
        color = 0xFF0000FF;
    }
    flash = 0;
    if (fraction < 1.0f / 12.0f || fraction > 0.8f) {
        flash = 1;
    }
    solidColor = color;
    if (flash && (g_frameCount & 1)) {
        color = SetAlpha(color, 0x66);
    }

    mark.top = markY - 1;
    mark.bottom = markY + 1;
    mark.left = 450;
    mark.right = 470;
    {
        unsigned short width = GetTextureIDUseTxtName__14DrawObjManagerUi(MARKER_ARROW)->width;
        unsigned short height = GetTextureIDUseTxtName__14DrawObjManagerUi(MARKER_ARROW)->height;
        unsigned short halfWidth = width / 2;

        HUD_DrawTextureSimpleArea__FP10AglTexturessssUsUsUsUsUi(GetTextureIDUseTxtName__14DrawObjManagerUi(MARKER_ARROW), 466, markY - 4, 474, markY + 4, 0, 0, halfWidth, height, solidColor);
    }
    FillBox(&mark, solidColor);
    {
        HUD_BoundingBox16 label;
        char text[16];
        unsigned int textColor;

        label.left = mark.left - 32;
        label.top = markY - 8;
        label.right = mark.left;
        label.bottom = markY + 8;
        FillBox(&label, SetAlpha(color, 0x55));
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&label, color);
        label.left--;
        label.right++;
        label.top--;
        label.bottom++;
        HUD_DrawRectangleOutline__FP17HUD_BoundingBox16Ui(&label, color);

        sprintf(text, D_L10_002AAD08, (unsigned int)distance);
        textColor = 0xFFFFFFFF;
        if (flash && (g_frameCount & 1)) {
            textColor = 0x66FFFFFF;
        }
        HUD_FontSetColor__FUi(textColor);
        HUD_FontPrintCenterScaled__FssPCcff(434, markY + 4, text, 0.9f, 0.9f);
    }
}
