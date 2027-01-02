/* PiggyNormal_Update__FP4Mobyf -- 428 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the state machine of the piggy at its normal size, shrinking it again afterwards when it is a big one, and lets the piggy die in sparkles when its life time is over.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct ArenaStateMachine {
    char pad_00[0x14];
} ArenaStateMachine;

typedef struct PiggyState {
    char pad_00[0x6C];
    int unk_6C;                     /* 0x6C */
    char pad_70[2];
    unsigned char big;              /* 0x72 */
    char pad_73[1];
    ArenaStateMachine machine;      /* 0x74 */
} PiggyState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    PiggyState *state;              /* 0x58 */
    char pad_5C[0x14];
    float lifeTime;                 /* 0x70 */
} Moby;

typedef struct DeathSparklesParams DeathSparklesParams;
typedef struct DeathSparklesGhostParams DeathSparklesGhostParams;

extern const DeathSparklesParams G_dsDefaultParams;
extern const DeathSparklesGhostParams G_dsDefaultGhostParams;

extern void DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(Moby *moby, const DeathSparklesParams *params, const DeathSparklesGhostParams *ghostParams);
extern void Update__17ArenaStateMachinef(void *machine, float dt);

static __inline__ void ScaleVector(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ScaleMoby(Moby *moby, float scale)
{
    ScaleVector(&moby->right, scale);
    ScaleVector(&moby->up, scale);
    ScaleVector(&moby->forward, scale);
}

void PiggyNormal_Update__FP4Mobyf(Moby *moby, float dt)
{
    PiggyState *state = moby->state;

    if (state->big) {
        ScaleMoby(moby, 1.0f / 1.5f);
    }
    moby->lifeTime -= 1.0f / 25.0f;
    if (moby->lifeTime <= 0.0f && moby->mode != 2) {
        moby->mode = 2;
        if (state->unk_6C == 0) {
            DeathSparkles_Spawn__FP4MobyPC19DeathSparklesParamsPC24DeathSparklesGhostParams(moby, &G_dsDefaultParams, &G_dsDefaultGhostParams);
        }
    }
    Update__17ArenaStateMachinef(&state->machine, dt);
    if (state->big) {
        ScaleMoby(moby, 1.5f);
    }
}
