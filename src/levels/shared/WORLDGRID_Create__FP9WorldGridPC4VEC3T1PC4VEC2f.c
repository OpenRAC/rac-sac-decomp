/* WORLDGRID_Create__FP9WorldGridPC4VEC3T1PC4VEC2f -- 344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a grid's bounds and cell factors from two corners and a cell size.
 * Then stores the extents and the scale factors that convert between grid
 * cells, height and fixed-size units.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_094FD0.c.
 */

struct Pair094FD0 {
    float x;
    float y;
};
struct Box094FD0 {
    int cnt_00[2];
    float a_08[3];
    float b_14[3];
    float d_20[3];
    struct Pair094FD0 p_2C;
    float v_34[2];
    float f_3C;
    float f_40;
    float f_44;
    float f_48;
    float f_4C;
    float f_50;
    float f_54;
    float f_58;
    float f_5C;
};

extern void func_L01_069ED0(float f, float *lo, float *hi, float *inv, int *cnt, float *c, float *d, float *h);

void WORLDGRID_Create__FP9WorldGridPC4VEC3T1PC4VEC2f(struct Box094FD0 *o, float *p1, float *p2, struct Pair094FD0 *pr, float f)
{
    float *a;
    float *b;
    float *c;
    float *d;

    a = o->a_08;
    b = o->b_14;
    c = o->v_34;
    func_L01_069ED0(f, a, b, c, o->cnt_00, p1, p2, (float *)pr);
    o->f_3C = c[0] * 0.5f;
    o->f_40 = c[1] * 0.5f;
    d = o->d_20;
    d[0] = b[0] - a[0];
    d[1] = b[1] - a[1];
    d[2] = b[2] - a[2];
    o->p_2C = *pr;
    o->f_5C = f;
    o->f_44 = o->v_34[0] * 512.0f;
    o->f_4C = o->v_34[1] * 512.0f;
    o->f_48 = 4096.0f / (o->b_14[1] - o->a_08[1]);
    o->f_54 = (o->b_14[1] - o->a_08[1]) * 0.000244140625f;
    o->f_50 = o->p_2C.x * 0.001953125f;
    o->f_58 = o->p_2C.y * 0.001953125f;
}
