/* Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the settings of the rush and starts its delay, scaled for the current
 * difficulty.
 */

typedef struct Navigate Navigate;
typedef struct ArenaRushAttackConfig ArenaRushAttackConfig;
typedef struct ArenaBehavior ArenaBehavior;

typedef struct ArenaRushAttackParams {
    char pad_00[0xC];
    float delay;                    /* 0x0C */
} ArenaRushAttackParams;

typedef struct ArenaRushAttack {
    char pad_00[0xC];
    unsigned char unk_0C;
    const ArenaRushAttackConfig *config;    /* 0x10 */
    const ArenaRushAttackParams *params;    /* 0x14 */
    Navigate *navigate;             /* 0x18 */
    float remaining;                /* 0x1C */
    ArenaBehavior *nextState;       /* 0x20 */
} ArenaRushAttack;

extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

void Init__15ArenaRushAttackPC21ArenaRushAttackConfigP8NavigatePC21ArenaRushAttackParamsP13ArenaBehaviorb(
    ArenaRushAttack *self, const ArenaRushAttackConfig *config, Navigate *navigate, const ArenaRushAttackParams *params, ArenaBehavior *nextState, int flag)
{
    self->config = config;
    self->params = params;
    self->navigate = navigate;
    self->remaining = params->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    self->nextState = nextState;
    self->unk_0C = flag;
}
