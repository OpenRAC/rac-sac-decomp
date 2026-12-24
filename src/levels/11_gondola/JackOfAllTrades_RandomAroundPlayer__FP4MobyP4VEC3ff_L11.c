/* JackOfAllTrades_RandomAroundPlayer__FP4MobyP4VEC3ff -- 592 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point within a radius of the player that stays inside the arena, less a
 * margin, and outside the forbidden triggers. A player beyond that limit gives the nearest
 * point on it; after ten failures the position of the player is taken.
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

extern Moby *g_pActivePlayer;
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


static __inline__ float LengthSq(const VEC2 *v)
{
    return v->x * v->x + v->z * v->z;
}

void JackOfAllTrades_RandomAroundPlayer__FP4MobyP4VEC3ff(Moby *self, VEC3 *out, float radius, float margin)
{
    const JackParams *params = self->params;
    const Arena *arena = params->arena;
    const Moby *holes = params->holes;
    float limit = arena->radius - margin;
    float limitSq = limit * limit;
    VEC2 center;
    VEC3 pos;
    VEC2 delta;
    float distSq;

    center.x = arena->center.x;
    center.z = arena->center.z;
    pos.x = g_pActivePlayer->pos.x;
    pos.z = g_pActivePlayer->pos.z;
    pos.y = self->pos.y;
    delta.x = pos.x - center.x;
    delta.z = pos.z - center.z;
    distSq = LengthSq(&delta);
    if (distSq > limitSq) {
        float scale = limit / sqrtf(distSq);

        out->x = center.x + delta.x * scale;
        out->y = pos.y;
        out->z = center.z + delta.z * scale;
    } else {
        int i;

        for (i = 0; i < 10; i++) {
            VEC2 offset;
            float dx;
            float dz;

            RandomInCircle(&offset, radius);
            out->x = pos.x + offset.x;
            out->y = pos.y;
            out->z = pos.z + offset.z;
            dx = center.x - out->x;
            dz = center.z - out->z;
            if (dx * dx + dz * dz > limitSq)
                continue;
            if (holes == 0 || !TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(holes, out))
                return;
        }
        out->x = pos.x;
        out->z = pos.z;
    }
}
