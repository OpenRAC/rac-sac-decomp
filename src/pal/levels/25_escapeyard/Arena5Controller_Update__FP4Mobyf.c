/* Arena5Controller_Update__FP4Mobyf -- 1564 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a challenge of the escape yard arena: keeps the player out of the closed zone,
 * starts the challenge, sends the enemies of each wave out of random free spawners with
 * at most twelve in play, shows the kill counter and ends the challenge. The offset from
 * each free spawner to the player is stored but never read, and the number of spawned enemies
 * is counted up separately in both outcomes of a spawn, as in the retail code. The number of
 * free spawners is tested twice for each enemy, also as in the retail code.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct Trigger Trigger;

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
    unsigned int killGoals[8];              /* 0x40 */
    Moby *spawners[14];                     /* 0x60 */
    Moby *enemyList;                        /* 0x98 */
    char pad_9C[0x3C];
    Moby *buttons[6];                       /* 0xD8 */
    char pad_F0[8];
    Trigger *exclusionZone;                 /* 0xF8 */
} ControllerParams;

typedef struct ControllerState {
    int challenge;                          /* 0x00 */
    Moby *wave;                             /* 0x04 */
    int spawned;                            /* 0x08 */
    unsigned int kills;                     /* 0x0C */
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
extern unsigned char D_L25_00299780;

extern int rand(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void Arena_PreCalcXPForChallenge__FP4Moby(Moby *wave);
extern void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void ArenaWave_StartWave__FP4Moby(Moby *wave);
extern unsigned int func_L25_0C1FF8(Moby *wave);
extern Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *wave, unsigned int index, Moby *enemyList, Moby *spawner, void *data);
extern void Arena5Controller_Hazards__FP4MobyT0(Moby *self, Moby *hazards);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(Moby *trigger, int index, int (*condition)(Moby *));
extern int D_L25_000C1C08(Moby *self);
extern int D_L25_000C1DB0(Moby *self);
extern Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *enemyList, int ready);
extern void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *wave);
extern void Arena5Controller_UpdateEntryCam__Fv(void);
extern void Arena5AlertButton_Activate__FP4Moby(Moby *button);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const void *point);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z);
extern void PLAYER_SetPosition__FPC4VEC3(const void *position);
extern void HUDKILLCOUNTER_Refresh__FUiUiUiUc(unsigned int text, unsigned int kills, unsigned int goal, unsigned char time);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

/* The skill points that are tracked during a challenge. */
static __inline__ int IsTracked(const SkillPointTempData *data, int index)
{
    return (unsigned int)(data->status[index] - 1) < 0x3F;
}

static __inline__ void StartTracking(SkillPointTempData *data, int index)
{
    data->status[index] = 1;
    data->count[index] = 0;
}

static __inline__ void AwardSkillPoint(SkillPointTempData *data, int index, int bit)
{
    HUD_oneLiner__FPCcUi(0, 0x765);
    GLOBAL_SetFlagBit__FUiUcUc(0x1E, 0xFF, bit);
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

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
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

static __inline__ const unsigned int *GoalAt(const unsigned int *goals, int index)
{
    return &goals[index];
}

/* The kill counter of the challenges that have a goal. */
static __inline__ void ShowKills(const ControllerState *state, const unsigned int *killGoals)
{
    unsigned int goal = *GoalAt(killGoals, state->challenge);

    if (goal != 0)
        HUDKILLCOUNTER_Refresh__FUiUiUiUc(0x438, state->kills, goal, 75);
}

void Arena5Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    VEC4 pos;

    SetPoint(&pos, &g_pActivePlayer->pos);
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exclusionZone, &pos)) {
        TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->exclusionZone, &pos.x, &pos.z);
        PLAYER_SetPosition__FPC4VEC3(&pos);
    }
    Arena5Controller_UpdateEntryCam__Fv();
    if (IsTracked(&g_skillPointTempData, 1) && state->kills != 0)
        g_skillPointTempData.status[1] = 0x80;
    CheckCount(&g_skillPointTempData, 0, 40, 3);

    switch (self->mode) {
    case 3: {
        Moby **triggers = params->triggers;
        int challenge = self->phase;
        int i;

        state->challenge = challenge;
        state->wave = params->waves[challenge];
        Arena_PreCalcXPForChallenge__FP4Moby(state->wave);
        Arena_PreCalcRoundsForChallenge__FP4Moby(state->wave);
        Arena_ReCalcRoundsForChallenge__FP4Moby(state->wave);
        self->mode = 4;
        state->spawned = 0;
        ArenaWave_StartWave__FP4Moby(state->wave);
        Arena5Controller_Hazards__FP4MobyT0(self, ((WaveParams *)state->wave->params)->hazards);
        D_L25_00299780 = 0;
        if (*At(triggers, state->challenge) != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(*At(triggers, state->challenge), self);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 0, D_L25_000C1C08);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 1, D_L25_000C1DB0);
        }
        for (i = 0; i < 6; i++) {
            if (params->buttons[i] != 0)
                Arena5AlertButton_Activate__FP4Moby(params->buttons[i]);
        }
        if (state->challenge == 0 && !GLOBAL_GetFlagBit__FUiUc(0x1E, 4))
            StartTracking(&g_skillPointTempData, 1);
        if (!GLOBAL_GetFlagBit__FUiUc(0x1E, 3))
            StartTracking(&g_skillPointTempData, 0);
        state->kills = 0;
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
            wanted = func_L25_0C1FF8(state->wave);
            limit = first + 12;
            room = limit - alive;
            wanted = *Min(&room, &wanted);
            for (i = first; i < wanted; i++) {
                int k = RandomIndex(count);
                Moby *wave = state->wave;

                if (count != 0) {
                    if (ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, spawners[k], 0) != 0) {
                        count--;
                        spawners[k] = spawners[count];
                        state->spawned++;
                    } else {
                        state->spawned++;
                    }
                } else {
                    break;
                }
            }
            if (state->spawned == func_L25_0C1FF8(state->wave)) {
                state->spawned = 0;
                self->timer = 0.5f;
                self->mode = 5;
            }
            ShowKills(state, params->killGoals);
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
                Arena_ReCalcRoundsForChallenge__FP4Moby(wave);
                if (state->wave != 0) {
                    ArenaWave_StartWave__FP4Moby(state->wave);
                    Arena5Controller_Hazards__FP4MobyT0(self, ((WaveParams *)state->wave->params)->hazards);
                } else {
                    Arena5Controller_Hazards__FP4MobyT0(self, 0);
                }
            }
        }
        ShowKills(state, params->killGoals);
        break;
    case 10:
        CheckSurvived(&g_skillPointTempData, 1, 4);
    case 11:
        if (*At(params->triggers, state->challenge) != 0) {
            ArenaFailureTrigger_EndChallenge__FP4MobyT0(*At(params->triggers, state->challenge), self);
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
