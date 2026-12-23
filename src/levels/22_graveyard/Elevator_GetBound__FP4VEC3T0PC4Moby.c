/* Elevator_GetBound__FP4VEC3T0PC4Moby -- 548 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the corners of the box the elevator can reach: the ends of its path,
 * a little enlarged, moved by the offset of its collision centre.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Curve {
    int field_00;
    VEC4 *points;                           /* 0x04 */
} Curve;

typedef struct ElevatorParams {
    const Curve *path;                      /* 0x00 */
} ElevatorParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x18];
    ElevatorParams *params;                 /* 0x54 */
} Moby;

extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *center, const Moby *moby);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->x + b->x, a->y + b->y, a->z + b->z);
}

int Elevator_GetBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby)
{
    ElevatorParams *params = moby->params;
    VEC3 center;
    VEC3 offset;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby))
        return 0;
    CopyVector(min, &center);
    CopyVector(max, &center);
    Subtract(&offset, &center, &moby->pos);
    if (params->path != 0) {
        const VEC4 *start = &params->path->points[0];
        const VEC4 *end = &params->path->points[1];

        if (start->x >= end->x) {
            max->x = start->x + 0.1f;
            min->x = end->x - 0.1f;
        } else {
            max->x = end->x + 0.1f;
            min->x = start->x - 0.1f;
        }
        if (start->y >= end->y) {
            max->y = start->y + 0.1f;
            min->y = end->y - 0.1f;
        } else {
            max->y = end->y + 0.1f;
            min->y = start->y - 0.1f;
        }
        if (start->z >= end->z) {
            max->z = start->z + 0.1f;
            min->z = end->z - 0.1f;
        } else {
            max->z = end->z + 0.1f;
            min->z = start->z - 0.1f;
        }
    }
    Add(max, max, &offset);
    Add(min, min, &offset);
    return 1;
}
