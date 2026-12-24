/* EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4 -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sorts the controller's ranged enemies into inner, outer and waiting groups,
 * spreads the attack angles of each group around the target and gives every
 * enemy its new position on the group's circle.
 * As in the retail code, the ranged count is stored in a local that is never
 * read, and so is the height of each enemy in the three position loops.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} EnemyMoby;

typedef struct {
    float x;                                /* 0x00 */
    float z;                                /* 0x04 */
} EnemyTargetPos;

typedef struct {
    EnemyMoby *moby;                        /* 0x00 */
    EnemyTargetPos *target;                 /* 0x04 */
    char pad_08[0x12];
    unsigned short flags;                   /* 0x1A */
    char pad_1C[4];
} EnemyControllerEntry;

typedef struct {
    EnemyControllerEntry entries[12];       /* 0x000 */
    const EnemyControllerEntry *innerFirst; /* 0x180 */
    const EnemyControllerEntry *outerFirst; /* 0x184 */
    char pad_188[0xD];
    unsigned char rangedCount;              /* 0x195 */
} EnemyControllerContent;

typedef struct {
    char pad_00[0x18];
    float innerRadius;                      /* 0x18 */
    float outerRadius;                      /* 0x1C */
    float waitRadius;                       /* 0x20 */
    char pad_24[2];
    unsigned char maxInner;                 /* 0x26 */
} EnemyControllerPvars;

extern float atan2f(float y, float x);
extern void EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
    float *angles, EnemyControllerEntry **entries, unsigned int count,
    const EnemyControllerEntry **first, float spread);
extern void EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
    EnemyControllerEntry **entries, const float *angles, unsigned int count,
    const VEC4 *center, float radius);

void EnemyController_RecomputeRangedAttackAngles__FP22EnemyControllerContentP20EnemyControllerPvarsPC4VEC4(
    EnemyControllerContent *self, EnemyControllerPvars *pvars, const VEC4 *center)
{
    unsigned int total[4];                  /* only the first is set, none is read */
    float innerAngles[12];
    EnemyControllerEntry *inner[12];
    float outerAngles[12];
    EnemyControllerEntry *outer[12];
    float waitAngles[12];
    EnemyControllerEntry *waiting[12];
    VEC4 pos;
    unsigned int innerCount = 0;
    unsigned int outerCount = 0;
    unsigned int waitCount = 0;
    EnemyControllerEntry *entry = self->entries;
    unsigned int i;

    total[0] = self->rangedCount;
    for (i = 0; i < 12; i++, entry++) {
        if (entry->moby != 0) {
            float dx = entry->moby->pos.x - center->x;
            float dz = entry->moby->pos.z - center->z;
            unsigned int flags = entry->flags;

            if (flags & 0x40) {
                if (innerCount < pvars->maxInner && !(flags & 0x100)) {
                    inner[innerCount] = entry;
                    innerAngles[innerCount++] = atan2f(dz, dx);
                } else {
                    outer[outerCount] = entry;
                    outerAngles[outerCount++] = atan2f(dz, dx);
                }
            } else if (flags & 0x20) {
                waiting[waitCount] = entry;
                waitAngles[waitCount++] = atan2f(dz, dx);
            }
        }
    }

    if (innerCount != 0) {
        unsigned int j;

        EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
            innerAngles, inner, innerCount, &self->innerFirst, 0.785398185f);
        EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
            inner, innerAngles, innerCount, center, pvars->innerRadius);
        for (j = 0; j < innerCount; j++) {
            EnemyControllerEntry *entry = inner[j];
            EnemyTargetPos *target = entry->target;

            pos.x = target->x;
            pos.z = target->z;
            pos.y = entry->moby->pos.y;
            target->x = pos.x;
            target->z = pos.z;
        }
    }
    if (outerCount != 0) {
        unsigned int j;

        EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
            outerAngles, outer, outerCount, &self->outerFirst, 0.392699093f);
        EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
            outer, outerAngles, outerCount, center, pvars->outerRadius);
        for (j = 0; j < outerCount; j++) {
            EnemyControllerEntry *entry = outer[j];
            EnemyTargetPos *target = entry->target;

            pos.x = target->x;
            pos.z = target->z;
            pos.y = entry->moby->pos.y;
            target->x = pos.x;
            target->z = pos.z;
        }
    }
    if (waitCount != 0) {
        unsigned int j;

        EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
            waitAngles, waiting, waitCount, &self->outerFirst, 0.392699093f);
        EnemyController_SetTargetPos__FPP20EnemyControllerEntryPCfUiPC4VEC4f(
            waiting, waitAngles, waitCount, center, pvars->waitRadius);
        for (j = 0; j < waitCount; j++) {
            EnemyControllerEntry *entry = waiting[j];
            EnemyTargetPos *target = entry->target;

            pos.x = target->x;
            pos.z = target->z;
            pos.y = entry->moby->pos.y;
            target->x = pos.x;
            target->z = pos.z;
        }
    }
}
