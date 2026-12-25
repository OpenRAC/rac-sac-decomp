/* Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the attack's settings, its parent behaviour and a flag, and sets the number of
 * opportunities to skip.
 */

typedef struct ArenaBehavior ArenaBehavior;

typedef struct ArenaMeleeConfig {
    char pad_00[0x34];
    float skips;                    /* 0x34 */
} ArenaMeleeConfig;

typedef struct ArenaMelee {
    char pad_00[0xC];
    unsigned char field_0C;         /* 0x0C */
    const ArenaMeleeConfig *config; /* 0x10 */
    ArenaBehavior *parent;          /* 0x14 */
    unsigned int skips;             /* 0x18 */
} ArenaMelee;

void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const ArenaMeleeConfig *config,
                                                             ArenaBehavior *parent, unsigned char flag)
{
    self->parent = parent;
    self->field_0C = flag;
    self->config = config;
    self->skips = (unsigned int)config->skips;
}
