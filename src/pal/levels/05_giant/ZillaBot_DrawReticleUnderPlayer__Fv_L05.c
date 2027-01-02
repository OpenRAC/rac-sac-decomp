/* ZillaBot_DrawReticleUnderPlayer__Fv -- 324 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Draws the boss's targeting reticle on the ground under the player, pulsing its color
 * between two shades and locking on or off at the ends of each pulse.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby;

typedef struct Reticle {
    char pad_00[0x28];
} Reticle;

typedef struct ZillaBotState {
    char pad_00[0x20];
    Reticle reticle;                /* 0x020 */
    char pad_48[0xFC];
    float pulse;                    /* 0x144 */
    char pad_148[0x59];
    unsigned char pulseRising;      /* 0x1A1 */
} ZillaBotState;

typedef struct Moby {
    char pad_00[0x58];
    ZillaBotState *state;           /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_3C[0x224];
    struct Moby *moby;              /* 0x260 */
} PLAYER;

typedef struct ReticleConfig {
    char pad_00[0x10];
    unsigned int colors[4];         /* 0x10 */
} ReticleConfig;

extern Moby *D_L05_00203554;
extern ReticleConfig D_L05_00203570;
extern const VEC3 G_UpVector;
extern PLAYER *g_pActivePlayer;

extern void Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(Reticle *reticle, const VEC3 *pos, const VEC3 *normal,
                                                         float scale, unsigned int flags);
extern void Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(Reticle *reticle, int enabled, void *target, int type);
extern unsigned int MU_LerpColor__FUiUif(unsigned int from, unsigned int to, float t);

void ZillaBot_DrawReticleUnderPlayer__Fv(void)
{
    ZillaBotState *state = D_L05_00203554->state;
    unsigned int color;

    Reticle_RenderNormal__FP7ReticlePC4VEC3T1fUi(&state->reticle, &g_pActivePlayer->pos, &G_UpVector, 1.0f, 0);
    color = MU_LerpColor__FUiUif(0xCC0000FF, 0xCC00E1FF, state->pulse);
    state->pulse += state->pulseRising ? 1.0f / 25.0f : -1.0f / 25.0f;
    if (state->pulse > 1.0f) {
        state->pulse = 1.0f;
        state->pulseRising = !state->pulseRising;
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 1, g_pActivePlayer->moby, 1);
    } else if (state->pulse < 0.0f) {
        state->pulse = 0.0f;
        state->pulseRising = !state->pulseRising;
        Reticle_LockOn__FP7ReticlebPv17ReticleLockOnType(&state->reticle, 0, 0, 1);
    }
    D_L05_00203570.colors[0] = color;
    D_L05_00203570.colors[1] = color;
    D_L05_00203570.colors[2] = color;
    D_L05_00203570.colors[3] = color;
}
