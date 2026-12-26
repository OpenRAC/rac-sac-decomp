/* TRIGGER_ClampCircleInsideXZ__FPC7TriggerP4VEC3f -- 652 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps a circle of the given radius inside a box trigger, seen from above. The position is moved back
 * along the axes of the box; returns whether it was already inside. Other kinds of trigger are not
 * checked and give 1.
 * The retail code also clears the size of the box before it computes it, and copies it three times on
 * the stack.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Trigger {
    int field_00;
    VEC4 row[4];              /* 0x04 */
    char pad_44[0x44];
    unsigned char kind;             /* 0x88 */
} Trigger;

extern float sqrtf(float x);

static __inline__ float LengthXZ(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

/* Stores the direction of a row of the matrix, seen from above, and returns its length. The retail code
   stores the two components in a different order for each axis. */
static __inline__ float NormalizeXAxis(VEC2 *out, const VEC4 *v)
{
    float length = LengthXZ(v);
    float inv = 1.0f / length;
    float x = inv * v->x;
    float z = inv * v->z;

    out->y = z;
    out->x = x;
    return length;
}

static __inline__ float NormalizeZAxis(VEC2 *out, const VEC4 *v)
{
    float length = LengthXZ(v);
    float inv = 1.0f / length;

    out->x = inv * v->x;
    out->y = inv * v->z;
    return length;
}

static __inline__ void GetAxes(VEC2 *out, const Trigger *trigger, VEC2 *axisX, VEC2 *axisZ)
{
    VEC2 size = { 0.0f, 0.0f };

    size.x = NormalizeXAxis(axisX, &trigger->row[0]);
    size.y = NormalizeZAxis(axisZ, &trigger->row[2]);
    *out = size;
}

int TRIGGER_ClampCircleInsideXZ__FPC7TriggerP4VEC3f(const Trigger *trigger, VEC3 *pos, float radius)
{
    int inside = 1;

    if (trigger->kind == 0) {
        VEC2 axisX;
        VEC2 axisZ;
        VEC2 size;
        VEC2 result;

        GetAxes(&result, trigger, &axisX, &axisZ);
        size = result;
        {
            VEC2 delta;
            VEC2 proj;
            VEC2 limit;
            float boundX;
            float boundZ;
            float x;
            float z;

            delta.x = pos->x - trigger->row[3].x;
            delta.y = pos->z - trigger->row[3].z;
            proj.x = axisX.x * delta.x + axisX.y * delta.y;
            proj.y = axisZ.x * delta.x + axisZ.y * delta.y;
            limit = size;
            boundX = limit.x - radius;
            limit.y -= radius;
            limit.x = boundX;
            x = proj.x;
            if (boundX < x || x < (boundX = -boundX)) {
                x = boundX - x;
                pos->x += axisX.x * x;
                pos->z += axisX.y * x;
                inside = 0;
            }
            z = proj.y;
            boundZ = limit.y;
            if (boundZ < z || z < (boundZ = -boundZ)) {
                boundZ = boundZ - z;
                pos->x += axisZ.x * boundZ;
                pos->z += axisZ.y * boundZ;
                inside = 0;
            }
        }
    }
    return inside;
}
