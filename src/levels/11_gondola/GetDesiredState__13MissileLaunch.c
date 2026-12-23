/* GetDesiredState__13MissileLaunch -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the launch state until its animation is done, then asks for the
 * state the launcher keeps at 0xA8.
 */

typedef struct State {
    int unk_00;                     /* 0x00 */
    struct StateMachine *machine;   /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct LauncherContent {
    char pad_00[0xA8];
    State idle;                     /* 0xA8 */
} LauncherContent;

typedef struct Moby {
    char pad_00[0x58];
    LauncherContent *content;       /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

State *GetDesiredState__13MissileLaunch(State *self)
{
    Moby *moby = self->machine->moby;
    LauncherContent *content = moby->content;

    if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
        return &content->idle;
    return self;
}
