/* Init__19ArenaMeleeEtiquettePC25ArenaMeleeEtiquetteConfigP8Navigateb -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the melee etiquette of an arena up: stores its configuration and
 * navigation, and empties the lists of waiting behaviours and their attacks.
 */

struct ArenaMeleeEtiquetteConfig;
struct Navigate;
struct ArenaBehavior;
struct MEAttackConfig;

typedef struct ArenaMeleeEtiquette {
    char pad_00[0xC];
    unsigned char enabled;                          /* 0x0C */
    const struct ArenaMeleeEtiquetteConfig *config; /* 0x10 */
    struct Navigate *navigate;                      /* 0x14 */
    unsigned int unk_18;                            /* 0x18 */
    unsigned int unk_1C;                            /* 0x1C */
    unsigned int unk_20;                            /* 0x20 */
    unsigned char count;                            /* 0x24 */
    struct ArenaBehavior *behaviors[5];             /* 0x28 */
    const struct MEAttackConfig *attacks[5];        /* 0x3C */
    unsigned int unk_50;                            /* 0x50 */
    unsigned int unk_54;                            /* 0x54 */
} ArenaMeleeEtiquette;

void Init__19ArenaMeleeEtiquettePC25ArenaMeleeEtiquetteConfigP8Navigateb(
    ArenaMeleeEtiquette *self, const struct ArenaMeleeEtiquetteConfig *config,
    struct Navigate *navigate, int enabled)
{
    unsigned int i;

    self->config = config;
    self->navigate = navigate;
    self->enabled = enabled;
    self->unk_18 = 0;
    self->unk_1C = 0;
    self->unk_20 = 0;
    self->count = 0;
    for (i = 0; i < 5; i++) {
        *(struct ArenaBehavior **)(i * 4 + (unsigned int)self + 0x28) = 0;
        *(const struct MEAttackConfig **)(i * 4 + (unsigned int)self + 0x3C) = 0;
    }
    self->unk_50 = 0;
    self->unk_54 = 0xFF;
}
