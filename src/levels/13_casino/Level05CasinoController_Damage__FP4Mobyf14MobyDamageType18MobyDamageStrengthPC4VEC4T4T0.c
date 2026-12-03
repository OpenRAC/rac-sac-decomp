struct EnemyStateMachine;
struct Vec4;

struct Moby {
    unsigned char reserved[0x58];
    unsigned char *behavior;
};

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    struct EnemyStateMachine *machine, float damage, int type, int strength,
    const struct Vec4 *direction, const struct Vec4 *impact, struct Moby *source);

int Level05CasinoController_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    struct Moby *moby, float damage, int type, int strength,
    const struct Vec4 *direction, const struct Vec4 *impact, struct Moby *source)
{
    struct EnemyStateMachine *machine = (struct EnemyStateMachine *)(moby->behavior + 0x70);
    return HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(machine, damage, type, strength, direction, impact, source);
}
