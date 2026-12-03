/* LEVEL3.REL 0x15B418, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x15B422 (48 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct ArenaBehavior;
struct AttackConfig;

struct ArenaMeleeEtiquette {
    unsigned char reserved[0x24];
    unsigned char count;
    unsigned char reserved_25[3];
    struct ArenaBehavior *behavior[5];
    const struct AttackConfig *config[5];
};

void AddAttack__19ArenaMeleeEtiquetteP13ArenaBehaviorPC14MEAttackConfig(
    struct ArenaMeleeEtiquette *etiquette, struct ArenaBehavior *behavior,
    const struct AttackConfig *config)
{
    etiquette->behavior[etiquette->count] = behavior;
    etiquette->config[etiquette->count] = config;
    ++etiquette->count;
}
