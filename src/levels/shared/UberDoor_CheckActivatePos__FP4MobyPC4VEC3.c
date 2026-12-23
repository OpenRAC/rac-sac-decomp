/* UberDoor_CheckActivatePos__FP4MobyPC4VEC3 -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position opens the door: within the squared radius around it,
 * if there is a radius, or inside its trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;

typedef struct UberDoorParams {
    char pad_00[8];
    Trigger *trigger;               /* 0x08 */
    float radiusSquared;            /* 0x0C */
} UberDoorParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 position;                  /* 0x30 */
    char pad_3C[0x18];
    UberDoorParams *params;         /* 0x54 */
} Moby;

extern float fabsf(float x);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger,
                                                        const VEC3 *point);

static __inline__ unsigned char IsNearZero(float value)
{
    if (!(fabsf(value) <= 0.00001f))
        return 0;
    return 1;
}

static __inline__ float DistanceSquaredXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

int UberDoor_CheckActivatePos__FP4MobyPC4VEC3(Moby *self, const VEC3 *position)
{
    UberDoorParams *params = self->params;
    float radiusSquared = params->radiusSquared;

    if (!IsNearZero(radiusSquared)) {
        if (DistanceSquaredXZ(position, &self->position) <= radiusSquared)
            return 1;
    }
    if (params->trigger != 0
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, position))
        return 1;
    return 0;
}
