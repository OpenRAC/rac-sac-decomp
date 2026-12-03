struct ArenaBehavior;
struct AttackConfig;

struct ArenaMeleeEtiquette {
    unsigned char reserved[0x24];
    unsigned char count;
};

void AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(
    struct ArenaMeleeEtiquette *etiquette, struct ArenaBehavior *behavior,
    const struct AttackConfig *config)
{
    *(struct ArenaBehavior **)(etiquette->count * 4U + (unsigned int)etiquette + 0x28) = behavior;
    *(const struct AttackConfig **)(etiquette->count * 4U + (unsigned int)etiquette + 0x3C) = config;
    ++etiquette->count;
}
