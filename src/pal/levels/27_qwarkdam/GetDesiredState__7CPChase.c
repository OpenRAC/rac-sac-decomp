/* GetDesiredState__7CPChase -- 124 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts down to the next charge and returns the charge state when it is due and
 * may start, otherwise the default state.
 */

typedef struct Moby {
    char pad_00[0x58];
    struct PirateVars *vars;     /* 0x58 */
} Moby;

typedef struct ChaseData {
    float chargeTimer;          /* 0x00 */
} ChaseData;

typedef struct StateMachine {
    struct State *first;        /* 0x00 */
    struct State *current;      /* 0x04 */
    struct State *previous;     /* 0x08 */
    ChaseData *data;            /* 0x0C */
    struct Moby *moby;          /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

typedef struct PirateVars {
    char pad_00[0xF4];
    State charge;               /* 0xF4 */
} PirateVars;

extern int CanActivate__8CPCharge(State *self);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__7CPChase(State *self)
{
    ChaseData *data = self->machine->data;
    PirateVars *vars = self->machine->moby->vars;

    data->chargeTimer -= 1.0f / 25.0f;
    if (data->chargeTimer <= 0.0f) {
        State *charge = &vars->charge;

        if (CanActivate__8CPCharge(charge)) {
            return charge;
        }
    }
    return GetDesiredStateDefault__12StateMachine(self->machine);
}
