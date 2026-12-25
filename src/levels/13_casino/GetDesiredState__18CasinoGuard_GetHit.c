/* GetDesiredState__18CasinoGuard_GetHit -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the hit state until the animation is over, then asks for the point
 * gun state.
 */

typedef struct GuardData {
    char pad_000[0x1CC];
    char pointGunState[4];  /* 0x1CC */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_GetHit {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_GetHit;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

void *GetDesiredState__18CasinoGuard_GetHit(CasinoGuard_GetHit *self)
{
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return data->pointGunState;
    return self;
}
