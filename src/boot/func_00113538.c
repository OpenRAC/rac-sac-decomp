/* func_00113538 -- 356 bytes.
 *
 * Tells whether three matrix rows have the same length and are perpendicular to
 * each other, within a small tolerance.
 *
 * Adapted from rac-sac-decomp src/levels/shared/VEC_IsMatrixUniformOrthogonalInternal__FPC4VEC3N20.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

typedef struct {
    int value;
} Bool;

static __inline__ Bool IsNearZero(float value, float tolerance)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= tolerance;
    return result;
}

int func_00113538(const VEC3 *right, const VEC3 *up, const VEC3 *forward)
{
    float lengthSq = Dot(right, right);
    float tolerance = lengthSq * 0.001f;

    if (!IsNearZero(Dot(up, up) - lengthSq, 0.02f).value) {
        return 0;
    }
    if (!IsNearZero(Dot(forward, forward) - lengthSq, 0.02f).value) {
        return 0;
    }
    if (!IsNearZero(Dot(right, up), tolerance).value) {
        return 0;
    }
    if (!IsNearZero(Dot(right, forward), tolerance).value) {
        return 0;
    }
    return IsNearZero(Dot(up, forward), tolerance).value;
}
