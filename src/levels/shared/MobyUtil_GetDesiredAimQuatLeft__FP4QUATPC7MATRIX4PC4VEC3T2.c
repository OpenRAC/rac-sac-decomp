/* MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2 -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds an orthonormal basis whose left axis is the given direction, with the
 * second vector as a guide, and gets the aim quaternion for it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { float elements[16]; } MATRIX4;
typedef struct QUAT QUAT;

extern float sqrtf(float x);
extern void MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3(QUAT *q, const MATRIX4 *m, const MATRIX3 *aim);

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = LengthSquared(v);

    if (!(lengthSquared < 9.53674316e-07f)) {
        float length = sqrtf(lengthSquared);

        Scale(v, 1.0f / length);
    }
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    Set(out, in->x, in->y, in->z);
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    Set(out, a->y * b->z - a->z * b->y, a->z * b->x - a->x * b->z, a->x * b->y - a->y * b->x);
}

void MobyUtil_GetDesiredAimQuatLeft__FP4QUATPC7MATRIX4PC4VEC3T2(QUAT *q, const MATRIX4 *m, const VEC3 *left, const VEC3 *up)
{
    MATRIX3 aim;

    Copy(&aim.row[0], left);
    Cross(&aim.row[2], left, up);
    Normalize(&aim.row[2]);
    Cross(&aim.row[1], &aim.row[2], &aim.row[0]);
    MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3(q, m, &aim);
}
