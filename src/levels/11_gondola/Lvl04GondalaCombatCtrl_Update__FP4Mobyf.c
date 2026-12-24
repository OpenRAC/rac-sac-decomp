/* Lvl04GondalaCombatCtrl_Update__FP4Mobyf -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the waves of the gondola fight: starts a wave when the player arrives or the
 * last one is beaten, spawns its enemies while there is room, and remembers the
 * gondola the player stands on.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int classId;           /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x1];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct EnemySlot {
    Moby *enemy;                    /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyControllerState {
    EnemySlot slots[12];            /* 0x000 */
    char pad_180[0x8];
    unsigned int pendingCount;      /* 0x188 */
} EnemyControllerState;

typedef struct CombatParams {
    char pad_00[0x4];
    Moby *nextController;           /* 0x04 */
    const void *trigger;            /* 0x08 */
    char pad_0C[0x8];
    Moby *enemyController;          /* 0x14 */
    unsigned char waveCount;        /* 0x18 */
} CombatParams;

typedef struct CombatState {
    Moby *entryGondola;             /* 0x00 */
    Moby *playerGondola;            /* 0x04 */
    unsigned int wave;              /* 0x08 */
} CombatState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x1ED];
    unsigned char onMoby;           /* 0x229 */
    char pad_22A[0x2];
    Moby *groundMoby;               /* 0x22C */
    char pad_230[0x34];
    unsigned int flags;             /* 0x264 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void MOBY_DestroyMoby__FP4MobybN21(struct Moby *moby, int flag1, int flag2, int flag3);
extern unsigned int Lvl04GondalaCombatCtrl_GetWaveEnemyCount__FP4MobyUi(Moby *self, unsigned int wave);
extern void Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby(Moby *self);
extern void Lvl04GondalaCombatCtrl_StartWave__FP4Moby(Moby *self);

/* Counts the enemies that are alive or still waiting to be placed. */
static __inline__ unsigned int CountEnemies(const Moby *controller)
{
    const EnemyControllerState *state = controller->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].enemy != 0)
            count++;
    }
    return count + state->pendingCount;
}

void Lvl04GondalaCombatCtrl_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    CombatParams *params = self->params;
    CombatState *state = self->state;
    unsigned int enemyCount = CountEnemies(params->enemyController);
    unsigned int waveEnemies;
    PLAYER *player;
    Moby *ground;

    switch (self->mode) {
    case 0:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos))
            Lvl04GondalaCombatCtrl_StartWave__FP4Moby(self);
        break;
    case 2:
        waveEnemies = Lvl04GondalaCombatCtrl_GetWaveEnemyCount__FP4MobyUi(self, state->wave);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f && enemyCount + waveEnemies < 12 && state->playerGondola != 0) {
            Lvl04GondalaCombatCtrl_SpawnWaveStuff__FP4Moby(self);
            if (state->entryGondola != 0)
                self->mode = 3;
        }
        break;
    case 3:
        if (state->entryGondola->mode == 0) {
            if (state->wave < params->waveCount)
                Lvl04GondalaCombatCtrl_StartWave__FP4Moby(self);
            else
                self->mode = 4;
        }
        break;
    case 4:
        if (enemyCount == 0) {
            if (params->nextController != 0)
                Lvl04GondalaCombatCtrl_StartWave__FP4Moby(params->nextController);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return;
        }
        break;
    }

    player = g_pActivePlayer;
    ground = player->groundMoby;
    if (ground != 0 && (player->flags & 2) && player->onMoby && ground->type->classId == 0xA30B6DFC)
        state->playerGondola = ground;
}
