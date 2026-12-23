/* func_L01_05E918 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills two vectors with the low and high extents of a shape. Type 5 defers
 * to a helper; types 0 and 4 derive the extents from the shape's horizontal
 * length plus its radius fields.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_080E90.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int type_00;
    Vec3 v_04;
    char pad_10[4];
    float f_14;
    float f_18;
} Shape;

extern float sqrtf(float x);
extern void func_L01_05E7C0(Vec3 *lo, Vec3 *hi, Vec3 *v, float *f);

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_L01_05E918(Vec3 *lo, Vec3 *hi, Shape *s)
{
    switch (s->type_00) {
    case 5:
        func_L01_05E7C0(lo, hi, &s->v_04, &s->f_14);
        break;
    case 0: {
        Vec3 *v;
        float a;
        float r;

        v = &s->v_04;
        a = s->f_14;
        r = sqrtf(v->x * v->x + v->z * v->z) + a;
        Set(lo, -r, v->y - a, -r);
        Set(hi, r, v->y + a, r);
        break;
    }
    case 4: {
        Vec3 *v;
        float a;
        float b;
        float r;

        v = &s->v_04;
        a = s->f_14;
        b = s->f_18;
        r = sqrtf(v->x * v->x + v->z * v->z) + a;
        Set(lo, -r, v->y - a, -r);
        Set(hi, r, v->y + a + b, r);
        break;
    }
    }
}
