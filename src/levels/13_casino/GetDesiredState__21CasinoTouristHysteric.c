/* GetDesiredState__21CasinoTouristHysteric -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the tourist in panic while the timer runs, then goes to the next state.
 */

typedef struct Moby {
    char pad_00[0x70];
    float timer;                            /* 0x70 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct CasinoTouristHysteric {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0xC];
    void *nextState;                        /* 0x14 */
} CasinoTouristHysteric;

void *GetDesiredState__21CasinoTouristHysteric(CasinoTouristHysteric *self)
{
    if (self->machine->moby->timer > 0.0f)
        return self;
    return self->nextState;
}
