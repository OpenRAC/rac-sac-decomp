/* JackOfAllTrades_RandomPointInArenaAwayFromPosAndEdge__FP4MobyP4VEC3PC4VEC3f -- 640 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point of the arena that keeps a distance from the edge and twice that
 * distance from a position, outside the forbidden triggers. After ten failures it takes the
 * point at the edge of the allowed circle opposite to the position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct Arena {
    char pad_00[0x2C];
    float radius;               /* 0x2C */
    char pad_30[4];
    VEC3 center;                /* 0x34 */
} Arena;

typedef struct JackParams {
    char pad_00[0x10];
    Arena *arena;               /* 0x10 */
    char pad_14[4];
    struct Moby *holes;         /* 0x18 */
} JackParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    JackParams *params;         /* 0x54 */
} Moby;

extern const VEC3 G_AtVector;
extern int rand(void);
extern float sqrtf(float x);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers, const VEC3 *pos);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * (rand() * (1.0f / 2147483648.0f));
}

static __inline__ void RandomInCircle(VEC2 *out, float radius)
{
    float half;

    out->z = RandomRange(-radius, radius);
    half = sqrtf(radius * radius - out->z * out->z);
    out->x = RandomRange(-half, half);
}


static __inline__ void Normalize(VEC2 *out, const VEC2 *v, const VEC3 *fallback)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 9.5367431640625e-7f) {
        out->x = fallback->x;
        out->z = fallback->z;
    } else {
        float scale = 1.0f / sqrtf(square);
        out->x = scale * v->x;
        out->z = scale * v->z;
    }
}

void JackOfAllTrades_RandomPointInArenaAwayFromPosAndEdge__FP4MobyP4VEC3PC4VEC3f(Moby *self, VEC3 *out, const VEC3 *avoid, float distance)
{
    const JackParams *params = self->params;
    const Arena *arena = params->arena;
    const Moby *holes = params->holes;
    float radius = arena->radius - distance;
    float minDist = distance * 2.0f;
    float minDistSq = minDist * minDist;
    VEC3 center;
    VEC2 offset;
    int i;

    center.x = arena->center.x;
    center.z = arena->center.z;
    center.y = self->pos.y;
    for (i = 0; i < 10; i++) {
        float dx;
        float dz;

        RandomInCircle(&offset, radius);
        out->x = center.x + offset.x;
        out->y = center.y;
        out->z = center.z + offset.z;
        dx = avoid->x - out->x;
        dz = avoid->z - out->z;
        if (dx * dx + dz * dz < minDistSq)
            continue;
        if (holes == 0 || !TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(holes, out))
            return;
    }
    offset.x = center.x - avoid->x;
    offset.z = center.z - avoid->z;
    Normalize(&offset, &offset, &G_AtVector);
    out->x = center.x + offset.x * radius;
    out->y = center.y;
    out->z = center.z + offset.z * radius;
}
