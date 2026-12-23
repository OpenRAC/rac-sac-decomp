/* EnemyController_EnemyCollision__FP21EnemyCtrlr_UpdateDataUi -- 568 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests every pair of enemies of the controller for overlap on the ground
 * plane and hands the pair to the chasing or to the idle response.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct EnemyControllerEntry {
    Moby *moby;                 /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;       /* 0x1A: 1 chasing, 4 no collision */
} EnemyControllerEntry;

typedef struct EnemyCtrlr_UpdateData {
    EnemyControllerEntry *entry;    /* 0x00 */
    VEC4 pos;                       /* 0x04 */
    float radius;                   /* 0x14 */
    char pad_18[8];
} EnemyCtrlr_UpdateData;

extern void *memset(void *dst, int value, int size);
extern void EnemyController_ChasingCollision__FP20EnemyControllerEntryT0P4VEC2ff(EnemyControllerEntry *a, EnemyControllerEntry *b, VEC2 *delta, float distSq, float radius);
extern void EnemyController_IdleCollision__FP21EnemyCtrlr_UpdateDataUiUiP4VEC4T3f(EnemyCtrlr_UpdateData *data, unsigned int a, unsigned int b, VEC4 *moveA, VEC4 *moveB, float radius);

static __inline__ float LengthSq(const VEC2 *v) { return v->x * v->x + v->y * v->y; }

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void EnemyController_EnemyCollision__FP21EnemyCtrlr_UpdateDataUi(EnemyCtrlr_UpdateData *data, unsigned int count)
{
    unsigned int i, j;

    for (i = 0; i < count; i++) {
        EnemyControllerEntry *entry = data[i].entry;

        if (entry->flags & 4)
            continue;
        for (j = i + 1; j < count; j++) {
            EnemyControllerEntry *other = data[j].entry;

            if (!(other->flags & 4)) {
                Moby *moby = entry->moby;
                Moby *otherMoby = other->moby;
                const VEC4 *pos = &moby->pos;
                const VEC4 *otherPos = &otherMoby->pos;
                VEC2 delta = { otherPos->x - pos->x, otherPos->z - pos->z };
                float radius, distSq;

                radius = data[i].radius + data[j].radius;
                distSq = LengthSq(&delta);
                if (distSq < radius * radius) {
                    VEC4 move, otherMove;

                    Subtract(&move, &moby->pos, &data[i].pos);
                    Subtract(&otherMove, &otherMoby->pos, &data[j].pos);
                    if ((data[i].entry->flags & 1) || (data[j].entry->flags & 1))
                        EnemyController_ChasingCollision__FP20EnemyControllerEntryT0P4VEC2ff(entry, other, &delta, distSq, radius);
                    else
                        EnemyController_IdleCollision__FP21EnemyCtrlr_UpdateDataUiUiP4VEC4T3f(data, i, j, &move, &otherMove, radius);
                }
            }
        }
    }
}
