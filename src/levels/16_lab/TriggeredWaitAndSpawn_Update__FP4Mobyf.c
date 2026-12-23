/* TriggeredWaitAndSpawn_Update__FP4Mobyf -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the player to enter the trigger, counts the delay down, then starts
 * the enemy wave and removes itself.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct WaitAndSpawnParams {
    const void *trigger;            /* 0x00 */
    int unk_04;                     /* 0x04 */
    Moby *wave;                     /* 0x08 */
} WaitAndSpawnParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void EnemyWave_Start__FP4Mobyb(Moby *wave, int restart);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void TriggeredWaitAndSpawn_Update__FP4Mobyf(Moby *self, float dt)
{
    WaitAndSpawnParams *params = self->params;

    if (self->phase == 0) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos))
            self->phase = 1;
    } else {
        self->timer -= dt;
        if (self->timer <= 0.0f) {
            EnemyWave_Start__FP4Mobyb(params->wave, 0);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    }
}
