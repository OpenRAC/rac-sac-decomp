/* Init__16ArenaWindUpMeleePC22ArenaWindUpMeleeConfigP13ArenaBehaviorb -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the settings of a wind-up melee attack and scales its delay by the
 * difficulty.
 */

typedef struct ArenaWindUpMeleeConfig {
    char pad_00[0x20];
    float delay;                    /* 0x20 */
} ArenaWindUpMeleeConfig;

typedef struct ArenaWindUpMelee {
    char pad_00[0xC];
    unsigned char flag;             /* 0x0C */
    const ArenaWindUpMeleeConfig *config;   /* 0x10 */
    struct ArenaBehavior *next;     /* 0x14 */
    float delay;                    /* 0x18 */
} ArenaWindUpMelee;

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void Init__16ArenaWindUpMeleePC22ArenaWindUpMeleeConfigP13ArenaBehaviorb(
    ArenaWindUpMelee *self, const ArenaWindUpMeleeConfig *config, struct ArenaBehavior *next, int flag)
{
    self->config = config;
    self->next = next;
    self->flag = flag;
    self->delay = config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
}
