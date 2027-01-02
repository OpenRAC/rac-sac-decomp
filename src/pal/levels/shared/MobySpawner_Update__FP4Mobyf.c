/* MobySpawner_Update__FP4Mobyf -- 636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spawns copies of the template moby at a fixed interval while fewer than the
 * allowed number are alive, forgets the ones that are gone, and ends or changes
 * mode once the trigger moby is dead or enough have been spawned.
 */

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct MobySpawnerParams *params;       /* 0x54 */
    struct MobySpawnerState *state; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct MobySpawnerParams {
    Moby *source;                   /* 0x00 */
    float interval;                 /* 0x04 */
    char pad_08[0x4];
    Moby *trigger;                  /* 0x0C */
    int maxSpawned;                 /* 0x10 */
    int maxAlive;                   /* 0x14 */
    unsigned char waitForMobys;     /* 0x18 */
    unsigned char recreate;         /* 0x19 */
} MobySpawnerParams;

typedef struct MobySpawnerState {
    Moby *mobys[8];                 /* 0x00 */
    int numAlive;                   /* 0x20 */
    int numSpawned;                 /* 0x24 */
} MobySpawnerState;

extern int LEVEL_RecreateMobyFromBackup__FP4Moby(Moby *moby);
extern Moby *LEVEL_CloneMoby__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void ForgetDeadMobys(MobySpawnerState *state)
{
    unsigned int i;

    for (i = 0; i < 8; i++) {
        if (state->mobys[i] != 0 && !(state->mobys[i]->flags & 1)) {
            state->mobys[i] = 0;
            state->numAlive--;
        }
    }
}

static __inline__ Moby *SpawnMoby(MobySpawnerParams *params)
{
    Moby *source = params->source;
    Moby *moby = 0;

    if (params->recreate) {
        if (!(source->flags & 7) && LEVEL_RecreateMobyFromBackup__FP4Moby(source))
            moby = params->source;
    } else {
        moby = LEVEL_CloneMoby__FP4Moby(source);
    }
    return moby;
}

static __inline__ int IsInMode(Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ int IsTriggerDead(Moby *trigger)
{
    int dead = 0;

    if (trigger != 0) {
        if (!(trigger->flags & 7) || (trigger->type->id == 0x1338F3CE && IsInMode(trigger, 3)))
            dead = 1;
    }
    return dead;
}

void MobySpawner_Update__FP4Mobyf(Moby *moby, float dt)
{
    MobySpawnerParams *params = moby->params;
    MobySpawnerState *state = moby->state;

    if (moby->mode == 1) {
        ForgetDeadMobys(state);
        if (state->numAlive == 0)
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
        return;
    }

    moby->timer += 1.0f / 25.0f;
    if (moby->timer >= params->interval && (params->maxAlive < 0 || state->numAlive < params->maxAlive)) {
        Moby *spawned = SpawnMoby(params);

        if (spawned != 0) {
            if (params->maxAlive > 0) {
                unsigned int i;

                for (i = 0; i < 8; i++) {
                    if (state->mobys[i] == 0) {
                        state->mobys[i] = spawned;
                        break;
                    }
                }
            }
            state->numAlive++;
            state->numSpawned++;
            moby->timer = 0.0f;
        }
    }
    ForgetDeadMobys(state);

    if (IsTriggerDead(params->trigger) || (params->maxSpawned >= 0 && state->numSpawned >= params->maxSpawned)) {
        if (params->waitForMobys)
            moby->mode = 1;
        else
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
