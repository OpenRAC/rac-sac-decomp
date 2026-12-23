/* TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1 -- 984 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a point that lies inside a trigger out to its nearest side, seen from above. Returns the
 * side of a box trigger that was used, 1 for a cylinder, or 0 if the point was outside.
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
    char pad_00[4];
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    char pad_84[4];
    unsigned char shape;            /* 0x88 */
} Trigger;

extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void TransformXZ(float *outX, float *outZ, const MATRIX4 *m, float x, float z)
{
    *outX = x * m->row[0][0] + z * m->row[2][0] + m->row[3][0];
    *outZ = x * m->row[0][2] + z * m->row[2][2] + m->row[3][2];
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ const VEC3 *Row(const MATRIX4 *m, int i)
{
    return (const VEC3 *)m->row[i];
}

/* The one-byte result of a C++ predicate. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNearZero(float value)
{
    Bool result;

    result.value = fabsf(value) <= 0.00001f;
    return result;
}

static __inline__ int IsInsideBox(float x, float z)
{
    return x > -0.9999f && x < 0.9999f && z > -0.9999f && z < 0.9999f;
}

static __inline__ int IsInsideCircle(float distanceSq)
{
    return distanceSq < 0.9999f;
}

int TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(const Trigger *trigger, float *x, float *z)
{
    struct {
        float x;
        float z;
    } local;
    const MATRIX4 *matrix;
    int side;

    matrix = &trigger->worldToLocal;
    TransformXZ(&local.x, &local.z, matrix, *x, *z);
    switch (trigger->shape) {
    case 0:
        side = IsInsideBox(local.x, local.z);
        if (side) {
            float lengthX = Length(Row(&trigger->localToWorld, 0));
            float lengthZ = Length(Row(&trigger->localToWorld, 2));
            float nearest = lengthX * (local.x + 1.0f);
            float distance;

            side = 1;
            distance = lengthX * (1.0f - local.x);
            if (distance < nearest) {
                nearest = distance;
                side = 2;
            }
            distance = lengthZ * (local.z + 1.0f);
            if (distance < nearest) {
                nearest = distance;
                side = 5;
            }
            distance = lengthZ * (1.0f - local.z);
            if (distance < nearest) {
                side = 6;
            }
            switch (side) {
            case 1:
                local.x = -1.0f;
                break;
            case 2:
                local.x = 1.0f;
                break;
            case 5:
                local.z = -1.0f;
                break;
            case 6:
                local.z = 1.0f;
                break;
            }
        }
        break;
    case 2: {
        float distanceSq = local.x * local.x + local.z * local.z;

        side = IsInsideCircle(distanceSq);
        if (side) {
            if (IsNearZero(distanceSq).value) {
                local.x = 1.0f;
                local.z = 0.0f;
            } else {
                float scale = 1.0f / sqrtf(distanceSq);

                local.x *= scale;
                local.z *= scale;
            }
        }
        break;
    }
    case 1:
    default:
        return 0;
    }
    if (side) {
        matrix = &trigger->localToWorld;
        TransformXZ(x, z, matrix, local.x, local.z);
    }
    return side;
}
