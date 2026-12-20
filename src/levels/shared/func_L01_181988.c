/* func_L01_181988 -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the azimuth and elevation of a transformed direction: the dot
 * products of the direction with the three rows of the 3x3 matrix at +0x5F8
 * give the azimuth's atan2 inputs and the elevation's asin input; the
 * azimuth goes to *a1 and the negated elevation to *a2.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/levels/shared/LEVEL_01_068C28.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad[0x20];
    VEC3 v;
} Other;

typedef struct {
    char pad[0x5F8];
    VEC3 r[3];
} Obj;

extern float atan2f(float, float);
extern float asinf(float);

void func_L01_181988(Obj *o, float *a1, float *a2, Other *s)
{
    VEC3 *v = &s->v;
    VEC3 *r0 = &o->r[0];
    VEC3 *r1 = &o->r[1];
    VEC3 *r2 = &o->r[2];
    float a = v->x * r0->x + v->y * r0->y + v->z * r0->z;
    float b = v->x * r1->x + v->y * r1->y + v->z * r1->z;
    float c = v->x * r2->x + v->y * r2->y + v->z * r2->z;

    *a1 = atan2f(a, c);
    *a2 = -asinf(b);
}
