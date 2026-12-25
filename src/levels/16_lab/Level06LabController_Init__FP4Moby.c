/* Level06LabController_Init__FP4Moby -- 580 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the lab controller up: creates the spawner templates of its enemies, removes
 * the mobys they were made from, starts the amoeboid wave without its intro when the
 * movie has been seen, and chooses the first phase.
 */

typedef struct Moby Moby;

typedef struct LabControllerParams {
    char pad_00[0x38];
    Moby *mobys_38[2];              /* 0x38 */
    Moby *mobys_40[7];              /* 0x40 */
    char pad_5C[0x54];
    Moby *amoeboid;                 /* 0xB0 */
    Moby *smallAmoeboids[2];        /* 0xB4 */
    Moby *wave;                     /* 0xBC */
} LabControllerParams;

typedef struct LabControllerState {
    unsigned int spawners_00[2];    /* 0x00 */
    unsigned int spawners_08[7];    /* 0x08 */
    char pad_24[4];
    Moby *enemy;                    /* 0x28 */
    unsigned char movieB;           /* 0x2C */
    unsigned char camera;           /* 0x2D */
} LabControllerState;

struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
};

typedef struct AmoeboidParams {
    char pad_00[0x58];
    int intro;                      /* 0x58 */
} AmoeboidParams;

extern unsigned char g_moby_firstInit;
extern int G_levelId;
extern Moby *D_L16_00276D58;

extern unsigned int GLOBAL_GetFlagBitU16__FUiUc(unsigned int flag, unsigned char bit);
extern unsigned int Spawner_CreateTemplate__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_DestroyMobyCompletely__FP4Mobyb(Moby *moby, int flag);
extern void Amoeboid_RemoveIntro__FP4Moby(Moby *moby);
extern void AmoeboidSmall_RemoveIntro__FP4Moby(Moby *moby);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int flag);

static __inline__ int GetWorld(int level)
{
    if (level)
        return (level - 1) / 3 + 1;
    return 0;
}

/* Tells whether a movie of a level's world has been seen. */
static __inline__ unsigned int IsMovieSeen(int level, int movie)
{
    return GLOBAL_GetFlagBitU16__FUiUc((GetWorld(level) - 1) * 2, movie);
}

int Level06LabController_Init__FP4Moby(Moby *self)
{
    LabControllerParams *params = self->params;
    LabControllerState *state = self->state;

    if (g_moby_firstInit) {
        unsigned int i;

        state->movieB = !IsMovieSeen(G_levelId, 1);
        for (i = 0; i < 2; i++)
            state->spawners_00[i] = Spawner_CreateTemplate__FP4Moby(params->mobys_38[i]);
        for (i = 0; i < 7; i++)
            state->spawners_08[i] = Spawner_CreateTemplate__FP4Moby(params->mobys_40[i]);
    }
    {
        unsigned int i;

        for (i = 0; i < 2; i++) {
            if (params->mobys_38[i] != 0)
                MOBY_DestroyMoby__FP4MobybN21(params->mobys_38[i], 0, 0, 1);
        }
        for (i = 0; i < 7; i++) {
            if (params->mobys_40[i] != 0)
                MOBY_DestroyMobyCompletely__FP4Mobyb(params->mobys_40[i], 1);
        }
    }
    if (!state->movieB) {
        if (((AmoeboidParams *)params->amoeboid->params)->intro != 0) {
            Amoeboid_RemoveIntro__FP4Moby(params->amoeboid);
            AmoeboidSmall_RemoveIntro__FP4Moby(params->smallAmoeboids[0]);
            AmoeboidSmall_RemoveIntro__FP4Moby(params->smallAmoeboids[1]);
        }
        EnemyWave_Start__FP4Mobyb(params->wave, 0);
    }
    state->enemy = 0;
    state->camera = 0;
    if (g_moby_firstInit && !IsMovieSeen(G_levelId, 0))
        self->phase = 0;
    else
        self->phase = 1;
    D_L16_00276D58 = self;
    return 1;
}
