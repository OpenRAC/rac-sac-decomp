/* EnemyController_FindValidPos__FP20EnemyControllerEntryPfUiUifPC4VEC4 -- 680 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a free place on a circle around a centre: tries both edges of
 * the sector every angle takes up, starting with the edge nearest to the
 * present angle, and sends the enemy to the first one that can be reached.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Navigate Navigate;

typedef struct EnemyControllerEntry {
    void *moby;                 /* 0x00 */
    Navigate *navigate;         /* 0x04 */
} EnemyControllerEntry;

typedef int (*Compare)(const void *a, const void *b);

extern float floorf(float x);
extern float cosf(float x);
extern float sinf(float x);
extern float fabsf(float x);
extern void qsort(void *base, unsigned int count, unsigned int width, Compare comparator);
extern int D_L01_000D2A50(const void *a, const void *b);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *navigate, const VEC4 *pos, int b, float radius);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

#define SECTOR 0.785398185f     /* an eighth of a turn */

static __inline__ float WrapAngle(float a)
{
    return a - floorf(a * 0.159154937f + 0.5f) * 6.28318548f;
}

/* Element i of a list of angles. */
static __inline__ float *At(float *list, unsigned int i) { return &list[i]; }

int EnemyController_FindValidPos__FP20EnemyControllerEntryPfUiUifPC4VEC4(EnemyControllerEntry *entry, float *angles, unsigned int count, unsigned int index, float radius, const VEC4 *center)
{
    float edges[24];
    float taken[12];
    unsigned int numTaken = 0;
    unsigned int numEdges;
    unsigned int i, j, k;
    float base = angles[index];

    for (i = 0; i < count; i++) {
        float d = angles[i] - base;
        float high = d + SECTOR;
        float low = d - SECTOR;

        edges[numTaken * 2] = WrapAngle(high);
        edges[numTaken * 2 + 1] = WrapAngle(low);
        taken[numTaken] = WrapAngle(d);
        numTaken++;
    }
    numEdges = numTaken * 2;
    qsort(edges, numEdges, sizeof(float), D_L01_000D2A50);
    for (k = 0; k < numEdges; k++) {
        int isFree = 1;

        for (j = 0; j < numTaken; j++) {
            if (fabsf(*At(taken, j) - *At(edges, k)) < SECTOR) {
                isFree = 0;
                break;
            }
        }
        if (isFree) {
            float angle = edges[k] + base;
            VEC4 pos;

            pos.x = center->x + radius * cosf(angle);
            pos.y = center->y;
            pos.z = center->z + radius * sinf(angle);
            if (Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(entry->navigate, &pos, 1, 0.75f)) {
                angles[index] = angle;
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(entry->navigate, (const VEC3 *)&pos, 0);
                return 1;
            }
        }
    }
    return 0;
}
