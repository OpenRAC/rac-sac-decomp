/* Begin__15DogThrowingIdle -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle state of the dog thrower: resets its phase and counters, and
 * starts the throwing point at the watchman's own position.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct WatchmanState {
    char pad_00[8];
    VEC3 pos;                       /* 0x08 */
} WatchmanState;

typedef struct Moby {
    char pad_00[0x58];
    WatchmanState *state;           /* 0x58 */
} Moby;

typedef struct DogThrowingIdleData {
    int alert;                      /* 0x00 */
    int attack;                     /* 0x04 */
    int unk_08;
    int dogsLeft;                   /* 0x0C */
    char pad_10[0x58];
    VEC3 muzzle;                    /* 0x68 */
} DogThrowingIdleData;

typedef struct StateMachine {
    char pad_00[0xC];
    DogThrowingIdleData *data;      /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct DogThrowingIdle {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} DogThrowingIdle;

extern void MOBY_SnapMobyAnimRandStart__FP4MobyUi(Moby *moby, unsigned int anim);

void Begin__15DogThrowingIdle(DogThrowingIdle *self)
{
    Moby *moby = self->machine->moby;
    WatchmanState *state = moby->state;
    DogThrowingIdleData *data;

    MOBY_SnapMobyAnimRandStart__FP4MobyUi(moby, 0x16);
    data = self->machine->data;
    data->attack = 6;
    data->alert = 0;
    data->dogsLeft = 0;
    data->muzzle = state->pos;
}
