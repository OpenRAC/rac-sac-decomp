/* EnemyWave_Update__FP4Mobyf -- 1056 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs a wave of enemies: waits until its trigger, the earlier wave and the number of
 * enemies still alive allow it to start, counts down its delay, lets the enemies in one
 * at a time in a random order, and removes itself when all of them are gone. The retail code
 * also tests the controller again and counts its enemies again for the second limit.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Trigger Trigger;

typedef struct EnemyWaveContent {
    struct Moby *enemies[12];               /* 0x00 */
    void *callbacks[12];                    /* 0x30 */
    int spawned;                            /* 0x60 */
    int done;                               /* 0x64 */
    unsigned char numEnemies;               /* 0x68 */
    char pad_69;
    unsigned char armed;                    /* 0x6A */
    unsigned char numSpawned;               /* 0x6B */
} EnemyWaveContent;

typedef struct EnemyWaveConfig {
    struct Moby *previousWave;              /* 0x00 */
    const Trigger *trigger;                 /* 0x04 */
    struct Moby *guard;                     /* 0x08 */
    float delay;                            /* 0x0C */
    float interval;                         /* 0x10 */
    struct Moby *controller;                /* 0x14 */
    unsigned char previousMode;             /* 0x18 */
    unsigned char waitForDeath;             /* 0x19 */
    unsigned char maxTotal;                 /* 0x1A */
    unsigned char maxAlive;                 /* 0x1B */
} EnemyWaveConfig;

typedef struct EnemySlot {
    struct Moby *enemy;                     /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct EnemyControllerContent {
    EnemySlot slots[12];                    /* 0x000 */
    char pad_180[8];
    int numPending;                         /* 0x188 */
} EnemyControllerContent;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    EnemyWaveConfig *config;                /* 0x54 */
    void *state;                            /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

extern int rand(void);
extern void GAMETARGET_GetTargetPos__FP4VEC3(VEC3 *out);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *pos);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void EnemyWave_Start__FP4Mobyb(Moby *self, int now);
extern void EnemyWave_ActualStart__FP4Moby(Moby *self);
extern void EnemyWave_RandomStart__FP4Moby(Moby *self);
extern void EnemyWave_Spawn__FP16EnemyWaveContentUi(EnemyWaveContent *self, unsigned int index);

static __inline__ int IsTiny(float x)
{
    return __builtin_fabsf(x) <= 1.0e-05f;
}

static __inline__ float Rand(float max)
{
    return max * ((float)rand() * (1.0f / 2147483648.0f));
}

/* Counts the enemies a controller has under its control. */
static __inline__ unsigned int CountEnemies(const EnemyControllerContent *content)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (content->slots[i].enemy != 0)
            count++;
    }
    return count;
}

static __inline__ int CountAll(const EnemyControllerContent *content)
{
    return CountEnemies(content) + content->numPending;
}

void EnemyWave_Update__FP4Mobyf(Moby *self, float dt)
{
    EnemyWaveConfig *config = self->config;
    EnemyWaveContent *wave = self->state;

    switch (self->mode) {
    case 0: {
        VEC3 targetPos;
        Moby *controller;

        if (wave->numEnemies == 0) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            break;
        }
        if (config->previousWave != 0) {
            if ((config->previousWave->flags & 7) != 1)
                config->previousWave = 0;
            else if (config->previousWave->mode == config->previousMode)
                config->previousWave = 0;
        }
        if (!wave->armed) {
            if (config->waitForDeath)
                wave->armed = (config->guard->flags & 6) != 0;
            else
                wave->armed = config->guard->mode == 3;
        }
        GAMETARGET_GetTargetPos__FP4VEC3(&targetPos);
        controller = config->controller;
        if (config->previousWave != 0)
            break;
        if (config->trigger != 0 && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(config->trigger, &targetPos))
            break;
        if (!wave->armed)
            break;
        if (controller != 0) {
            if (CountAll(controller->state) + wave->numEnemies > config->maxTotal)
                break;
        }
        if (controller != 0) {
            if (CountEnemies(controller->state) > config->maxAlive)
                break;
        }
        EnemyWave_Start__FP4Mobyb(self, 0);
        break;
    }
    case 1:
        config->delay -= 1.0f / 25.0f;
        if (config->delay <= 0.0f) {
            if ((unsigned char)IsTiny(config->interval)) {
                EnemyWave_ActualStart__FP4Moby(self);
                if (config->controller != 0)
                    ((EnemyControllerContent *)config->controller->state)->numPending -= wave->numEnemies;
            } else {
                EnemyWave_RandomStart__FP4Moby(self);
            }
        }
        break;
    case 2:
        config->delay -= dt;
        if (config->delay <= 0.0f) {
            int pick = rand() % (wave->numEnemies - wave->numSpawned);
            unsigned int i;
            int bit = 1;

            for (i = 0; i < wave->numEnemies; i++) {
                if ((bit & wave->spawned) == 0) {
                    if (pick != 0) {
                        pick--;
                    } else {
                        EnemyWave_Spawn__FP16EnemyWaveContentUi(wave, i);
                        if (config->controller != 0)
                            ((EnemyControllerContent *)config->controller->state)->numPending--;
                        wave->spawned |= bit;
                        wave->numSpawned++;
                        if (wave->numSpawned == wave->numEnemies)
                            self->mode = 3;
                        config->delay = Rand(config->interval);
                        break;
                    }
                }
                bit <<= 1;
            }
        }
    case 3: {
        unsigned char i;

        for (i = 0; i < wave->numEnemies; i++) {
            if (wave->enemies[i]->flags & 6)
                wave->done |= 1 << i;
        }
        if (wave->done == (unsigned char)((1 << wave->numEnemies) - 1))
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
    }
    case 4:
        if (wave->numEnemies == 0)
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
