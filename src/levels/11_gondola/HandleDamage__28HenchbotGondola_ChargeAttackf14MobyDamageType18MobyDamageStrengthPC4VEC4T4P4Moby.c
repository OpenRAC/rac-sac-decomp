struct State;
struct Moby;
struct Vec4;

struct ChargeContext {
    unsigned char reserved[0xC];
    unsigned int phase;
};

struct StateMachine {
    unsigned char reserved_00[4];
    const struct State *active;
    unsigned char reserved_08[4];
    const struct ChargeContext *context;
};

struct State {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

int HandleDamage__28HenchbotGondola_ChargeAttackf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    const struct State *state, float damage, int type, int strength,
    const struct Vec4 *direction, const struct Vec4 *impact, struct Moby *source)
{
    const struct StateMachine *machine = state->machine;

    if (machine->active == state)
        return machine->context->phase == 5 ? 0 : -1;
    return -1;
}
