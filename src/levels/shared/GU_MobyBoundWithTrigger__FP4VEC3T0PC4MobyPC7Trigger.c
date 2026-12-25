/* GU_MobyBoundWithTrigger__FP4VEC3T0PC4MobyPC7Trigger -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gets the box of a trigger grown on all sides by the distance between an object's
 * position and its collision center. Returns 0 when the object has no center.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;             /* 0x30 */
} Moby;

struct Trigger;

extern float sqrtf(float x);
extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *out, const Moby *moby);
extern void TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(const struct Trigger *trigger, VEC3 *min, VEC3 *max);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int GU_MobyBoundWithTrigger__FP4VEC3T0PC4MobyPC7Trigger(VEC3 *min, VEC3 *max, const Moby *moby,
                                                        const struct Trigger *trigger)
{
    VEC3 center;
    float radius;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, moby))
        return 0;
    Subtract(&center, &center, &moby->pos);
    radius = Length(&center);
    TRIGGER_GetAABB__FPC7TriggerP4VEC3T1(trigger, min, max);
    min->x -= radius;
    min->y -= radius;
    min->z -= radius;
    max->x += radius;
    max->y += radius;
    max->z += radius;
    return 1;
}
