/* GetDesiredState__14ClankSuperKick -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the state that follows the super kick: the choice of the punch, except that
 * leaving for any state but the next one of the combo goes through the kick fall.
 */

struct State;

typedef struct PLAYER {
    char pad_000[0xB80];
    int kickFall;                   /* 0xB80, first word of the falling state */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    struct State *next;             /* 0x10 */
} State;

extern State *GetDesiredState__5Punch(State *self);

State *GetDesiredState__14ClankSuperKick(State *self)
{
    PLAYER *player = self->machine->player;
    State *desired = GetDesiredState__5Punch(self);

    if (desired == self->next)
        return desired;
    if (desired == self)
        return self;
    return (State *)&player->kickFall;
}
