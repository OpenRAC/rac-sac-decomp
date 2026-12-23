/* VEC_IsMatrixUniformOrthogonalInternal__FPC4VEC3N20 -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether three matrix rows have the same length and are perpendicular to
 * each other, within a small tolerance.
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
    unsigned char value;
} Bool;

static __inline__ Bool IsNearZero(float value, float tolerance)
{
    Bool result;

    result.value = __builtin_fabsf(value) <= tolerance;
    return result;
}

unsigned char VEC_IsMatrixUniformOrthogonalInternal__FPC4VEC3N20(const VEC3 *right, const VEC3 *up, const VEC3 *forward)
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
