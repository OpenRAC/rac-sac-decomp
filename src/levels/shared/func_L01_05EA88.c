/* func_L01_05EA88 -- 332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the bounding box of a run of shapes. The second function grows an existing
 * box by a run of shapes placed by a matrix.
 */

/* One collision shape; only its size matters here. */
typedef struct Shape {
    char pad_00[0x28];
} Shape;

typedef struct VEC3 {
    float x, y, z;
} VEC3 __attribute__((aligned(16)));

struct MATRIX4;

extern void func_L01_05E918(VEC3 *min, VEC3 *max, const Shape *shape);
extern void func_L01_05EDC0(VEC3 *min, VEC3 *max, const Shape *shape, const struct MATRIX4 *matrix);
extern void MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(VEC3 *outMin, VEC3 *outMax, const VEC3 *minA, const VEC3 *maxA,
    const VEC3 *minB, const VEC3 *maxB);

void func_L01_05EA88(VEC3 *min, VEC3 *max, const Shape *shape, int count)
{
    const Shape *end = shape + count;
    VEC3 shapeMin;
    VEC3 shapeMax;

    if (shape == end) {
        return;
    }
    func_L01_05E918(min, max, shape);
    shape++;
    while (shape != end) {
        func_L01_05E918(&shapeMin, &shapeMax, shape);
        shape++;
        MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(min, max, min, max, &shapeMin, &shapeMax);
    }
}

void func_L01_05EB30(VEC3 *min, VEC3 *max, const Shape *shape, int count, const struct MATRIX4 *matrix)
{
    const Shape *end = shape + count;
    VEC3 shapeMin;
    VEC3 shapeMax;

    while (shape != end) {
        func_L01_05EDC0(&shapeMin, &shapeMax, shape, matrix);
        shape++;
        MergeAABBWithAABB__FP4VEC3T0PC4VEC3N32(min, max, min, max, &shapeMin, &shapeMax);
    }
}
