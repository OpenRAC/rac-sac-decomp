/* Arena_UpdateWait__FP4MobyN20b -- 408 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the wait between two waves: starts the next wave once few enough enemies are
 * left or its timer runs out, ends the fight when none are, and otherwise reminds the
 * player now and then. Returns the wave to go on with.
 */

typedef struct Moby {
    char pad_00[0x40];
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct ArenaWaveParams {
    char pad_00[4];
    Moby *nextWave;                 /* 0x04 */
    unsigned int nextWaveCount;     /* 0x08 */
} ArenaWaveParams;

typedef struct ArenaEnemySlot {
    int moby;                       /* 0x00 */
    char pad_04[0x1C];
} ArenaEnemySlot;

typedef struct ArenaWaveState {
    ArenaEnemySlot slots[12];       /* 0x000 */
    char pad_180[8];
    unsigned int pendingCount;      /* 0x188 */
} ArenaWaveState;

extern int G_levelId;
extern int D_L03_00297748;
extern int ArenaWave_GetNextWaveCount__FP4Moby(Moby *wave);
extern void ArenaWave_StartWave__FP4Moby(Moby *wave);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3,
                                         int a4);
extern void HUDHELP_ForgetCurrentHelpWasShown__Fv(void);

static __inline__ unsigned int CountEnemies(const ArenaWaveState *state)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0)
            count++;
    }
    return count + state->pendingCount;
}

/* Counts the wave's timer down to its last frame; zero means that it has none. */
static __inline__ float TickTimer(Moby *wave)
{
    if (wave->timer == 0.0f)
        return 0.0f;
    wave->timer -= 1.0f;
    if (wave->timer < 1.0f)
        wave->timer = 1.0f;
    return wave->timer;
}

Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *spawner, int lastWave)
{
    ArenaWaveParams *params = wave->params;
    Moby *nextWave = params->nextWave;
    unsigned int nextWaveCount = params->nextWaveCount;
    unsigned int count;
    float timer;

    ArenaWave_GetNextWaveCount__FP4Moby(wave);
    count = CountEnemies(spawner->state);
    timer = TickTimer(wave);
    if (nextWave != 0 && (count <= nextWaveCount || timer == 1.0f)) {
        self->mode = 4;
        ArenaWave_StartWave__FP4Moby(nextWave);
        D_L03_00297748 = 500;
        return nextWave;
    }
    if (count == 0) {
        if (lastWave) {
            self->mode = 6;
            return 0;
        }
        if (D_L03_00297748 == 0) {
            if (G_levelId == 9) {
                HUDHELP_showHelp__FPCciUibT3(0, -0xE2, 0xFFFFFFFF, 1, 0);
                HUDHELP_ForgetCurrentHelpWasShown__Fv();
            }
            D_L03_00297748 = 500;
        } else {
            D_L03_00297748--;
        }
    }
    return wave;
}
