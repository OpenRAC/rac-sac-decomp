struct DamageState;

struct StateMachine {
    unsigned char reserved[4];
    const struct DamageState *active;
};

struct DamageState {
    unsigned char reserved[4];
    const struct StateMachine *machine;
};

int HandleDamage__21OperaAlienSmallLaunchf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(const struct DamageState *state)
{
    return state->machine->active == state ? 0 : -1;
}
