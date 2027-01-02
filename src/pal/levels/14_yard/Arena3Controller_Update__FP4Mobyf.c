/* Arena3Controller_Update__FP4Mobyf -- 1344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a challenge of the yard arena: starts it, sends the enemies of each wave out of random free
 * spawners with at most twelve in play, waits for the next wave and ends the challenge. The offset from each free
 * spawner to the player is stored but never read, as in the retail code. The number of spawned enemies is counted up
 * in both outcomes of a spawn, as in the retail code.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count[4];                 /* 0x08 */
    unsigned char status[4];                /* 0x0C */
} SkillPointTempData;

typedef struct WaveParams {
    char pad_00[0x10];
    Moby *hazards;                          /* 0x10 */
} WaveParams;

typedef struct EnemySlot {
    Moby *moby;                             /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyListState {
    EnemySlot slots[12];                    /* 0x000 */
    char pad_180[8];
    int reserved;                           /* 0x188 */
} EnemyListState;

typedef struct SpawnerState {
    char pad_00[0x30];
    unsigned char busy;                     /* 0x30 */
} SpawnerState;

typedef struct ControllerParams {
    Moby *waves[8];                         /* 0x00 */
    Moby *triggers[8];                      /* 0x20 */
    Moby *spawners[14];                     /* 0x40 */
    Moby *enemyList;                        /* 0x78 */
} ControllerParams;

typedef struct ControllerState {
    int challenge;                          /* 0x00 */
    Moby *wave;                             /* 0x04 */
    int field_08;
    int spawned;                            /* 0x0C */
} ControllerState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
} PLAYER;

extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;

extern int rand(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void Arena_PreCalcXPForChallenge__FP4Moby(Moby *wave);
extern void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void ArenaWave_StartWave__FP4Moby(Moby *wave);
extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *wave, unsigned int index, Moby *enemyList, Moby *spawner, void *data);
extern void Arena3Controller_Hazards__FP4MobyT0(Moby *self, Moby *hazards);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(Moby *trigger, int index, int (*condition)(Moby *));
extern int Arena3_WeaponCycle__FP4Moby(Moby *self);
extern int Arena3_Treehouse__FP4Moby(Moby *self);
extern Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *enemyList, int ready);
extern void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *wave);
extern void CHEAT_FakeDeactivateWeaponSwitching__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* The skill points that are tracked during a challenge. */
static __inline__ int IsTracked(const SkillPointTempData *data, int index)
{
    return data->status[index] > 0 && data->status[index] < 0x40;
}

static __inline__ void StartTracking(SkillPointTempData *data, int index)
{
    data->status[index] = 1;
    data->count[index] = 0;
}

static __inline__ void FailSkillPoint(SkillPointTempData *data, int index)
{
    if (IsTracked(data, index) && data->count[index] != 0)
        data->status[index] = 0x80;
}

static __inline__ void AwardSkillPoint(SkillPointTempData *data, int index, int bit)
{
    HUD_oneLiner__FPCcUi(0, 0x765);
    GLOBAL_SetFlagBit__FUiUcUc(0x1B, 0xFF, bit);
    data->status[index] = 0x40;
}

static __inline__ void CheckCount(SkillPointTempData *data, int index, unsigned int limit, int bit)
{
    if (IsTracked(data, index) && data->count[index] >= limit)
        AwardSkillPoint(data, index, bit);
}

static __inline__ void CheckSurvived(SkillPointTempData *data, int index, int bit)
{
    if (IsTracked(data, index))
        AwardSkillPoint(data, index, bit);
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ const unsigned int *Min(const unsigned int *a, const unsigned int *b)
{
    return *a < *b ? a : b;
}

static __inline__ Moby **At(Moby **list, int index)
{
    return &list[index];
}

/* The enemies in play, with those that are held back. */
static __inline__ unsigned int CountEnemies(const Moby *enemyList)
{
    const EnemyListState *list = enemyList->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (list->slots[i].moby != 0)
            count++;
    }
    return count + list->reserved;
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

void Arena3Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    FailSkillPoint(&g_skillPointTempData, 1);
    CheckCount(&g_skillPointTempData, 0, 10, 2);

    switch (self->mode) {
    case 3: {
        Moby **triggers = params->triggers;
        int challenge = self->phase;

        state->challenge = challenge;
        state->wave = params->waves[challenge];
        Arena_PreCalcXPForChallenge__FP4Moby(state->wave);
        Arena_PreCalcRoundsForChallenge__FP4Moby(state->wave);
        Arena_ReCalcRoundsForChallenge__FP4Moby(state->wave);
        self->mode = 4;
        state->spawned = 0;
        ArenaWave_StartWave__FP4Moby(state->wave);
        Arena3Controller_Hazards__FP4MobyT0(self, ((WaveParams *)state->wave->params)->hazards);
        if (*At(triggers, state->challenge) != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(*At(triggers, state->challenge), self);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 0, Arena3_WeaponCycle__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 1, Arena3_Treehouse__FP4Moby);
        }
        if (state->challenge == 4 && !GLOBAL_GetFlagBit__FUiUc(0x1B, 3))
            StartTracking(&g_skillPointTempData, 1);
        if (!GLOBAL_GetFlagBit__FUiUc(0x1B, 2))
            StartTracking(&g_skillPointTempData, 0);
        break;
    }
    case 4: {
        unsigned int alive = CountEnemies(params->enemyList);

        if (alive < 12) {
            Moby *spawners[8];
            int count = 0;
            int j;
            int first, limit, i;
            unsigned int room, wanted;

            for (j = 0; j < 6; j++) {
                Moby *spawner = params->spawners[j];

                if (!((SpawnerState *)spawner->state)->busy) {
                    VEC3 offset;

                    Subtract(&offset, &g_pActivePlayer->pos, &spawner->pos);
                    spawners[count++] = params->spawners[j];
                    if (alive + count >= 12)
                        break;
                }
            }
            first = state->spawned;
            wanted = ArenaWave_GetEnemyWaveCount__FP4Moby(state->wave);
            limit = first + 12;
            room = limit - alive;
            wanted = *Min(&room, &wanted);
            for (i = first; i < wanted; i++) {
                int k = RandomIndex(count);
                Moby *wave = state->wave;

                if (count == 0)
                    break;
                if (ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, spawners[k], 0) == 0) {
                    state->spawned++;
                    continue;
                }
                count--;
                spawners[k] = spawners[count];
                state->spawned++;
            }
            if (state->spawned == ArenaWave_GetEnemyWaveCount__FP4Moby(state->wave)) {
                state->spawned = 0;
                self->timer = 1.0f;
                self->mode = 5;
            }
        }
        break;
    }
    case 5:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            Moby *previous, *wave;

            self->timer = 0.0f;
            previous = state->wave;
            wave = Arena_UpdateWait__FP4MobyN20b(self, previous, params->enemyList, 1);
            state->wave = wave;
            if (previous != 0 && wave != previous) {
                state->spawned = 0;
                if (wave != 0) {
                    ArenaWave_StartWave__FP4Moby(wave);
                    Arena_ReCalcRoundsForChallenge__FP4Moby(state->wave);
                    Arena3Controller_Hazards__FP4MobyT0(self, ((WaveParams *)state->wave->params)->hazards);
                } else {
                    Arena3Controller_Hazards__FP4MobyT0(self, 0);
                }
            }
        }
        break;
    case 10:
        CheckSurvived(&g_skillPointTempData, 1, 3);
    case 11:
        if (*At(params->triggers, state->challenge) != 0) {
            ArenaFailureTrigger_EndChallenge__FP4MobyT0(*At(params->triggers, state->challenge), self);
            CHEAT_FakeDeactivateWeaponSwitching__Fv();
        }
        break;
    case 6:
    case 7:
    case 8: {
        int i;

        for (i = 0; i < 12; i++) {
            Moby *enemy = ((EnemyListState *)params->enemyList->state)->slots[i].moby;

            if (enemy != 0 && (enemy->flags & 1))
                MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
        }
        break;
    }
    }
    Arena_DefaultUpdateState__FP4MobyT0(self, state->wave);
}
