/* Arena4Controller_Update__FP4Mobyf -- 1916 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a challenge of the shower arena: starts it with its hazards and failure conditions, sends the
 * enemies of each wave in with at most twelve in play, waits for the next wave, ends the challenge
 * and removes the enemies. Most enemies come out of a random free wave tube that is far enough from the
 * player. Two kinds come in elsewhere, and the first of them in the first challenge is shown by an
 * entry camera.
 *
 * As in the retail code, the difference between the player and a tube is stored and only its length
 * is used, and the number of spawned enemies is counted up when nothing was spawned as well.
 *
 * Two branches with one body: after an enemy that does not use the wave tubes, the count goes up in
 * both outcomes of the spawn. The compiler merges the two branches and removes the test. It only
 * shows in the result of the spawn, which is kept in a saved register, set to 0 when nothing was
 * spawned, and never read.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX4 {
    float m[4][4];
} MATRIX4;

typedef struct Moby Moby;

/* Identifiers of two kinds of enemies that do not come out of the wave tubes. */
#define ENEMY_AMOEBOID_SMALL 0xF1B2B8B2
#define ENEMY_LARGE 0xE58DCD01
#define FORM_ENTRANCE 0xEBDE9250

enum {
    MODE_START = 3,
    MODE_SPAWN,
    MODE_WAIT,
    MODE_CLEAR_6,
    MODE_CLEAR_7,
    MODE_CLEAR_8,
    MODE_WON = 10,
    MODE_END
};

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char count[4];                 /* 0x08 */
    unsigned char status[4];                /* 0x0C */
} SkillPointTempData;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct WaveParams {
    char pad_00[0x10];
    Moby *hazards;                          /* 0x10 */
    char pad_14[4];
    Moby *enemies[1];                       /* 0x18 */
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

typedef struct ControllerParams {
    Moby *waves[8];                         /* 0x00 */
    Moby *triggers[8];                      /* 0x20 */
    Moby *tubes[6];                         /* 0x40 */
    Moby *swarmTube;                        /* 0x58 */
    Moby *entrance;                         /* 0x5C */
    Moby *swarmCamera;                      /* 0x60 */
    Moby *entranceCamera;                   /* 0x64 */
    Moby *enemyList;                        /* 0x68 */
} ControllerParams;

typedef struct ControllerState {
    int challenge;                          /* 0x00 */
    Moby *wave;                             /* 0x04 */
    int spawned;                            /* 0x08 */
} ControllerState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[4];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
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
    char pad_3C[0x224];
    Moby *moby;                             /* 0x260 */
} PLAYER;

typedef struct tCALLBACKQUEUE_DATA tCALLBACKQUEUE_DATA;

extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;
extern tCALLBACKQUEUE_DATA HUD_CallbackQuePreRender;
extern unsigned char D_L21_0028D188;
extern unsigned char D_L21_0028D189;
extern unsigned char D_L21_0028D18A;
extern unsigned int D_L21_0028D190;
extern unsigned char D_L21_0028D19C;
extern unsigned int D_L21_0028D1A0;
extern unsigned int D_L21_0028D1A8;
extern unsigned char D_L21_0028D1AC;
extern unsigned int D_L21_0028D1BC;

extern int rand(void);
extern int CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(tCALLBACKQUEUE_DATA *queue, void (*callback)(void *), void *data);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern void Arena_PreCalcXPForChallenge__FP4Moby(Moby *wave);
extern void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void ArenaWave_StartWave__FP4Moby(Moby *wave);
extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *wave, unsigned int index, Moby *enemyList, Moby *spawner, void *data);
extern void Arena4WaveHazards_Activate__FP4Moby(Moby *hazards);
extern void Arena4WaveHazards_Deactivate__FP4Moby(Moby *hazards);
extern int Arena4WaveTube_IsReady__FP4Moby(Moby *tube);
extern void Arena4WaveTube_MakeUsed__FP4Moby(Moby *tube);
extern int Arena4SwarmTube_InUse__FP4Moby(Moby *tube);
extern void Arena4SwarmTube_Use__FP4Moby(Moby *tube);
extern int Arena4_EnemyIsToweled__FP4Moby(Moby *moby);
extern void Arena4_StartEntryCam__FP7MATRIX4fb(MATRIX4 *camera, float time, int shake);
extern void Arena4_UpdateEntryCam__Fv(void);
extern void Arena4_UpdateTexts__FPv(void *unused);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(Moby *trigger, int index, int (*condition)(Moby *));
extern int Arena4_HeatAndDamageArena__FP4Moby(Moby *self);
extern int Arena4_OnlyEnvironmentKillsCount__FP4Moby(Moby *self);
extern int Arena4_CoverYourShame__FP4Moby(Moby *self);
extern int Arena4_SinginInTheRain__FP4Moby(Moby *self);
extern Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *enemyList, int ready);
extern void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *wave);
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

static __inline__ void AwardSkillPoint(SkillPointTempData *data, int index, int bit)
{
    HUD_oneLiner__FPCcUi(0, 0x765);
    GLOBAL_SetFlagBit__FUiUcUc(0x1D, 0xFF, bit);
    data->status[index] = 0x40;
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

static __inline__ float LengthSquare(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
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

/* Each skill point of the arena belongs to one challenge: starts to track it when that challenge
 * begins and the point has not been won yet. */
static __inline__ void StartSkillPoint(const int *challenge, int wanted, int index, int bit)
{
    if (*challenge == wanted && !GLOBAL_GetFlagBit__FUiUc(0x1D, bit))
        StartTracking(&g_skillPointTempData, index);
}

static __inline__ int RandomIndex(int count)
{
    return count != 0 ? rand() % count : 0;
}

void Arena4Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;

    if (IsTracked(&g_skillPointTempData, 1) && !Arena4_EnemyIsToweled__FP4Moby(g_pActivePlayer->moby))
        g_skillPointTempData.status[1] = 0x80;
    if (self->mode >= MODE_START && self->mode <= MODE_WAIT) {
        CALLBACKQUEUE_Register__FP19tCALLBACKQUEUE_DATAPFPv_vPv(&HUD_CallbackQuePreRender, Arena4_UpdateTexts__FPv, 0);
        Arena4_UpdateEntryCam__Fv();
    }

    switch (self->mode) {
    case MODE_START: {
        int challenge;

        D_L21_0028D188 = 0;
        challenge = self->phase;
        state->challenge = challenge;
        state->wave = params->waves[challenge];
        Arena_PreCalcXPForChallenge__FP4Moby(state->wave);
        Arena_PreCalcRoundsForChallenge__FP4Moby(state->wave);
        Arena_ReCalcRoundsForChallenge__FP4Moby(state->wave);
        self->mode = MODE_SPAWN;
        state->spawned = 0;
        ArenaWave_StartWave__FP4Moby(state->wave);
        if (((WaveParams *)state->wave->params)->hazards != 0)
            Arena4WaveHazards_Activate__FP4Moby(((WaveParams *)state->wave->params)->hazards);
        if (*At(params->triggers, state->challenge) != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(*At(params->triggers, state->challenge), self);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(params->triggers, state->challenge), 0, Arena4_HeatAndDamageArena__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(params->triggers, state->challenge), 1, Arena4_OnlyEnvironmentKillsCount__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(params->triggers, state->challenge), 2, Arena4_CoverYourShame__FP4Moby);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(*At(params->triggers, state->challenge), 3, Arena4_SinginInTheRain__FP4Moby);
        }
        D_L21_0028D19C = 0;
        D_L21_0028D190 = 0;
        D_L21_0028D1A0 = 0;
        D_L21_0028D1A8 = 0;
        D_L21_0028D1AC = 0;
        D_L21_0028D1BC = 0;
        D_L21_0028D189 = 0;
        StartSkillPoint(&state->challenge, 0, 0, 3);
        StartSkillPoint(&state->challenge, 4, 1, 4);
        break;
    }
    case MODE_SPAWN: {
        unsigned int alive = CountEnemies(params->enemyList);

        if (alive < 12) {
            Moby *tubes[8];
            int count = 0;
            int j;
            int first, limit, i;
            unsigned int room, wanted;

            for (j = 0; j < 6; j++) {
                if (Arena4WaveTube_IsReady__FP4Moby(params->tubes[j])) {
                    VEC3 offset;

                    Subtract(&offset, &g_pActivePlayer->pos, &params->tubes[j]->pos);
                    if (LengthSquare(&offset) > 1000.0f) {
                        tubes[count++] = params->tubes[j];
                        Arena4WaveTube_MakeUsed__FP4Moby(params->tubes[j]);
                        if (alive + count >= 12)
                            break;
                    }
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
                Moby *enemy = ((WaveParams *)wave->params)->enemies[i];

                if (enemy->type->id == ENEMY_AMOEBOID_SMALL || enemy->type->id == ENEMY_LARGE) {
                    Moby *spawned = 0;

                    if (enemy->type->forms[enemy->form].id == FORM_ENTRANCE) {
                        spawned = ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, params->entrance, 0);
                        if (state->challenge == 0 && !D_L21_0028D18A)
                            Arena4_StartEntryCam__FP7MATRIX4fb((MATRIX4 *)params->entranceCamera, 150.0f, 1);
                        D_L21_0028D18A = 1;
                    } else if (!D_L21_0028D189) {
                        if (state->challenge == 0)
                            Arena4_StartEntryCam__FP7MATRIX4fb((MATRIX4 *)params->swarmCamera, 50.0f, 0);
                        D_L21_0028D189 = 1;
                    } else {
                        if (Arena4SwarmTube_InUse__FP4Moby(params->swarmTube))
                            break;
                        Arena4SwarmTube_Use__FP4Moby(params->swarmTube);
                        spawned = ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(state->wave, i, params->enemyList, params->swarmTube, 0);
                    }
                    if (spawned == 0) {
                        state->spawned++;
                        continue;
                    }
                    state->spawned++;
                } else {
                    if (count == 0)
                        break;
                    if (ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(wave, i, params->enemyList, tubes[k], 0) != 0) {
                        count--;
                        tubes[k] = tubes[count];
                    }
                    state->spawned++;
                }
            }
            if (state->spawned == ArenaWave_GetEnemyWaveCount__FP4Moby(state->wave)) {
                state->spawned = 0;
                self->timer = 5.0f;
                self->mode = MODE_WAIT;
            }
        }
        break;
    }
    case MODE_WAIT:
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            Moby *previous, *wave;

            self->timer = 0.0f;
            previous = state->wave;
            wave = Arena_UpdateWait__FP4MobyN20b(self, previous, params->enemyList, 1);
            state->wave = wave;
            if (previous != 0 && wave != previous) {
                Arena_ReCalcRoundsForChallenge__FP4Moby(wave);
                if (((WaveParams *)previous->params)->hazards != 0 && state->wave != previous) {
                    Arena4WaveHazards_Deactivate__FP4Moby(((WaveParams *)previous->params)->hazards);
                    if (state->wave != 0) {
                        if (((WaveParams *)state->wave->params)->hazards != 0)
                            Arena4WaveHazards_Activate__FP4Moby(((WaveParams *)state->wave->params)->hazards);
                        state->spawned = 0;
                    }
                }
            }
        }
        break;
    case MODE_WON:
        D_L21_0028D1AC = 0;
        CheckSurvived(&g_skillPointTempData, 0, 3);
        CheckSurvived(&g_skillPointTempData, 1, 4);
        /* fall through */
    case MODE_END:
        if (*At(params->triggers, state->challenge) != 0)
            ArenaFailureTrigger_EndChallenge__FP4MobyT0(*At(params->triggers, state->challenge), self);
        D_L21_0028D1AC = 0;
        break;
    case MODE_CLEAR_6:
    case MODE_CLEAR_7:
    case MODE_CLEAR_8: {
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
