/* JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3 -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point of the round arena that lies in none of the forbidden triggers.
 * After ten failures the position of the player is taken.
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


void JackOfAllTrades_RandomPointInArena__FP4MobyP4VEC3(Moby *self, VEC3 *out)
{
    const JackParams *params = self->params;
    const Arena *arena = params->arena;
    const Moby *holes = params->holes;
    float radius = arena->radius;
    VEC3 center;
    int i;

    center.x = arena->center.x;
    center.z = arena->center.z;
    center.y = self->pos.y;
    for (i = 0; i < 10; i++) {
        VEC2 offset;

        RandomInCircle(&offset, radius);
        out->x = center.x + offset.x;
        out->y = center.y;
        out->z = center.z + offset.z;
        if (holes == 0 || !TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(holes, out))
            return;
    }
    out->x = g_pActivePlayer->pos.x;
    out->z = g_pActivePlayer->pos.z;
    out->y = self->pos.y;
}
