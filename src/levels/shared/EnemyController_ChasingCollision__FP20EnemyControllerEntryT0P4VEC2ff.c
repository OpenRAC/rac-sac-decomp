/* EnemyController_ChasingCollision__FP20EnemyControllerEntryT0P4VEC2ff -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Separates two chasing enemies that overlap: the one farther from its
 * navigation target is pushed away, or the nearer one when that is blocked.
 */

typedef struct VEC2 {
    float x; /* 0x0 */
    float y; /* 0x4 */
} VEC2;

typedef struct VEC4 {
    float x; /* 0x0 */
    float y; /* 0x4 */
    float z; /* 0x8 */
    float w; /* 0xC */
} VEC4;

typedef struct Moby {
    char pad_00[0x20];
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
} Moby;

typedef struct Navigate {
    VEC2 target; /* 0x0 */
} Navigate;

typedef struct EnemyControllerEntry {
    Moby *moby;         /* 0x0 */
    Navigate *navigate; /* 0x4 */
} EnemyControllerEntry;

extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *navigate, const VEC4 *pos, int flag, float radius);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ float TargetOffset(VEC2 *offset, const EnemyControllerEntry *entry)
{
    memset(offset, 0, sizeof(*offset));
    offset->x = entry->navigate->target.x - entry->moby->pos.x;
    offset->y = entry->navigate->target.y - entry->moby->pos.z;
    return offset->x * offset->x + offset->y * offset->y;
}

void EnemyController_ChasingCollision__FP20EnemyControllerEntryT0P4VEC2ff(
    EnemyControllerEntry *a, EnemyControllerEntry *b, VEC2 *push, float distSq, float radius)
{
    VEC2 toTargetA;
    VEC2 toTargetB;
    VEC2 offset;
    VEC4 pos;
    EnemyControllerEntry *near;
    EnemyControllerEntry *far;
    float distA = TargetOffset(&toTargetA, a);
    float distB = TargetOffset(&toTargetB, b);

    if (distSq > 0.00001f) {
        float dist = sqrtf(distSq);
        float scale = (radius - dist) / dist;
        push->x *= scale;
        push->y *= scale;
    } else {
        const Moby *moby = a->moby;
        push->x = radius * moby->forward.x;
        push->y = radius * moby->forward.z;
    }

    if (distA < distB) {
        near = a;
        far = b;
        offset.x = push->x;
        offset.y = push->y;
    } else {
        near = b;
        far = a;
        offset.x = -push->x;
        offset.y = -push->y;
    }

    Copy(&pos, &far->moby->pos);
    pos.x += offset.x;
    pos.z += offset.y;
    if (!Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(far->navigate, &pos, 1, 0.75f)) {
        Copy(&pos, &near->moby->pos);
        pos.x -= offset.x;
        pos.z -= offset.y;
        if (Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(near->navigate, &pos, 1, 0.75f)) {
            Copy(&near->moby->pos, &pos);
            MOBY_Moved__FP4Moby(near->moby);
        }
    } else {
        Copy(&far->moby->pos, &pos);
        MOBY_Moved__FP4Moby(far->moby);
    }
}
