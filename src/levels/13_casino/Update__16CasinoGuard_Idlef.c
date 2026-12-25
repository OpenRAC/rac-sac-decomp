/* Update__16CasinoGuard_Idlef -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays an idle gesture each time the wait is over, returns to the standing
 * animation afterwards and then updates the common idle state.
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
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Update__18BasicActivatedIdlef(CasinoGuard_Idle *self, float dt);

/* A random value of at least min and less than min + range. */
static __inline__ float RandomRange(float range, float min)
{
    return rand() * (1.0f / 2147483648.0f) * range + min;
}

void Update__16CasinoGuard_Idlef(CasinoGuard_Idle *self, float dt)
{
    Moby *moby = self->machine->moby;

    moby->idleTime -= dt;
    if (MOBY_GetMobyAnim__FPC4Moby(moby) == 0x14) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->idleTime = RandomRange(3.0f, 7.0f);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    } else if (moby->idleTime <= 0.0f) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x14, 0.125f, 0, 1, 0.0f);
    }
    Update__18BasicActivatedIdlef(self, dt);
}
