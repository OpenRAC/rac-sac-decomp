/* CollisionController_EntityCollision__FP19ColCtrlr_UpdateDataUi -- 616 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests every pair of active entries against each other and pushes apart those
 * that overlap, in one way when either is chasing and in another when both idle.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Navigate;
struct Moby;

typedef struct CollisionVTable {
    float (*getRadius)(struct Moby *moby);  /* 0x00 */
    int (*isChasing)(struct Moby *moby);    /* 0x04 */
} CollisionVTable;

typedef struct CollisionEntry {
    struct Moby *moby;                      /* 0x00 */
    struct Navigate *navigate;              /* 0x04 */
    float moveX;                            /* 0x08 */
    float moveZ;                            /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    const CollisionVTable *vtable;          /* 0x14 */
} CollisionEntry;

typedef struct ColCtrlr_UpdateData {
    CollisionEntry *entry;                  /* 0x00 */
    VEC4 pos;                               /* 0x04 */
    float radius;                           /* 0x14 */
    unsigned int count;                     /* 0x18 */
    unsigned int index;                     /* 0x1C */
} ColCtrlr_UpdateData;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} Moby;

extern void CollisionController_ChasingCollision__FP14CollisionEntryT0P4VEC2ff(CollisionEntry *a, CollisionEntry *b, VEC2 *delta, float distanceSquared, float radius);
extern void CollisionController_IdleCollision__FP19ColCtrlr_UpdateDataUiUiP4VEC4T3f(ColCtrlr_UpdateData *data, unsigned int i, unsigned int j, VEC4 *moveA, VEC4 *moveB, float radius);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void CollisionController_EntityCollision__FP19ColCtrlr_UpdateDataUi(ColCtrlr_UpdateData *data, unsigned int count)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < count; i++) {
        CollisionEntry *a = data[i].entry;

        if (a->flags & 2) {
            continue;
        }
        for (j = i + 1; j < count; j++) {
            CollisionEntry *b = data[j].entry;

            if (!(b->flags & 2)) {
                const VEC4 *posA = &a->moby->pos;
                const VEC4 *posB = &b->moby->pos;
                VEC2 delta = { posB->x - posA->x, posB->z - posA->z };
                float radius = data[i].radius + data[j].radius;
                float distanceSquared = delta.x * delta.x + delta.y * delta.y;

                if (distanceSquared < radius * radius) {
                    VEC4 moveA;
                    VEC4 moveB;

                    Subtract(&moveA, posA, &data[i].pos);
                    Subtract(&moveB, posB, &data[j].pos);
                    if (data[i].entry->vtable->isChasing(data[i].entry->moby)
                        || data[j].entry->vtable->isChasing(data[j].entry->moby)) {
                        CollisionController_ChasingCollision__FP14CollisionEntryT0P4VEC2ff(a, b, &delta, distanceSquared, radius);
                    } else {
                        CollisionController_IdleCollision__FP19ColCtrlr_UpdateDataUiUiP4VEC4T3f(data, i, j, &moveA, &moveB, radius);
                    }
                }
            }
        }
    }
}
