/* ExplosiveBee_DrawTailEffects__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the tail of the explosive bee: extends its two ribbons while they are active
 * and draws two glow cards at the stinger, no brighter than the bee is visible.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct RIBBON_LinearGroup {
    char pad_00[0x1C];
} RIBBON_LinearGroup;

typedef struct BeeState {
    char pad_00[0x40];
    unsigned int glowColor1;        /* 0x40 */
    unsigned int glowColor2;        /* 0x44 */
    char pad_48[0x14];
    float glowSize;                 /* 0x5C */
    char pad_60[8];
    RIBBON_LinearGroup ribbon1;     /* 0x68 */
    RIBBON_LinearGroup ribbon2;     /* 0x84 */
    char pad_A0[0x10];
    int mode;                       /* 0xB0 */
    unsigned char ribbonsActive;    /* 0xB4 */
} BeeState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BeeState *state;                /* 0x58 */
    char pad_5C[0xF];
    unsigned char visible;          /* 0x6B */
} Moby;

extern char D_L03_002D1880[];
extern unsigned int g_explosiveBee_glowMat1;
extern unsigned int g_explosiveBee_glowMat2;
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(RIBBON_LinearGroup *ribbon, const VEC3 *pos, const VEC4 *side);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, int layer, float angle, int flag);

static __inline__ int IsInMode(const BeeState *state, int mode)
{
    return state->mode == mode;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ unsigned int LimitAlpha(const unsigned int *color, unsigned int limit)
{
    unsigned int alpha = ((const unsigned char *)color)[3];

    return (*color & 0xFFFFFF) | (*Min(&limit, &alpha) << 24);
}

void ExplosiveBee_DrawTailEffects__FP4Moby(Moby *self)
{
    BeeState *state = self->state;

    PROFILER_BeginBlock__FPCcUi(D_L03_002D1880, 1);
    if (state->ribbonsActive && !IsInMode(state, 4)) {
        ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbon1, &self->pos, &self->right);
        ExplosiveBee_EmitRibbonJoint__FP18RIBBON_LinearGroupPC4VEC3T1(&state->ribbon2, &self->pos, &self->forward);
    }
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&self->pos, g_explosiveBee_glowMat1, state->glowSize * 0.7f, state->glowSize * 0.7f, LimitAlpha(&state->glowColor1, self->visible), 10, 0.0f, 0);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&self->pos, g_explosiveBee_glowMat2, state->glowSize * 0.65f, state->glowSize * 0.65f, LimitAlpha(&state->glowColor2, self->visible), 10, 0.0f, 0);
    PROFILER_EndBlock__FPCc(D_L03_002D1880);
}
