/* HandleDamage__9PirateFlyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters this state when damage of type 2 arrives and reports the damage as
 * handled (3); other damage is left alone (-1) unless the state is active.
 */

typedef struct Moby Moby;
typedef struct VEC4 VEC4;
typedef struct PirateFly PirateFly;

typedef struct StateMachine {
    int unk_00;
    PirateFly *active; /* 0x04 */
} StateMachine;

struct PirateFly {
    int unk_00;
    StateMachine *machine; /* 0x04 */
};

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, PirateFly *state);

int HandleDamage__9PirateFlyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(PirateFly *self, float damage, int type,
    int strength, const VEC4 *position, const VEC4 *direction, Moby *attacker)
{
    if (self->machine->active != self) {
        if (type != 2) {
            return -1;
        }
        SetActiveState__12StateMachineP5State(self->machine, self);
    }
    return 3;
}
