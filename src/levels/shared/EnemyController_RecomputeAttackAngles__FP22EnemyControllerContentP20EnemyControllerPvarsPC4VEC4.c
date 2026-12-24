/* EnemyController_RecomputeAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4 -- 988 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spreads the attacking and the waiting enemies around the target: computes
 * each one's angle, separates the angles, and sends the enemies to the
 * resulting positions. An attacker that has no valid position left is moved to
 * the waiting group.
 * The number of attackers is stored in a local that is never read, as in the
 * original code.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct PLAYER PLAYER;

typedef struct {
    float x, z;
} VEC2;

typedef struct {
    VEC2 pos;                   /* 0x00 */
} Navigate;

typedef struct {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct {
    Moby *moby;                 /* 0x00 */
    Navigate *nav;              /* 0x04 */
    char pad_08[0x1A - 0x08];
    unsigned short flags;       /* 0x1A */
    char pad_1C[0x20 - 0x1C];
} EnemyControllerEntry;

typedef struct {
    EnemyControllerEntry entries[12];               /* 0x000 */
    const EnemyControllerEntry *attackReference;    /* 0x180 */
    const EnemyControllerEntry *waitReference;      /* 0x184 */
    char pad_188[0x194 - 0x188];
    unsigned char numAttackers;                     /* 0x194 */
} EnemyControllerContent;

typedef struct {
    char pad_00[0x10];
    float attackRange;          /* 0x10 */
    float waitRange;            /* 0x14 */
} EnemyControllerPvars;

typedef struct {
    unsigned int attackers;     /* 0x00 */
    unsigned int unk_04;        /* 0x04 */
} AttackLimits;

extern PLAYER *g_pActivePlayer;

extern float atan2f(float y, float x);
extern void FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(PLAYER *player, float *radius, float *height);
extern int FIRSTPERSON_IsActive__FP6PLAYER(PLAYER *player);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *navigate, const VEC4 *pos, int check, float radius);
extern void EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
    float *angles, EnemyControllerEntry **entries, unsigned int count,
    const EnemyControllerEntry **reference, float minAngle);
extern void EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
    EnemyControllerEntry **entries, const float *angles, unsigned int count, const VEC4 *target, float range);
extern int EnemyController_FindValidPos__FP20EnemyControllerEntryPfUiUifPC4VEC4(
    EnemyControllerEntry *entry, float *angles, unsigned int count, unsigned int index, float range,
    const VEC4 *target);

static __inline__ const float *Max(const float *a, const float *b)
{
    return *a < *b ? b : a;
}

static __inline__ void SetAngle(float *angles, unsigned int index, float angle)
{
    angles[index] = angle;
}

void EnemyController_RecomputeAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(
    EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *target)
{
    AttackLimits limits;
    float attackAngles[12];
    float startAngles[12];
    EnemyControllerEntry *attackers[12];
    float waitAngles[12];
    EnemyControllerEntry *waiting[12];
    VEC4 pos;
    float radius;
    float height;
    float minRange;
    float range;
    unsigned int numAttack;
    unsigned int numWait;
    unsigned char active;
    float standHeight;

    limits.attackers = self->numAttackers;
    numAttack = 0;
    numWait = 0;
    {
        unsigned int i;

        for (i = 0; i < 12; i++) {
            EnemyControllerEntry *entry = &self->entries[i];

            if (entry->moby != 0) {
                float dx = entry->moby->pos.x - target->x;
                float dz = entry->moby->pos.z - target->z;
                float angle;

                if (entry->flags & 2) {
                    attackers[numAttack] = entry;
                    angle = atan2f(dz, dx);
                    attackAngles[numAttack] = angle;
                    startAngles[numAttack] = angle;
                    numAttack++;
                } else if (entry->flags & 1) {
                    waiting[numWait] = entry;
                    SetAngle(waitAngles, numWait, atan2f(dz, dx));
                    numWait++;
                }
            }
        }
    }
    FIRSTPERSON_GetPlayerCollisionBounds__FP6PLAYERPfT1(g_pActivePlayer, &radius, &height);
    active = FIRSTPERSON_IsActive__FP6PLAYER(g_pActivePlayer);
    standHeight = 0.0f;
    if (active) {
        standHeight = height;
    }
    minRange = standHeight;
    range = *Max(&minRange, &pvars->attackRange);

    EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
            attackAngles, attackers, numAttack, &self->attackReference, 0.785398185f);
    EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
            attackers, attackAngles, numAttack, target, range);
    {
        unsigned int i;

        for (i = 0; i < numAttack; i++) {
            EnemyControllerEntry *entry = attackers[i];

            pos.x = entry->nav->pos.x;
            pos.y = target->y;
            pos.z = entry->nav->pos.z;
            pos.w = 0.0f;
            if (!Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(entry->nav, &pos, 1, 2.0999999f)) {
                if (!EnemyController_FindValidPos__FP20EnemyControllerEntryPfUiUifPC4VEC4(
                        entry, attackAngles, numAttack, i, range, target)) {
                    entry->flags &= ~2;
                    waiting[numWait] = entry;
                    numAttack--;
                    SetAngle(waitAngles, numWait, startAngles[i]);
                    numWait++;
                    attackers[i] = attackers[numAttack];
                    attackAngles[i] = attackAngles[numAttack];
                    startAngles[i] = startAngles[numAttack];
                    i--;
                } else {
                    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(entry->nav, (VEC3 *)&pos, 0);
                }
            }
        }
    }
    if (numWait != 0) {
        unsigned int i;

        EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
                waitAngles, waiting, numWait, &self->waitReference, 0.392699093f);
        EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
                waiting, waitAngles, numWait, target, pvars->waitRange);
        for (i = 0; i < numWait; i++) {
            EnemyControllerEntry *entry = waiting[i];
            const VEC2 *navPos = &entry->nav->pos;

            pos.x = navPos->x;
            pos.z = navPos->z;
            pos.y = entry->moby->pos.y;
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(entry->nav, (VEC3 *)&pos, 1);
        }
    }
}
