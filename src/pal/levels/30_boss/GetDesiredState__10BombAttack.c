/* GetDesiredState__10BombAttack -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Picks the state that follows the bomb attack: the default choice late in the
 * attack animation, otherwise this state or the idle one.
 */

struct State {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
};

struct Boss {
    char pad_00[0x1A5C];
    int frame;                      /* 0x1A5C */
    int action;                     /* 0x1A60 */
};

struct BossStates {
    char pad_00[0x2C];
    struct State idle;              /* 0x2C */
    char pad_34[0x4C];
    unsigned char attacking;        /* 0x80 */
};

struct Moby {
    char pad_00[0x58];
    struct BossStates *state;       /* 0x58 */
};

struct StateMachine {
    char pad_00[0xC];
    struct Boss *owner;             /* 0x0C */
    struct Moby *moby;              /* 0x10 */
};

extern struct State *GetDesiredStateDefault__12StateMachine(struct StateMachine *self);

struct State *GetDesiredState__10BombAttack(struct State *self)
{
    struct StateMachine *machine = self->machine;
    struct Boss *boss = machine->owner;
    struct BossStates *states = machine->moby->state;

    if (boss->action == 21 && boss->frame >= 37) {
        return GetDesiredStateDefault__12StateMachine(machine);
    }
    if (states->attacking) {
        return self;
    }
    return &states->idle;
}
