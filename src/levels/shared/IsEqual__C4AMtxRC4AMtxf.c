/* IsEqual__C4AMtxRC4AMtxf -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the four rows (x, y and z) of two matrices agree within a
 * tolerance.
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec3;

typedef struct {
    AVec3 row[4];
} AMtx;

typedef struct {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float epsilon)
{
    Bool near;

    near.value = __builtin_fabsf(a - b) < epsilon;
    return near;
}

static __inline__ Bool IsEqualRow(const AVec3 *expected, const AVec3 *v, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsNear(v->x, expected->x, epsilon).value && IsNear(v->y, expected->y, epsilon).value
        && IsNear(v->z, expected->z, epsilon).value)
        equal.value = 1;
    return equal;
}

Bool IsEqual__C4AMtxRC4AMtxf(const AMtx *self, const AMtx *other, float epsilon)
{
    Bool equal;

    equal.value = 0;
    if (IsEqualRow(&other->row[0], &self->row[0], epsilon).value
        && IsEqualRow(&other->row[1], &self->row[1], epsilon).value
        && IsEqualRow(&other->row[2], &self->row[2], epsilon).value)
        equal = IsEqualRow(&other->row[3], &self->row[3], epsilon);
    return equal;
}
