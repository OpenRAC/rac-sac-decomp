/* GetDesiredState__20CasinoGuard_TakeDown -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the takedown state until it is finished and its animation is over, then
 * asks for the point gun state.
 */

typedef struct GuardData {
    char pad_000[0x1CC];
    char pointGunState[4];  /* 0x1CC */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;    /* 0x58 */
} Moby;

typedef struct TakeDownData {
    char pad_00[0x74];
    unsigned char finished; /* 0x74 */
} TakeDownData;

typedef struct StateMachine {
    char pad_00[0xC];
    TakeDownData *transient; /* 0x0C */
    Moby *moby;         /* 0x10 */
} StateMachine;

typedef struct CasinoGuard_TakeDown {
    char pad_00[4];
    StateMachine *machine; /* 0x04 */
} CasinoGuard_TakeDown;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

void *GetDesiredState__20CasinoGuard_TakeDown(CasinoGuard_TakeDown *self)
{
    TakeDownData *transient = self->machine->transient;
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;

    if (transient->finished && MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return data->pointGunState;
    return self;
}
