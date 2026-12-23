/* GetDesiredState__13QwarkPostJump -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until its animation has finished, unless the state
 * machine by default asks for something other than one particular state.
 */

struct State;
struct Moby;

struct StateMachine {
    unsigned char pad_00[0x10];     /* 0x00 */
    struct Hero *hero;              /* 0x10 */
};

struct State {
    unsigned char pad_00[4];        /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
};

struct Hero {
    unsigned char pad_00[0x260];    /* 0x000 */
    struct Moby *moby;              /* 0x260 */
    unsigned char pad_264[0xACC - 0x264];
    struct State state_ACC;         /* 0xACC */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const struct Moby *moby, int check_loop);

struct State *GetDesiredState__13QwarkPostJump(struct State *self)
{
    struct Hero *hero = self->machine->hero;
    struct State *next = GetDesiredStateDefault__12StateMachine(self->machine);

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(hero->moby, 1))
        return next;
    if (next != &hero->state_ACC)
        return next;
    return self;
}
