/* Lvl07Camera_DrawEngines__FP4Moby -- 428 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the glow of the flying camera, moves its two light rays along with it, and now
 * and then lets each of its engines give off a ring. The result of the card call is not used.
 *
 * Adapted from rac-sac-decomp src/levels/21_shower/Arena4Camera_DrawEngines__FP4Moby.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct CameraState {
    char pad_000[0x138];
    VEC3 rayStart[2];               /* 0x138 */
    VEC3 rayEnd[2];                 /* 0x150 */
    char pad_168[0xC];
    unsigned int nextRingFrame;     /* 0x174 */
} CameraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraState *state;             /* 0x58 */
} Moby;

extern VEC3 D_L01_002ACD08[2];
extern struct {
    unsigned int id;
} D_L01_0026C4DC;
extern const char D_L01_002ACCD0[];
extern const VEC3 D_L01_002ACCF8;
extern struct {
    unsigned int id;
} g_Lvl07Camera_GlowMat;
extern unsigned int g_frameCount;

extern int rand(void);
extern int DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(const VEC3 *pos, unsigned int material, float width, float height,
    unsigned int color, int frame, float offset, int flag);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(unsigned int system, const void *config,
    const VEC3 *pos, MATRIX4 *m, Moby *moby, unsigned int color, float delay);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

/* A random number from lo to hi. */
static __inline__ int RandInt(int lo, int hi)
{
    return lo + rand() % (hi - lo + 1);
}

void Lvl07Camera_DrawEngines__FP4Moby(Moby *self)
{
    CameraState *state = self->state;
    unsigned int i;
    VEC3 glow;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&glow, &self->matrix, &D_L01_002ACCF8);
    DRAW_DeferDraw2DCard__FPC4VEC3UiffUiifb(&glow, g_Lvl07Camera_GlowMat.id, 0.5f, 0.5f, 0x993300FF, 0, 0.05f, 0);
    for (i = 0; i < 2; i++) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->rayStart[i], &self->matrix, &D_L01_002ACD08[i]);
        AddScaled(&state->rayEnd[i], &state->rayStart[i], (const VEC3 *)&self->matrix.row[2], -0.8f);
    }
    if (g_frameCount >= state->nextRingFrame) {
        for (i = 0; i < 2; i++)
            EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(D_L01_0026C4DC.id, D_L01_002ACCD0,
                &state->rayStart[i], &self->matrix, self, 0x88FF6600, 0.0f);
        state->nextRingFrame = g_frameCount + RandInt(4, 7);
    }
}
