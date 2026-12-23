/* HandleDamage__14GadgetBotDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the damage off the health of the bot. When nothing is left the health
 * is set to zero, the bot enters this state and 3 is returned, otherwise -1.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct GadgetBotData {
    char pad_000[0x210];
    float health;                   /* 0x210 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotData *data;            /* 0x58 */
} Moby;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

extern int GadgetBot_IsDead__FP4Moby(Moby *bot);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);

int HandleDamage__14GadgetBotDeathf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    State *self, float damage, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *attacker)
{
    Moby *moby = self->machine->moby;
    GadgetBotData *data = moby->data;

    if (!(data->health - damage > 0.0f) && !GadgetBot_IsDead__FP4Moby(moby)) {
        data->health = 0.0f;
        SetActiveState__12StateMachineP5State(self->machine, self);
        return 3;
    }
    return -1;
}
