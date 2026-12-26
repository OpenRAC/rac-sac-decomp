/* IsScaled__C4AMtxf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the matrix carries a scale: returns 0 when all three axis
 * scales are within the tolerance of one, 1 otherwise.
 */

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

struct AMtx {
    float m[4][4];
};

extern const AVec3 _10AVec3Const$ONE;
extern AVec3 *CalcScale__C4AMtxR5AVec3(const struct AMtx *self, AVec3 *scale);
extern float fabsf(float x);

/* C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsNear(float a, float b, float tolerance)
{
    Bool near;

    near.value = fabsf(a - b) < tolerance;
    return near;
}

static __inline__ Bool IsNearVec3(const AVec3 *a, const AVec3 *b, float tolerance)
{
    Bool near;

    near.value = IsNear(a->x, b->x, tolerance).value && IsNear(a->y, b->y, tolerance).value
        && IsNear(a->z, b->z, tolerance).value;
    return near;
}

int IsScaled__C4AMtxf(const struct AMtx *self, float tolerance)
{
    AVec3 scale;

    CalcScale__C4AMtxR5AVec3(self, &scale);
    return !IsNearVec3(&scale, &_10AVec3Const$ONE, tolerance).value;
}
