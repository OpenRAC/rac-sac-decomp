/* Begin__21CasinoTouristHysteric -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the panic: the tourist runs away from the player for twenty seconds
 * and the guards are called.
 */

typedef struct Navigate {
    char pad_00[0x38];
    struct Moby *guardController;           /* 0x38 */
} Navigate;

typedef struct Moby {
    char pad_00[0x54];
    Navigate *navigate;                     /* 0x54 */
    char pad_58[0x18];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristHysteric {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x18];
    float lastTurnTime;                     /* 0x20 */
} CasinoTouristHysteric;

extern void RunFromPlayer__21CasinoTouristHysteric(CasinoTouristHysteric *self);
extern void CasinoGuardController_AlertGuards__FP4MobyT0(Moby *controller, Moby *source);
extern void Begin__20BasicNavigateToPoint(void *self);

void Begin__21CasinoTouristHysteric(CasinoTouristHysteric *self)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;

    moby->timer = 20.0f;
    self->lastTurnTime = 20.0f;
    RunFromPlayer__21CasinoTouristHysteric(self);
    CasinoGuardController_AlertGuards__FP4MobyT0(navigate->guardController, moby);
    Begin__20BasicNavigateToPoint(self);
}
