/* SanzHotSpotRender__Fv -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the queued hot spots, last one first: each volume goes into the stencil
 * buffer, then its color is blended over the marked pixels.
 */

typedef struct MATRIX43 {
    float m[4][3];
} MATRIX43;

typedef struct SanzHotSpot {
    int shape;                              /* 0x00: 0 cone, 1 cylinder */
    int segments;                           /* 0x04 */
    float radius;                           /* 0x08 */
    MATRIX43 matrix;                        /* 0x0C */
    unsigned int color;                     /* 0x3C */
    unsigned int unk_40;                    /* 0x40 */
    float unk_44;                           /* 0x44 */
    unsigned char unk_48;                   /* 0x48 */
    unsigned char cameraInside;             /* 0x49 */
    int blendMode;                          /* 0x4C */
} SanzHotSpot;

extern unsigned char s_sanzNumHotSpots;
extern SanzHotSpot s_sanzHotSpots[];

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct Color {
    unsigned char r, g, b, a;
} Color;

struct AglStencilShadows;

typedef struct StencilMethod {
    short delta;
    short index;
    void (*call)(void *self);
} StencilMethod;

typedef struct StencilBlendMethod {
    short delta;
    short index;
    void (*call)(void *self, int mode, const AVec4 *color);
} StencilBlendMethod;

typedef struct StencilVtbl {
    char pad_00[0x28];
    StencilMethod begin;                    /* 0x28 */
    char pad_30[0x10];
    StencilBlendMethod blend;               /* 0x40 */
    StencilMethod end;                      /* 0x48 */
} StencilVtbl;

typedef struct AglStencilShadows {
    char pad_00[0x48];
    StencilVtbl *vtable;                    /* 0x48 */
} AglStencilShadows;

extern AglStencilShadows _23AglStencilShadowMgrBase$s_mainStencilShadowObj;
extern void SetMode__17AglStencilShadows28AglPs2StencilShadowModeFlags(AglStencilShadows *self, int mode);
extern void ResetMode__17AglStencilShadows(AglStencilShadows *self);
extern void SanzHotSpotRenderVolumeCone__FP11SanzHotSpot(SanzHotSpot *spot);
extern void SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot(SanzHotSpot *spot);

static __inline__ void SetColor(Color *out, unsigned int color)
{
    out->r = color;
    out->g = color >> 8;
    out->b = color >> 16;
    out->a = color >> 24;
}

static __inline__ void ColorToVec4(AVec4 *out, const Color *color)
{
    out->x = color->r * (1.0f / 255.0f);
    out->y = color->g * (1.0f / 255.0f);
    out->z = color->b * (1.0f / 255.0f);
    out->w = color->a * (1.0f / 255.0f);
}

static __inline__ void Begin(AglStencilShadows *self)
{
    self->vtable->begin.call((char *)self + self->vtable->begin.delta);
}

static __inline__ void Blend(AglStencilShadows *self, int mode, const AVec4 *color)
{
    self->vtable->blend.call((char *)self + self->vtable->blend.delta, mode, color);
}

static __inline__ void End(AglStencilShadows *self)
{
    self->vtable->end.call((char *)self + self->vtable->end.delta);
}

void SanzHotSpotRender__Fv(void)
{
    if (s_sanzNumHotSpots != 0) {
        AglStencilShadows *stencil = &_23AglStencilShadowMgrBase$s_mainStencilShadowObj;
        unsigned char i = s_sanzNumHotSpots;

        while (--i != 0xFF) {
            SanzHotSpot *spot = &s_sanzHotSpots[i];
            Color color;
            AVec4 blendColor;

            if (spot->cameraInside)
                SetMode__17AglStencilShadows28AglPs2StencilShadowModeFlags(stencil, 3);
            else
                SetMode__17AglStencilShadows28AglPs2StencilShadowModeFlags(stencil, 2);
            Begin(stencil);
            if (spot->shape == 0)
                SanzHotSpotRenderVolumeCone__FP11SanzHotSpot(&s_sanzHotSpots[i]);
            else
                SanzHotSpotRenderVolumeCylinder__FP11SanzHotSpot(&s_sanzHotSpots[i]);
            SetColor(&color, spot->color);
            ColorToVec4(&blendColor, &color);
            switch (spot->blendMode) {
            case 0:
            default:
                Blend(stencil, 2, &blendColor);
                break;
            case 1:
                Blend(stencil, 1, &blendColor);
                break;
            }
            End(stencil);
            ResetMode__17AglStencilShadows(stencil);
        }
    }
}
