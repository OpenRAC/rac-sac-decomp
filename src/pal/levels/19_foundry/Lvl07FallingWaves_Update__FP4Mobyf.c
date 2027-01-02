/* Lvl07FallingWaves_Update__FP4Mobyf -- 404 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Waits for the player to enter the trigger, then drops the waves one after
 * another: the next wave falls when few enough enemies are left and the delay
 * has run out. Modes 0 and 3 both destroy the moby, each with its own call, as
 * in the retail code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby Moby;

typedef struct SpawnSlot {
    int active;                 /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct FallingWavesParams {
    Moby *waves[8];             /* 0x00 */
    unsigned int maxAlive[8];   /* 0x20 */
    Moby *spawner;              /* 0x40 */
    void *trigger;              /* 0x44 */
} FallingWavesParams;

typedef struct FallingWavesState {
    float delay;                /* 0x00 */
    unsigned int numWaves;      /* 0x04 */
    unsigned int wave;          /* 0x08 */
} FallingWavesState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void Lvl07FallWave_TheyAllFallDown__FP4Moby(Moby *moby);

static __inline__ unsigned int CountActive(const SpawnSlot *slots)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].active) {
            count++;
        }
    }
    return count;
}

void Lvl07FallingWaves_Update__FP4Mobyf(Moby *self, float dt)
{
    FallingWavesParams *params = self->params;
    FallingWavesState *state = self->state;

    switch (self->mode) {
    case 0:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    case 1:
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            self->mode = 2;
        }
        break;
    case 2:
        if (CountActive(params->spawner->state) <= params->maxAlive[state->wave] && state->delay <= 0.0f) {
            state->wave++;
            if (state->wave < state->numWaves) {
                Lvl07FallWave_TheyAllFallDown__FP4Moby(params->waves[state->wave]);
                state->delay = 0.5f * 25.0f;
            } else {
                self->mode = 3;
            }
        } else if (state->delay > 0.0f) {
            state->delay -= 1.0f;
        }
        break;
    case 3:
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    }
}
