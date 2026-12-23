/* Thumper_Init__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the two moby links of a thumper, starts its life timer and adds
 * it to the enemy wave it is linked to.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;
} MobyLink;

typedef struct ThumperParams {
    MobyLink target; /* 0x00 */
    MobyLink wave;   /* 0x04 */
    float lifeTime;  /* 0x08 */
} ThumperParams;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char count; /* 0x68 */
} EnemyWaveState;

struct Moby {
    char pad_00[0x54];
    ThumperParams *params; /* 0x54 */
    void *state;           /* 0x58 */
    char pad_5C[0x14];
    float timer; /* 0x70 */
};

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, void (*callback)(Moby *));

int Thumper_Init__FP4Moby(Moby *self)
{
    ThumperParams *params = self->params;

    MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0);
    if (params->lifeTime != 0.0f) {
        self->timer = params->lifeTime;
    }
    if (MOBY_InitMobyLink__FP8MobyLinkb(&params->wave, 0)) {
        if (((EnemyWaveState *)params->wave.moby->state)->count < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(params->wave.moby, self, 0);
        }
    }
    return 1;
}
