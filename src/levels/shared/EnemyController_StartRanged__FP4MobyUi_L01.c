/* EnemyController_StartRanged__FP4MobyUi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks one ranged attack of an enemy as started and counts it. Once more attacks
 * run than the enemy has attack points, its attack angles are computed again.
 */

typedef struct RangedAttack {
    char pad_00[0x1A];
    unsigned short flags;               /* 0x1A */
    char pad_1C[4];
} RangedAttack;

typedef struct EnemyControllerContent {
    RangedAttack attacks[12];           /* 0x000 */
    char pad_180[0x15];
    unsigned char numRanged;            /* 0x195 */
} EnemyControllerContent;

typedef struct EnemyControllerPvars {
    char pad_00[0x25];
    unsigned char maxRanged;            /* 0x25 */
} EnemyControllerPvars;

typedef struct Moby {
    char pad_00[0x54];
    EnemyControllerPvars *params;       /* 0x54 */
    EnemyControllerContent *state;      /* 0x58 */
} Moby;

extern void EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvars(
    EnemyControllerContent *content, EnemyControllerPvars *params);

static __inline__ RangedAttack *GetAttack(EnemyControllerContent *content, unsigned int index)
{
    return &content->attacks[index];
}

void EnemyController_StartRanged__FP4MobyUi(Moby *self, unsigned int index)
{
    EnemyControllerPvars *params = self->params;
    EnemyControllerContent *content = self->state;
    RangedAttack *attack = GetAttack(content, index);

    if (!(attack->flags & 0x20)) {
        attack->flags |= 0x20;
        content->numRanged++;
        if (content->numRanged <= params->maxRanged) {
            attack->flags |= 0x40;
            EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvars(content, params);
        }
    }
}
