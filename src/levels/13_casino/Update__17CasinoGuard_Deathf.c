/* Update__17CasinoGuard_Deathf -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Waits for the end of the guard's death animation, then removes him: for good,
 * or only for a while if his parameters let him come back.
 */

typedef struct CasinoGuardParams {
    char pad_00[0x46];
    unsigned char respawns;         /* 0x46 */
} CasinoGuardParams;

typedef struct Moby {
    char pad_00[0x54];
    CasinoGuardParams *params;      /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_Death {
    void *next;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} CasinoGuard_Death;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void CasinoGuard_FakeDeath__FP4Moby(Moby *self);

void Update__17CasinoGuard_Deathf(CasinoGuard_Death *self, float deltaTime)
{
    Moby *moby = self->machine->moby;
    CasinoGuardParams *params = moby->params;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
        if (params->respawns)
            CasinoGuard_FakeDeath__FP4Moby(moby);
        else
            MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
