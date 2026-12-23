/* VehicleObstacle_AvoidTrigger__FPC7TriggerP4VEC3PC4VEC3 -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a target point to the nearest side of the trigger that lies ahead in the
 * given direction; returns 0 when no side does.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct FlatVec {
    float x, z;
} FlatVec;

typedef struct Trigger {
    int unk_00;
    VEC3 right;                             /* 0x04 */
    int pad_10;
    VEC3 up;                                /* 0x14 */
    int pad_20;
    VEC3 forward;                           /* 0x24 */
    int pad_30;
    VEC3 pos;                               /* 0x34 */
} Trigger;

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int VehicleObstacle_AvoidTrigger__FPC7TriggerP4VEC3PC4VEC3(const Trigger *trigger, VEC3 *target, const VEC3 *direction)
{
    VEC3 sides[4];
    unsigned int i;
    const VEC3 *nearest = 0;
    float nearestDistance = 1.0e30f;

    Add(&sides[0], &trigger->pos, &trigger->forward);
    Add(&sides[1], &trigger->pos, &trigger->right);
    Sub(&sides[2], &trigger->pos, &trigger->forward);
    Sub(&sides[3], &trigger->pos, &trigger->right);
    for (i = 0; i < 4; i++) {
        const VEC3 *side = &sides[i];
        FlatVec offset;

        offset.x = side->x - target->x;
        offset.z = side->z - target->z;
        if (!(offset.x * direction->x + offset.z * direction->z < 0.0f)) {
            float distance = offset.x * offset.x + offset.z * offset.z;

            if (distance < nearestDistance) {
                nearestDistance = distance;
                nearest = side;
            }
        }
    }
    if (nearest == 0)
        return 0;
    Copy(target, nearest);
    return 1;
}
