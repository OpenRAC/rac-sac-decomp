/* EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf -- 1092 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks the attacker closest to all the others as the reference (keeping the
 * previous one while it is nearly as good), then pushes the attack angles
 * apart, from the reference outwards, until they are at least minAngle apart.
 */

typedef struct EnemyControllerEntry EnemyControllerEntry;

typedef struct {
    float value;                /* 0x00 */
    unsigned int index;         /* 0x04 */
} SortedAngle;

typedef int (*Compare)(const void *a, const void *b);

extern float floorf(float x);
extern void qsort(void *base, unsigned int count, unsigned int width, Compare comparator);
extern int D_L01_000D2A18(const void *a, const void *b);
extern int D_L01_000D2A50(const void *a, const void *b);

static __inline__ float WrapAngle(float a)
{
    return a - floorf(a * 0.159154937f + 0.5f) * 6.28318548f;
}

static __inline__ int IsNearZero(float x, float eps)
{
    return __builtin_fabsf(x) <= eps;
}

void EnemyController_AdjustAttackAngles__FPfPP20EnemyControllerEntryUiPPC20EnemyControllerEntryf(
    float *angles, EnemyControllerEntry **entries, unsigned int count,
    const EnemyControllerEntry **reference, float minAngle)
{
    float diff[12][12];
    SortedAngle sorted[12];
    const EnemyControllerEntry *bestEntry;
    unsigned int best;
    float base;

    {
        unsigned int i;

        for (i = 0; i < count; i++) {
            unsigned int j;

            sorted[i].value = 0.0f;
            sorted[i].index = i;
            for (j = 0; j < count; j++) {
                diff[i][j] = WrapAngle(angles[j] - angles[i]);
                sorted[i].value += __builtin_fabsf(diff[i][j]);
            }
        }
    }
    qsort(sorted, count, sizeof(SortedAngle), D_L01_000D2A18);

    best = sorted[0].index;
    bestEntry = entries[best];
    if (bestEntry != *reference) {
        unsigned int i;
        unsigned int index;
        const unsigned int *order = &sorted[0].index;
        const float *value = &sorted[0].value;
        float limit = *value + 0.5f;

        for (i = 0; i < count; i++, order += 2, value += 2) {
            if (*value > limit) {
                break;
            }
            index = *order;
            if (entries[index] == *reference) {
                best = index;
                bestEntry = entries[index];
                break;
            }
        }
    }
    *reference = bestEntry;

    base = angles[best];
    {
        unsigned int i;

        for (i = 0; i < count; i++) {
            sorted[i].index = i;
            sorted[i].value = WrapAngle(angles[i] - base);
        }
    }
    qsort(sorted, count, sizeof(SortedAngle), D_L01_000D2A50);
    {
        unsigned int i;

        for (i = 0; i < count; i++) {
            unsigned int j;

            for (j = i + 1; j < count; j++) {
                float d = diff[sorted[i].index][sorted[j].index];
                float push;
                unsigned int k;

                if (__builtin_fabsf(d) < minAngle) {
                    if (d > 0.00001f || ((unsigned char)IsNearZero(d, 0.00001f) && sorted[j].value > 0.0f)) {
                        push = minAngle - d;
                    } else {
                        push = -minAngle - d;
                    }
                    angles[sorted[j].index] += push;
                    for (k = 0; k < count; k++) {
                        diff[sorted[j].index][k] -= push;
                        diff[k][sorted[j].index] += push;
                    }
                }
            }
        }
    }
}
