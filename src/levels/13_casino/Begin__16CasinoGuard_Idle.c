/* Begin__16CasinoGuard_Idle -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks how long the guard stands before its next idle gesture, then starts the
 * common idle state.
 */

typedef struct Moby {
    char pad_00[0x70];
    float idleTime;     /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Idle {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_Idle;

extern int rand(void);
extern void Begin__18BasicActivatedIdle(CasinoGuard_Idle *self);

/* A random value of at least min and less than min + range. */
static __inline__ float RandomRange(float range, float min)
{
    return rand() * (1.0f / 2147483648.0f) * range + min;
}

void Begin__16CasinoGuard_Idle(CasinoGuard_Idle *self)
{
    Moby *moby = self->machine->moby;

    moby->idleTime = RandomRange(3.0f, 7.0f);
    Begin__18BasicActivatedIdle(self);
}
