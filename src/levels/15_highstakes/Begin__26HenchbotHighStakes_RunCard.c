/* Begin__26HenchbotHighStakes_RunCard -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the phase of the card run and starts following the path.
 */

typedef struct Moby {
    char pad_00[0x46];
    unsigned char phase;            /* 0x46 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} State;

extern void Begin__18HenchbotFollowPath(State *self);

void Begin__26HenchbotHighStakes_RunCard(State *self)
{
    self->machine->moby->phase = 0;
    Begin__18HenchbotFollowPath(self);
}
