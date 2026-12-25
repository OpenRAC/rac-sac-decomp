/* GetDesiredState__14HBA_GoToTarget -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Without a target the machine's default state is used; with one, the attack
 * state when it can start, otherwise the choice of the plain go-to-target state.
 */

struct State;

typedef struct HBA_Attack {
    char pad_00[0x4];
} HBA_Attack;

typedef struct BotVars {
    char pad_000[0x70];
    HBA_Attack attack;          /* 0x070 */
    char pad_074[0x11C - 0x74];
    void *target;               /* 0x11C */
} BotVars;

typedef struct Moby {
    char pad_00[0x58];
    BotVars *vars;              /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct HBA_GoToTarget {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
} HBA_GoToTarget;

extern struct State *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern struct State *GetDesiredState__18HenchbotGoToTarget(HBA_GoToTarget *self);
extern int CanActivate__10HBA_Attack(HBA_Attack *self);

struct State *GetDesiredState__14HBA_GoToTarget(HBA_GoToTarget *self)
{
    StateMachine *machine = self->machine;
    BotVars *vars = machine->moby->vars;

    if (vars->target == 0) {
        return GetDesiredStateDefault__12StateMachine(machine);
    }
    if (CanActivate__10HBA_Attack(&vars->attack)) {
        return (struct State *)&vars->attack;
    }
    return GetDesiredState__18HenchbotGoToTarget(self);
}
