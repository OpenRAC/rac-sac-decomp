/* MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4 -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01F3B0.c (commit 3470a58cb).
 */

typedef struct {
    int type;
    float s[9];
} Shape;

typedef struct {
    float x;
    float y;
    float z;
} Pt;

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *out, float *v, float *s);
extern int TestSphereWithCapsuleUp__FPC4VEC3fT0ff(Pt *a, float r1, float r2, float h, float *b);
extern int TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(Pt *a, float *tmp, float *s, float *v0, float *v1, float *v2, float x2, float lenq);

int MOBYCOLL_TestSphereWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(float x, Pt *a, Shape *items, int n, float *v)
{
    float tmp[4];
    float lenq;
    Shape *end;
    float *s;
    float r;
    float f;
    float g;
    float q;
    float d;
    int t;

    lenq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    end = items + n;
    for (; items != end; items++) {
        switch (items->type) {
        case 0:
            s = items->s;
            r = s[4] * sqrtf(lenq);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, s);
            d = (x + r) * (x + r);
            t = (tmp[0] - a->x) * (tmp[0] - a->x) + (tmp[1] - a->y) * (tmp[1] - a->y) + (tmp[2] - a->z) * (tmp[2] - a->z) < d;
            if ((unsigned char)t) {
                return 1;
            }
            break;
        case 4:
            s = items->s;
            q = sqrtf(lenq);
            f = s[4] * q;
            g = s[5] * q;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, s);
            if (TestSphereWithCapsuleUp__FPC4VEC3fT0ff(a, x, f, g, tmp) != 0) {
                return 1;
            }
            break;
        case 5:
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, items->s);
            if ((unsigned char)TestSphereWithUniformOBBCE__FPC4VEC3fT0N40f(a, tmp, items->s + 4, v, v + 4, v + 8, x * x, lenq) != 0) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
