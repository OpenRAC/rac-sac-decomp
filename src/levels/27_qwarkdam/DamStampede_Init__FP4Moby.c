/* DamStampede_Init__FP4Moby -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the stampede in its enemy wave, or starts it at once without one, resolves
 * its curves and links and clears its timers and sound. Without a wave, or with a
 * full one, it reports failure. The retail code also tests the start function for
 * null, although it is always given.
 */

typedef struct Moby Moby;

typedef struct MobyLink {
    Moby *moby;                     /* 0x00 */
} MobyLink;

typedef struct CurveLink {
    int curve;                      /* 0x00 */
} CurveLink;

typedef struct StampedeParams {
    MobyLink wave;                  /* 0x00 */
    float duration;                 /* 0x04 */
    float spawnPeriod;              /* 0x08 */
    CurveLink endCurve;             /* 0x0C */
    CurveLink highCurve;            /* 0x10 */
    CurveLink lowCurve;             /* 0x14 */
    MobyLink link_18;               /* 0x18 */
} StampedeParams;

typedef struct StampedeState {
    float spawnTimer;               /* 0x00 */
    float curveTimer;               /* 0x04 */
    unsigned int sound;             /* 0x08 */
} StampedeState;

typedef struct EnemyWaveState {
    char pad_00[0x68];
    unsigned char numEnemies;       /* 0x68 */
} EnemyWaveState;

struct Moby {
    char pad_00[0x54];
    StampedeParams *params;         /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef void (*BeginFn)(Moby *moby);

typedef struct SoundHandle {
    unsigned int id;                /* 0x00 */
} SoundHandle;

extern SoundHandle G_invalidSoundHandle;
extern int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allowMissing);
extern int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern void EnemyWave_Add__FP4MobyT0PFP4Moby_v(Moby *wave, Moby *enemy, BeginFn begin);
extern void DamStampede_Begin__FP4Moby(Moby *self);

/* Lets a wave start the enemy when there is one, and starts it at once otherwise. */
static __inline__ unsigned char JoinWave(MobyLink *link, Moby *enemy, BeginFn begin)
{
    if (MOBY_InitMobyLink__FP8MobyLinkb(link, 0)) {
        EnemyWaveState *wave = link->moby->state;

        if (wave->numEnemies < 12) {
            EnemyWave_Add__FP4MobyT0PFP4Moby_v(link->moby, enemy, begin);
            return 1;
        }
    } else if (begin != 0) {
        begin(enemy);
    }
    return 0;
}

int DamStampede_Init__FP4Moby(Moby *self)
{
    StampedeParams *params = self->params;
    StampedeState *state = self->state;

    if (!JoinWave(&params->wave, self, DamStampede_Begin__FP4Moby)) {
        return 0;
    }
    if (!MOBY_InitCurveLink__FP9CurveLink(&params->endCurve)) {
        return 0;
    }
    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->link_18, 0)) {
        return 0;
    }
    if (!MOBY_InitCurveLink__FP9CurveLink(&params->highCurve)) {
        return 0;
    }
    if (!MOBY_InitCurveLink__FP9CurveLink(&params->lowCurve)) {
        return 0;
    }
    state->spawnTimer = 0.0f;
    state->curveTimer = 0.0f;
    state->sound = G_invalidSoundHandle.id;
    params->spawnPeriod = 1.0f / params->spawnPeriod * 0.6f;
    return 1;
}
