/* CanActivate__11CPShootWall -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the pirate is of a shooting kind and has a leak to shoot at.
 */

typedef struct PirateParams {
    char pad_00[0x40];
    void *leaks;                    /* 0x40 */
} PirateParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    PirateParams *params;           /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern Moby *CactusPirate_GetShootPos__FP4Moby(Moby *moby);

typedef struct Result {
    unsigned char value;
} Result;

static __inline__ Result HasShootPos(Moby *moby)
{
    Result result;

    result.value = (moby->mode == 1 || moby->mode == 2) && moby->params->leaks != 0 && CactusPirate_GetShootPos__FP4Moby(moby) != 0;
    return result;
}

int CanActivate__11CPShootWall(State *self)
{
    Moby *moby = self->machine->owner;

    return HasShootPos(moby).value;
}
