/* Update__13NefariousWaitf -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the time of the wait while the boss moves about, or ends a pause; an idle
 * animation replaces the one that was left running. The paused flag is cleared
 * once more after the movement although it is already clear there.
 */

/* What the wait keeps between two frames. */
typedef struct WaitMemory {
    int elapsed;                            /* 0x00 */
    int limit;                              /* 0x04 */
    int pauseTime;                          /* 0x08 */
    unsigned char paused;                   /* 0x0C */
} WaitMemory;

typedef struct NefariousData {
    char pad_00[0x58];
    int anim;                               /* 0x58 */
} NefariousData;

typedef struct Moby {
    char pad_00[0x58];
    NefariousData *data;                    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    WaitMemory *memory;                     /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct NefariousWait {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NefariousWait;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float time, int restart, int loop, float start);
extern void Nefarious_UpdateMovement__FP4Mobyb(Moby *moby, int turnOnly);

static __inline__ void SetIdle(Moby *moby)
{
    moby->data->anim = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
}

void Update__13NefariousWaitf(NefariousWait *self, float dt)
{
    WaitMemory *memory = self->machine->memory;
    Moby *moby = self->machine->moby;

    if (moby->data->anim != 0) {
        SetIdle(moby);
    }
    if (memory->paused) {
        memory->pauseTime++;
        if (memory->pauseTime >= 0) {
            memory->pauseTime = 0;
            memory->paused = 0;
        }
    } else {
        memory->elapsed++;
        Nefarious_UpdateMovement__FP4Mobyb(self->machine->moby, 0);
        memory->paused = 0;
    }
}
