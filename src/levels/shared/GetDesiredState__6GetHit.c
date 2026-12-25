/* GetDesiredState__6GetHit -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Goes back to the idle state once the hit animation is over, else stays in this
 * state.
 */

typedef struct Moby Moby;

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x928];
    State idle;                     /* 0xB8C */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);

State *GetDesiredState__6GetHit(State *self)
{
    PLAYER *player = self->machine->player;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(player->moby, 1)) {
        return &player->idle;
    }
    return self;
}
