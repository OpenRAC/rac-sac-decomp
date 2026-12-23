/* HandleDamage__27HenchbotGondola_GondolaJumpf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the gondola's health while the jump is in one of its
 * airborne phases, leaving at least 0.1. Returns -1 when the jump is not the
 * active state.
 */

typedef struct Moby Moby;
typedef struct VEC4 VEC4;
typedef struct GondolaJump GondolaJump;

typedef struct GondolaState {
    float health;               /* 0x00 */
} GondolaState;

typedef struct GondolaMoby {
    char pad_00[0x58];
    GondolaState *state;        /* 0x58 */
} GondolaMoby;

typedef struct JumpContext {
    char pad_00[8];
    unsigned int phase;         /* 0x08 */
} JumpContext;

typedef struct StateMachine {
    char pad_00[4];
    GondolaJump *active;        /* 0x04 */
    char pad_08[4];
    JumpContext *context;       /* 0x0C */
    GondolaMoby *moby;          /* 0x10 */
} StateMachine;

struct GondolaJump {
    char pad_00[4];
    StateMachine *machine;      /* 0x04 */
};

int HandleDamage__27HenchbotGondola_GondolaJumpf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    GondolaJump *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *position, Moby *source)
{
    StateMachine *machine = self->machine;
    GondolaState *state = machine->moby->state;

    if (machine->active == self) {
        if (machine->context->phase >= 1 && machine->context->phase <= 3) {
            float health = state->health;

            if (damage < health) {
                health -= damage;
            } else {
                health = 0.1f;
            }
            state->health = health;
        }
        return 2;
    }
    return -1;
}
