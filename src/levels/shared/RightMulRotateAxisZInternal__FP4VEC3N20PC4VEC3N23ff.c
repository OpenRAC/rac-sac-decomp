/* RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Rotates the x/y pair of three vectors by the sine/cosine pair into three
 * outputs.
 */

typedef struct {
    float x, y, z;
} Vec3;

void RightMulRotateAxisZInternal__FP4VEC3N20PC4VEC3N23ff(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c)
{
    float x0 = i0->x;
    float y0 = i0->y;
    float x1 = i1->x;
    float y1 = i1->y;
    float x2 = i2->x;
    float y2 = i2->y;

    o0->x = x0 * c - y0 * s;
    o0->y = x0 * s + y0 * c;
    o1->x = x1 * c - y1 * s;
    o1->y = x1 * s + y1 * c;
    o2->x = x2 * c - y2 * s;
    o2->y = x2 * s + y2 * c;
}
