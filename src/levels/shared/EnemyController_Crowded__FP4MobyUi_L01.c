/* EnemyController_Crowded__FP4MobyUi -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether at least two other enemies of the controller stand within
 * four units of the given one.
 */

#define MAX_ENEMIES 12

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    void *state;                    /* 0x58 */
} Moby;

typedef struct EnemySlot {
    Moby *moby;                     /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;                        /* 0x20 */

typedef struct EnemyControllerContent {
    EnemySlot enemies[MAX_ENEMIES]; /* 0x00 */
} EnemyControllerContent;

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

int EnemyController_Crowded__FP4MobyUi(Moby *self, unsigned int index)
{
    EnemyControllerContent *content = self->state;
    unsigned int count = 0;
    const Moby *moby = content->enemies[index].moby;
    unsigned char i;

    for (i = 0; i < MAX_ENEMIES; i++) {
        if (i != index && content->enemies[i].moby != 0) {
            if (DistanceSquared(&content->enemies[i].moby->pos, &moby->pos) <= 16.0f) {
                count++;
                if (count >= 2)
                    return 1;
            }
        }
    }
    return 0;
}
