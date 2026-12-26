/* Lvl04GondolaChaseCtrl_TypePostReset__FP8MobyType -- 748 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After a restart, puts every gondola chase back to the part the player had reached: hides the
 * platforms of the parts to come, destroys what belongs to the parts already played and moves the
 * player to the last platform. A chase that was finished is cleaned up and destroyed.
 *
 * As in the retail code, the two flags that hide the last platform are set one after the other, each with its own
 * read and store.
 *
 * The test in SetMode, whether the chase has a state and its old mode lies before the new one, is a reconstruction. Its
 * result is not read, so the compiler removes it. Its trace is the number 2: the retail code loads it once for the
 * comparison of the stage and once more just before it stores the mode, while without the test, or with only one of its
 * two conditions, the compiler keeps one 2 in a saved register for the whole loop.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct ChaseMoby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
    char pad_74[0xC];
} ChaseMoby;

typedef struct ChaseType {
    char pad_00[0xC];
    ChaseMoby *mobies;                      /* 0x0C */
    char pad_10[0x2C];
    int numMobies;                          /* 0x3C */
} ChaseType;

typedef struct GroupParams {
    ChaseMoby *mobys[1];                    /* 0x00, as many as the group's mode says */
} GroupParams;

typedef struct EmitterParams {
    char pad_00[0x25];
    unsigned char enabled;                  /* 0x25 */
} EmitterParams;

typedef struct ChaseParams {
    ChaseMoby *unk_00;                      /* 0x00 */
    ChaseMoby *henchmen;                    /* 0x04 */
    ChaseMoby *helicopter;                  /* 0x08 */
    ChaseMoby *targets;                     /* 0x0C */
    void *firstCurves[5];                   /* 0x10 */
    ChaseMoby *platform;                    /* 0x24 */
    void *lastCurves[2];                    /* 0x28 */
    ChaseMoby *chasers;                     /* 0x30 */
    ChaseMoby *exit;                        /* 0x34 */
    ChaseMoby *barrier;                     /* 0x38 */
    ChaseMoby *emitter_3C;                  /* 0x3C */
    ChaseMoby *emitter_40;                  /* 0x40 */
    int unk_44;                             /* 0x44 */
    ChaseMoby *platforms;                   /* 0x48 */
    const MATRIX4 *restart;                 /* 0x4C */
    ChaseMoby *emitter_50;                  /* 0x50 */
    void *trigger;                          /* 0x54 */
    ChaseMoby *lookTarget;                  /* 0x58 */
    ChaseMoby *carSpawner;                  /* 0x5C */
} ChaseParams;

typedef struct ChaseProgress {
    unsigned int gondolaCount;              /* 0x00 */
    int unk_04;                             /* 0x04 */
    int stage;                              /* 0x08 */
} ChaseProgress;

extern ChaseProgress D_L11_002852E0;
typedef struct PLAYER PLAYER;
extern PLAYER *g_pActivePlayer;
extern void SCRNMAP_EnableMapView__Fb(int enable);
extern void FlyingCarSpawner_Disable__FP4Moby(ChaseMoby *spawner);
extern void HellaCopter_Start__FP4Moby(ChaseMoby *self);
extern void MOBY_DestroyMoby__FP4MobybN21(ChaseMoby *moby, int flag1, int flag2, int flag3);
extern void PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(PLAYER *player, const MATRIX4 *matrix);
extern ChaseMoby *Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(ChaseMoby *self);

/* Hides all the platforms of a chase. */
static __inline__ void HidePlatforms(const ChaseParams *params)
{
    unsigned int count = params->platforms->mode;
    unsigned int i;

    for (i = 0; i < count; i++)
        ((GroupParams *)params->platforms->params)->mobys[i]->flags |= 0x30;
}

/* Moves a chase to another mode. Whether it has a state and that is a step forward is worked out and not read. */
static __inline__ void SetMode(ChaseMoby *moby, int mode)
{
    int advances = moby->state != 0 && moby->mode < mode;

    moby->mode = mode;
}

void Lvl04GondolaChaseCtrl_TypePostReset__FP8MobyType(ChaseType *type)
{
    unsigned int stage = D_L11_002852E0.stage;
    ChaseMoby *moby = type->mobies;
    ChaseMoby *end = moby + type->numMobies;

    for (; moby != end; moby++) {
        ChaseParams *params = moby->params;
        unsigned int i;
        unsigned int count;

        switch (stage) {
        case 0:
            SCRNMAP_EnableMapView__Fb(0);
            FlyingCarSpawner_Disable__FP4Moby(params->carSpawner);
            HidePlatforms(params);
            params->platform->flags |= 0x20;
            params->platform->flags |= 0x10;
            break;
        case 1:
            MOBY_DestroyMoby__FP4MobybN21(params->barrier, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->unk_00, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->henchmen, 1, 1, 1);
            ((EmitterParams *)params->emitter_3C->params)->enabled = 1;
            HellaCopter_Start__FP4Moby(params->helicopter);
            SCRNMAP_EnableMapView__Fb(0);
            FlyingCarSpawner_Disable__FP4Moby(params->carSpawner);
            HidePlatforms(params);
            SetMode(moby, 2);
            break;
        case 2:
            count = params->targets->mode;
            for (i = 0; i < count; i++)
                MOBY_DestroyMoby__FP4MobybN21(((GroupParams *)params->targets->params)->mobys[i], 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->barrier, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->emitter_3C, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->emitter_50, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->unk_00, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->henchmen, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(params->platform, 1, 1, 1);
            PLAYER_SetMatrix__FP6PLAYERPC7MATRIX4(g_pActivePlayer, params->restart);
            SCRNMAP_EnableMapView__Fb(0);
            FlyingCarSpawner_Disable__FP4Moby(params->carSpawner);
            SetMode(moby, 5);
            moby->timer = 5.0f;
            break;
        case 3:
            Lvl04GondolaChaseCtrl_CleanupAfterComplete__FP4Moby(moby);
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
            break;
        }
    }
}
