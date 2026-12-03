struct ArenaBehavior;

struct AttackConfig {
    float field_00;
    float field_04;
    unsigned char field_08;
};

struct ArenaMoveAndFight {
    unsigned char reserved_00[0x30];
    unsigned char count;
    unsigned char reserved_31[3];
    struct ArenaBehavior *attacks[5];
    struct AttackConfig config[5];
};

void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorPC12AttackConfig(
    struct ArenaMoveAndFight *owner, struct ArenaBehavior *attack, const struct AttackConfig *config)
{
    unsigned int base = (unsigned int)owner;
    *(struct ArenaBehavior **)(owner->count * 4U + base + 0x34) = attack;
    *(float *)(owner->count * 12U + base + 0x48) = config->field_00;
    *(float *)(owner->count * 12U + base + 0x4C) = config->field_04;
    *(unsigned char *)(owner->count * 12U + base + 0x50) = config->field_08;
    ++owner->count;
}
