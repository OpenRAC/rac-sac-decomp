/* DopplegangerShot_Draw__FP4Moby -- 404 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the shot of the doppleganger as two rotating cards and emits an engine
 * ring every third frame.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct EngineRing_Config EngineRing_Config;

typedef struct ShotState {
    char pad_00[0xC8];
    float angles[2];                /* 0xC8 */
    char pad_D0[0xC];
    unsigned int nextRingFrame;     /* 0xDC */
} ShotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    ShotState *state;               /* 0x58 */
} Moby;

extern unsigned int g_frameCount;
extern unsigned int D_L19_003BB520[2];
extern const unsigned int D_L19_002BA928[2];
extern unsigned int D_L19_002776A8;
extern unsigned int D_L19_002776AC;
extern const EngineRing_Config D_L19_002BA930;

extern float floorf(float x);
extern int DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int texture, float width,
                                                           float height, unsigned int color, float angle, int blend);
extern void EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(unsigned int texture,
                                                                               const EngineRing_Config *config,
                                                                               const VEC3 *pos, MATRIX4 *matrix,
                                                                               Moby *moby, unsigned int flags,
                                                                               float time);

static __inline__ float WrapAngle(float angle)
{
    return angle - floorf(angle * 0.159154937f + 0.5f) * 6.28318548f;
}

void DopplegangerShot_Draw__FP4Moby(Moby *moby)
{
    ShotState *state = moby->state;
    unsigned int i;

    for (i = 0; i < 2; i++) {
        state->angles[i] += 0.1f;
        state->angles[i] = WrapAngle(state->angles[i]);
        DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&moby->pos, D_L19_003BB520[i], 0.15f, 0.15f,
                                                      D_L19_002BA928[i], state->angles[i], 10);
    }
    if (g_frameCount >= state->nextRingFrame) {
        EngineRing_Emit__FUiPC17EngineRing_ConfigPC4VEC3P7MATRIX4P4MobyUif(
            D_L19_002776A8, &D_L19_002BA930, &moby->pos, (MATRIX4 *)moby, moby, D_L19_002776AC, 0.0f);
        state->nextRingFrame = g_frameCount + 3;
    }
}
