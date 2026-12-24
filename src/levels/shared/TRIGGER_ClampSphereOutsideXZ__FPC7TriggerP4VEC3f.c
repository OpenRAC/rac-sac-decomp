/* TRIGGER_ClampSphereOutsideXZ__FPC7TriggerP4VEC3f -- 1216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere out of a box or cylinder trigger, on the ground plane only.
 * Returns 0 when it did not touch; otherwise the number of the side it left by for
 * a box, and 1 for a cylinder. As in the retail code, the extents and the overlap
 * each pass through a second vector on their way, and the extents, the overlap and
 * the direction are zeroed by memset before both of their fields are written.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Trigger {
    char pad_00[4];
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Trigger;

extern void *memset(void *dst, int value, unsigned int size);
extern float sqrtf(float x);
extern float fabsf(float x);
extern const VEC3 G_AtVector;
extern const VEC3 G_LeftVector;

#define VEC2_SET(v, a, b) ((v).x = (a), (v).y = (b))

static __inline__ float NormalizeXZ(VEC2 *out, const VEC4 *in)
{
    float length = sqrtf(in->x * in->x + in->z * in->z);
    float scale = 1.0f / length;

    out->x = scale * in->x;
    out->y = scale * in->z;
    return length;
}

static __inline__ void GetAxes(VEC2 *out, const Trigger *trigger, VEC2 *right, VEC2 *forward)
{
    VEC2 extent;

    memset(&extent, 0, sizeof(extent));
    extent.x = NormalizeXZ(right, &trigger->localToWorld.row[0]);
    extent.y = NormalizeXZ(forward, &trigger->localToWorld.row[2]);
    *out = extent;
}

static __inline__ void GetDepth(VEC2 *out, const VEC2 *reach, const VEC2 *local)
{
    VEC2 depth;

    memset(&depth, 0, sizeof(depth));
    depth.x = reach->x - fabsf(local->x);
    depth.y = reach->y - fabsf(local->y);
    *out = depth;
}

static __inline__ float Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

static __inline__ void Push(VEC3 *pos, const VEC2 *axis, float amount)
{
    pos->x += axis->x * amount;
    pos->z += axis->y * amount;
}

static __inline__ void PushRadial(VEC3 *pos, const MATRIX4 *world, const VEC2 *right, const VEC2 *forward,
                                  const VEC2 *reach, const VEC2 *dir)
{
    float x = reach->x * dir->x;
    float y;

    pos->x = world->row[3].x + right->x * x;
    pos->z = world->row[3].z + right->y * x;
    y = reach->y * dir->y;
    pos->x += forward->x * y;
    pos->z += forward->y * y;
}

static __inline__ int IsNearZero(float value)
{
    return fabsf(value) <= 0.00001f;
}

int TRIGGER_ClampSphereOutsideXZ__FPC7TriggerP4VEC3f(const Trigger *trigger, VEC3 *pos, float radius)
{
    VEC2 right;
    VEC2 forward;
    VEC2 extent;
    VEC2 axes;
    const MATRIX4 *world = &trigger->localToWorld;

    GetAxes(&axes, trigger, &right, &forward);
    extent = axes;
    {
        VEC2 delta;
        VEC2 local;
        VEC2 reach;

        delta.x = pos->x - trigger->localToWorld.row[3].x;
        delta.y = pos->z - trigger->localToWorld.row[3].z;
        local.x = Dot(&right, &delta);
        local.y = Dot(&forward, &delta);
        reach = extent;
        reach.x += radius;
        reach.y += radius;

        switch (trigger->shape) {
        case 0: {
            VEC2 depth;
            int side;
            VEC2 overlap;

            GetDepth(&overlap, &reach, &local);
            depth = overlap;

            if (depth.x <= 0.0f)
                return 0;
            if (depth.y <= 0.0f)
                return 0;
            if (depth.x < depth.y) {
                if (local.x >= 0.0f) {
                    Push(pos, &right, depth.x);
                    side = 2;
                } else {
                    Push(pos, &right, -depth.x);
                    side = 1;
                }
            } else {
                if (local.y >= 0.0f) {
                    Push(pos, &forward, depth.y);
                    side = 6;
                } else {
                    Push(pos, &forward, -depth.y);
                    side = 5;
                }
            }
            return side;
        }
        case 2: {
            VEC2 dir;
            VEC2 unit;
            float lengthSq;
            unsigned char centered;

            memset(&dir, 0, sizeof(dir));
            VEC2_SET(dir, local.x / reach.x, local.y / reach.y);
            unit = dir;
            lengthSq = unit.x * unit.x + unit.y * unit.y;
            if (lengthSq >= 1.0f)
                return 0;
            centered = IsNearZero(lengthSq);
            if (centered) {
                const VEC3 *axis = reach.y < reach.x ? &G_AtVector : &G_LeftVector;

                dir.x = axis->x;
                dir.y = axis->z;
            } else {
                float scale = 1.0f / sqrtf(lengthSq);

                dir.x = scale * unit.x;
                dir.y = scale * unit.y;
            }
            PushRadial(pos, world, &right, &forward, &reach, &dir);
            return 1;
        }
        }
    }
    return 0;
}
