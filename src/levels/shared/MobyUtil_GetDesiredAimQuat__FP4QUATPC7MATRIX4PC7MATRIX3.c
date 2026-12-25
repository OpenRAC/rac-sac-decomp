/* MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3 -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Expresses the wanted basis in the space of the given matrix, normalizes its
 * three rows and converts the result to a quaternion.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX4 { float elements[16]; } MATRIX4;
typedef struct QUAT QUAT;

extern float sqrtf(float x);
extern void VEC_InvertMat3__FP7MATRIX3PC7MATRIX418HintInvertibleEnum(MATRIX3 *out, const MATRIX4 *m, int hint);
extern void VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(MATRIX3 *out, const MATRIX3 *a, const MATRIX3 *b);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *q, const MATRIX3 *m);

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

void MobyUtil_GetDesiredAimQuat__FP4QUATPC7MATRIX4PC7MATRIX3(QUAT *q, const MATRIX4 *m, const MATRIX3 *aim)
{
    MATRIX3 inverse;
    MATRIX3 local;

    VEC_InvertMat3__FP7MATRIX3PC7MATRIX418HintInvertibleEnum(&inverse, m, 0);
    VEC_MultiplyMatrix3__FP7MATRIX3PC7MATRIX3T1(&local, aim, &inverse);
    Normalize(&local.row[0]);
    Normalize(&local.row[1]);
    Normalize(&local.row[2]);
    Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(q, &local);
}
