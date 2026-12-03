/* LEVEL3.REL 0x15AC68, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x15AC76 (96 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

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
    owner->attacks[owner->count] = attack;
    owner->config[owner->count].field_00 = config->field_00;
    owner->config[owner->count].field_04 = config->field_04;
    owner->config[owner->count].field_08 = config->field_08;
    ++owner->count;
}
