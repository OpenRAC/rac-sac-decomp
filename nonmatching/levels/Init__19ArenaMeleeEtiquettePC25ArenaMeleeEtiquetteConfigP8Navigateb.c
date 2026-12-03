/* LEVEL3.REL 0x15B350, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x15B35C (80 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct ArenaMeleeEtiquetteConfig;
struct Navigate;
struct Behavior;
struct AttackConfig;

struct ArenaMeleeEtiquette {
    unsigned char reserved[0xC];
    unsigned char field_0c;
    unsigned char reserved_0d[3];
    const struct ArenaMeleeEtiquetteConfig *config;
    struct Navigate *navigation;
    unsigned int field_18;
    unsigned int field_1c;
    unsigned int field_20;
    unsigned char count;
    unsigned char reserved_25[3];
    struct Behavior *behaviors[5];
    const struct AttackConfig *attacks[5];
    unsigned int field_50;
    unsigned int field_54;
};

void Init__19ArenaMeleeEtiquettePC25ArenaMeleeEtiquetteConfigP8Navigateb(
    struct ArenaMeleeEtiquette *etiquette, const struct ArenaMeleeEtiquetteConfig *config,
    struct Navigate *navigation, int enabled)
{
    unsigned int i = 0;

    etiquette->config = config;
    etiquette->navigation = navigation;
    etiquette->field_0c = enabled;
    etiquette->field_18 = 0;
    etiquette->field_1c = 0;
    etiquette->field_20 = 0;
    etiquette->count = 0;
    do {
        etiquette->behaviors[i] = 0;
        etiquette->attacks[i] = 0;
        ++i;
    } while (i < 5);
    etiquette->field_50 = 0;
    etiquette->field_54 = 0xFF;
}
