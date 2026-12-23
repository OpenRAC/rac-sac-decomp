/* DestroyMoby__24BoltThief_TangleVineTrap -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the tangle vine trap of a bolt thief: it explodes, then either enters one of
 * its follow-up states or is destroyed.
 */

struct State {
    char pad_00[0xEC];
};

struct Params {
    char pad_00[0x54];
    int canRespawn;                 /* 0x54 */
    char pad_58[0x24];
    unsigned char staysDown;        /* 0x7C */
};

struct ThiefStates {
    char pad_00[0x20C];
    struct State down;              /* 0x20C */
    struct State respawn;           /* 0x2F8 */
};

struct Moby {
    char pad_00[0x54];
    struct Params *params;          /* 0x54 */
    struct ThiefStates *state;      /* 0x58 */
};

struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;              /* 0x10 */
};

struct ThiefState {
    int unk_00;
    struct StateMachine *machine;   /* 0x04 */
};

extern void BoltThief_Explode__FP4Moby(struct Moby *self);
extern void SetActiveState__12StateMachineP5State(struct StateMachine *machine, struct State *state);
extern void BoltThief_Destroy__FP4MobybT1(struct Moby *self, int a, int b);

void DestroyMoby__24BoltThief_TangleVineTrap(struct ThiefState *self)
{
    struct Moby *moby = self->machine->moby;
    struct Params *params = moby->params;

    BoltThief_Explode__FP4Moby(moby);
    if (params->staysDown) {
        SetActiveState__12StateMachineP5State(self->machine, &moby->state->down);
    } else if (params->canRespawn) {
        SetActiveState__12StateMachineP5State(self->machine, &moby->state->respawn);
    } else {
        BoltThief_Destroy__FP4MobybT1(moby, 0, 1);
    }
}
