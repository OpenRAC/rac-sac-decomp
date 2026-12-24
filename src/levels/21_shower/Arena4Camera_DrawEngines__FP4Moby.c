/* Arena4Camera_DrawEngines__FP4Moby -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the two light rays of the flying camera along with it, and now and then lets each of
 * its engines give off a ring.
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
    char pad_000[0x11C];
    VEC3 rayStart[2];               /* 0x11C */
    VEC3 rayEnd[2];                 /* 0x134 */
    char pad_14C[0xC];
    unsigned int nextRingFrame;     /* 0x158 */
} CameraState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    CameraState *state;             /* 0x58 */
} Moby;

extern VEC3 D_L21_002CC130[2];
extern struct {
    unsigned int id;
} D_L21_0028D104;
extern const char D_L21_002CC108[];
extern unsigned int g_frameCount;

extern int rand(void);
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

void Arena4Camera_DrawEngines__FP4Moby(Moby *self)
{
    CameraState *state = self->state;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->rayStart[i], &self->matrix, &D_L21_002CC130[i]);
        AddScaled(&state->rayEnd[i], &state->rayStart[i], (const VEC3 *)&self->matrix.row[2], -0.8f);
    }
    if (g_frameCount >= state->nextRingFrame) {
        for (i = 0; i < 2; i++)
            EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(D_L21_0028D104.id, D_L21_002CC108,
                &state->rayStart[i], &self->matrix, self, 0x88FF6600, 0.0f);
        state->nextRingFrame = g_frameCount + RandInt(4, 7);
    }
}
