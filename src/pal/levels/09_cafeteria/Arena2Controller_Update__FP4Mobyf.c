/* Arena2Controller_Update__FP4Mobyf -- 2180 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a challenge of the cafeteria arena: starts it, sends the enemies of
 * each wave out of the spawners and at random free points, turns on the swarm
 * tubes and the pours of acid that belong to the wave, waits for the next wave
 * and ends the challenge. An enemy of one type also starts the siphon of a free
 * cart, and a coloured siphon gives its colour to the enemy or to the acid. Two
 * skill points are tracked on the way.
 *
 * The retail code makes the number of pours a float and an integer again,
 * spawns a pour in the same way in both outcomes of the test for the sludge
 * round, and asks a second time whether a free point is left before it draws one
 * for a pour.
 *
 * One statement is reconstructed: the number of tubes that are still to open is
 * set to zero when the tubes are opened, and nobody reads it after that. The
 * compiler removes the store. Its trace is the copy that is taken before it: the
 * number of tubes stands in the first saved register of the function and the
 * hazards of the wave in the second. Without the store the two are exchanged.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX4 MATRIX4;
typedef struct Moby Moby;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count[4];                 /* 0x08 */
    unsigned char status[4];                /* 0x0C */
} SkillPointTempData;

typedef struct HazardParams {
    Moby *swarmerMold;                      /* 0x00 */
    unsigned int tubes;                     /* 0x04 */
    float tubeTime;                         /* 0x08 */
    unsigned int field_0C;                  /* 0x0C */
    unsigned int acids;                     /* 0x10 */
} HazardParams;

typedef struct WaveParams {
    char pad_00[0x10];
    Moby *hazards;                          /* 0x10 */
    int field_14;
    Moby *enemies[1];                       /* 0x18 */
} WaveParams;

typedef struct EnemySlot {
    Moby *moby;                             /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct Trigger {
    char pad_00[0x74];
    VEC3 field_74;                          /* 0x74 */
} Trigger;

typedef struct ControllerParams {
    Moby *waves[8];                         /* 0x00 */
    Moby *triggers[8];                      /* 0x20 */
    MATRIX4 *acidPoints[9];                 /* 0x40 */
    Moby *spawners[6];                      /* 0x64 */
    MATRIX4 *cartPoints[7];                 /* 0x7C */
    Moby *swarmSpawner;                     /* 0x98 */
    Moby *enemyList;                        /* 0x9C */
    Moby *waveSpawners[3];                  /* 0xA0 */
    Trigger *trigger_AC;                    /* 0xAC */
    Trigger *trigger_B0;                    /* 0xB0 */
} ControllerParams;

typedef struct ControllerState {
    int challenge;                          /* 0x00 */
    Moby *wave;                             /* 0x04 */
} ControllerState;

typedef struct AnimInfo {
    char pad_00[0x20];
    unsigned int name;                      /* 0x20 */
    char pad_24[0x10];
} AnimInfo;

typedef struct MobyType {
    int field_00;
    AnimInfo *anims;                        /* 0x04 */
    char pad_08[0x28];
    unsigned int name;                      /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char anim;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char color;                    /* 0x47 */
    char pad_48[0xC];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[8];
    float timer;                            /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x264];
    unsigned int flags;                     /* 0x264 */
} PLAYER;

typedef int (*ArenaCondition)(Moby *self);
typedef struct ArenaCartSiphonConfig { int field_00, field_04, field_08; } ArenaCartSiphonConfig;
extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;
extern unsigned char D_L09_00292BB0;
extern unsigned char D_L09_00292BB1;
extern const ArenaCartSiphonConfig D_L09_00292BB8[3];
extern const ArenaCartSiphonConfig D_L09_00292BE0;
extern const int D_L09_002D21E0[7];
extern int rand(void);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void Arena_PreCalcXPForChallenge__FP4Moby(Moby *wave);
extern void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *wave, unsigned int index, Moby *enemyList, Moby *spawner, void *data);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(Moby *trigger, int index, ArenaCondition condition);
extern int Arena2_PoisonRound__FP4Moby(Moby *self);
extern int Arena2_InfSpawner__FP4Moby(Moby *self);
extern int Arena2_Megasludge__FP4Moby(Moby *self);
extern int Arena2_Baconround__FP4Moby(Moby *self);
extern Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *enemyList, int ready);
extern void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *wave);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Arena2SwarmSpawner_SetSwarmerMold__FP4MobyT0(Moby *spawner, Moby *mold);
extern void Arena2SwarmSpawner_TurnOnTubes__FP4MobyUifUi(Moby *spawner, unsigned int count, float time, unsigned int field);
extern int Arena2SwarmSpawner_GetNumActiveTubes__FP4Moby(Moby *spawner);
extern void ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig(MATRIX4 *matrix, const ArenaCartSiphonConfig *config);
extern Moby *ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(const MATRIX4 *matrix, int color);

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
    GLOBAL_SetFlagBit__FUiUcUc(0x1A, 0xFF, bit);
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

static __inline__ Moby **At(Moby **list, int index)
{
    return &list[index];
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ EnemySlot *Slot(Moby *enemyList, int index)
{
    return &((EnemySlot *)enemyList->state)[index];
}

/* Starts the coloured siphon of a cart and gives back its colour. */
static __inline__ int SpawnSiphon(MATRIX4 *point, int cart)
{
    int color = D_L09_002D21E0[cart];

    ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig(point, &D_L09_00292BB8[color]);
    return color;
}

void Arena2Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    if (IsTracked(&g_skillPointTempData, 1) && (g_pActivePlayer->flags & 0x400000))
        g_skillPointTempData.status[1] = 0x80;
    CheckCount(&g_skillPointTempData, 0, 89, 1);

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
        D_L09_00292BB0 = 0;
        D_L09_00292BB1 = 0;
        if (*At(triggers, state->challenge) != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(*At(triggers, state->challenge), self);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 0, Arena2_PoisonRound__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 1, Arena2_InfSpawner__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 2, Arena2_Megasludge__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(triggers, state->challenge), 3, Arena2_Baconround__FP4Moby);
        }
        Set(&params->trigger_AC->field_74, 0.0f, 1000.0f, 0.0f);
        Set(&params->trigger_B0->field_74, 0.0f, 0.0f, 0.0f);
        if (state->challenge == 4 && !GLOBAL_GetFlagBit__FUiUc(0x1A, 2))
            StartTracking(&g_skillPointTempData, 1);
        if (state->challenge == 1 && !GLOBAL_GetFlagBit__FUiUc(0x1A, 1))
            StartTracking(&g_skillPointTempData, 0);
        break;
    }
    case 4: {
        MATRIX4 *points[9];
        unsigned char used[7];              /* the carts */
        int left = 9;
        unsigned int spawnerIndex;
        unsigned int count;
        unsigned int i;
        int j;
        Moby *hazards;

        {
            unsigned int k;

            for (k = 0; k < 9; k++)
                points[k] = params->acidPoints[k];
        }
        count = ArenaWave_GetEnemyWaveCount__FP4Moby(state->wave);
        if (count > 9)
            count = 9;
        for (j = 0; j < 7; j++)
            used[j] = 0;
        spawnerIndex = 0;
        for (i = 0; i < count; i++) {
            int pick = RandomIndex(left);
            Moby *wave = state->wave;

            /* Only this type of enemy uses a cart. */
            if (((WaveParams *)wave->params)->enemies[i]->type->name != 0xB8882785) {
                if (spawnerIndex < 6) {
                    if (ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, params->spawners[spawnerIndex], points[pick]) != 0)
                        spawnerIndex++;
                }
            } else {
                Moby *enemy = ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, params->spawners[spawnerIndex], points[pick]);

                if (enemy != 0) {
                    /* In this animation it takes the colour of the cart. */
                    if (enemy->type->anims[enemy->anim].name == 0x779CEDBC) {
                        int found = 0;
                        int k;

                        for (k = 4; k < 7; k++) {
                            if (used[k] == 0) {
                                used[k] = 1;
                                ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig(params->cartPoints[k], &D_L09_00292BB8[D_L09_002D21E0[k]]);
                                enemy->color = D_L09_002D21E0[k];
                                found = 1;
                                break;
                            }
                        }
                        if (!found)
                            enemy->color = RandomIndex(3);
                    } else {
                        int k;

                        for (k = 0; k < 4; k++) {
                            if (used[k] == 0) {
                                used[k] = 1;
                                ArenaCartSiphon_Spawn__FP7MATRIX4PC21ArenaCartSiphonConfig(params->cartPoints[k], &D_L09_00292BE0);
                                break;
                            }
                        }
                    }
                }
            }
            left--;
            points[pick] = points[left];
        }
        hazards = ((WaveParams *)state->wave->params)->hazards;
        if (hazards != 0) {
            /* The tubes that are still to open. */
            unsigned int closed = ((HazardParams *)hazards->params)->tubes;
            unsigned int pours;

            if (closed != 0 && ((HazardParams *)hazards->params)->swarmerMold != 0) {
                unsigned int tubes = closed;

                closed = 0;
                Arena2SwarmSpawner_SetSwarmerMold__FP4MobyT0(params->swarmSpawner, ((HazardParams *)hazards->params)->swarmerMold);
                Arena2SwarmSpawner_TurnOnTubes__FP4MobyUifUi(params->swarmSpawner, tubes, ((HazardParams *)hazards->params)->tubeTime, ((HazardParams *)hazards->params)->field_0C);
            }
            pours = (float)((HazardParams *)hazards->params)->acids;
            for (i = pours; i != 0 && left != 0; i--) {
                int found = 0;
                int color = 0;
                int k;
                int pick;

                for (k = 4; k < 7; k++) {
                    if (used[k] == 0) {
                        used[k] = 1;
                        color = SpawnSiphon(params->cartPoints[k], k);
                        found = 1;
                        break;
                    }
                }
                if (!found)
                    color = RandomIndex(3);
                pick = RandomIndex(left);
                if (D_L09_00292BB0)
                    ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(points[pick], color);
                else
                    ArenaSteamyAcid_SpawnAt__FPC7MATRIX422SteamyAcidColorConfigs(points[pick], color);
                left--;
                points[pick] = points[left];
            }
        }
        self->mode = 5;
        self->timer = 5.0f;
        break;
    }
    case 5:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            Moby *previous, *wave;
            int activeTubes;

            self->timer = 0.0f;
            activeTubes = Arena2SwarmSpawner_GetNumActiveTubes__FP4Moby(params->swarmSpawner);
            previous = state->wave;
            wave = Arena_UpdateWait__FP4MobyN20b(self, previous, params->enemyList, activeTubes == 0);
            state->wave = wave;
            if (previous != 0 && wave != previous && wave != 0)
                Arena_ReCalcRoundsForChallenge__FP4Moby(wave);
        }
        break;
    case 10:
        CheckSurvived(&g_skillPointTempData, 1, 2);
    case 11:
        if (*At(params->triggers, state->challenge) != 0)
            ArenaFailureTrigger_EndChallenge__FP4MobyT0(*At(params->triggers, state->challenge), self);
        break;
    case 6:
    case 7:
    case 8: {
        int i;

        for (i = 0; i < 12; i++) {
            Moby *enemy = Slot(params->enemyList, i)->moby;

            if (enemy != 0 && (enemy->flags & 1))
                MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
        }
        break;
    }
    }
    Arena_DefaultUpdateState__FP4MobyT0(self, state->wave);
}
