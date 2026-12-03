/* LEVEL3.REL 0x15B418, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x15B42A (48 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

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
    unsigned int table = (unsigned int)etiquette;
    unsigned int entry = etiquette->count * 4 + table;

    *(struct ArenaBehavior **)(entry + 0x28) = behavior;
    entry = etiquette->count * 4 + table;
    *(const struct AttackConfig **)(entry + 0x3C) = config;
    ++etiquette->count;
}
