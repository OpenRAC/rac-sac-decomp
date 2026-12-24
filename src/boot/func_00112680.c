/* func_00112680 -- 124 bytes.
 *
 * A function of the boot executable at 0x00112680; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Rotates the x/y pair of three vectors by a sine and cosine into three outputs.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_1292E0.c.
 */
typedef struct {
    float x, y, z;
} Vec3;

void func_00112680(Vec3 *o0, Vec3 *o1, Vec3 *o2, Vec3 *i0, Vec3 *i1, Vec3 *i2, float s, float c)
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
