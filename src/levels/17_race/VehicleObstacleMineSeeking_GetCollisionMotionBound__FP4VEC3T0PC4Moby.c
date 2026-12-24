/* VehicleObstacleMineSeeking_GetCollisionMotionBound__FP4VEC3T0PC4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the box around every place the mine can reach while it moves along its
 * forward direction: its collision box, grown by both ends of the motion.
 * The original fills min with the mine's position and overwrites it with max
 * before any read; both copies are kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MineSeekingParams {
    float backward;                         /* 0x00 */
    float forward;                          /* 0x04 */
} MineSeekingParams;

typedef struct Moby {
    VEC3 forward;                           /* 0x00 */
    char pad_0C[0x24];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    MineSeekingParams *params;              /* 0x54 */
} Moby;

extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void MinMax(VEC3 *min, VEC3 *max, const VEC3 *a, const VEC3 *b)
{
    if (b->x > a->x) {
        min->x = a->x;
        max->x = b->x;
    } else {
        min->x = b->x;
        max->x = a->x;
    }
    if (b->y > a->y) {
        min->y = a->y;
        max->y = b->y;
    } else {
        min->y = b->y;
        max->y = a->y;
    }
    if (b->z > a->z) {
        min->z = a->z;
        max->z = b->z;
    } else {
        min->z = b->z;
        max->z = a->z;
    }
}

int VehicleObstacleMineSeeking_GetCollisionMotionBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby)
{
    const MineSeekingParams *params = moby->params;
    VEC3 front __attribute__((aligned(16)));
    VEC3 back __attribute__((aligned(16)));
    VEC3 low __attribute__((aligned(16)));
    VEC3 high __attribute__((aligned(16)));

    Copy(min, &moby->pos);
    Copy(min, max);
    Scale(&front, &moby->forward, params->forward);
    Scale(&back, &moby->forward, -params->backward);
    MinMax(&low, &high, &front, &back);
    MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(min, max, moby);
    Add(max, max, &high);
    Add(min, min, &low);
    return 1;
}
