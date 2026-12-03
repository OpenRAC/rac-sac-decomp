struct ArenaMoveAndFight;
struct ArenaBehavior;

struct AttackConfig {
    float field_00;
    float field_04;
    unsigned char field_08;
};

extern void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorPC12AttackConfig(
    struct ArenaMoveAndFight *owner, struct ArenaBehavior *behavior, const struct AttackConfig *config);

void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(
    struct ArenaMoveAndFight *owner, struct ArenaBehavior *behavior, float first, float second, int enabled)
{
    struct AttackConfig config;
    config.field_08 = enabled;
    config.field_00 = first;
    config.field_04 = second;
    AddAttack__17ArenaMoveAndFightP13ArenaBehaviorPC12AttackConfig(owner, behavior, &config);
}
