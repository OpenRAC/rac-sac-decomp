/* TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3 -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point is inside a trigger. In the trigger's own space, the trigger is
 * a cube, a sphere or a cylinder of size one.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    float row[4][4];                /* 0x00 */
} MATRIX4;

typedef struct Trigger {
    char pad_00[0x44];
    MATRIX4 worldToLocal;           /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Trigger;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix,
                                                     const VEC3 *in);

int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point)
{
    VEC3 local;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &trigger->worldToLocal, point);
    switch (trigger->shape) {
    case 0:
        return -1.0f <= local.x && local.x <= 1.0f && -1.0f <= local.y && local.y <= 1.0f
               && -1.0f <= local.z && local.z <= 1.0f;
    case 1:
        return local.x * local.x + local.y * local.y + local.z * local.z <= 1.0f;
    case 2:
        return -1.0f <= local.y && local.y <= 1.0f
               && local.x * local.x + local.z * local.z <= 1.0f;
    }
    return 0;
}
