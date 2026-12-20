/* MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4 -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01FF48.c (commit 3470a58cb).
 */

typedef struct {
    int type;
    float s[9];
} Shape;

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *out, float *v, float *s);
extern int IntersectRayWithSphere__FPfP4VEC3PC4VEC3T2fT2f(float *x, void *b, void *c, void *d, float *t, float xv, float rr);
extern int IntersectRayWithCapsuleUp__FPfP4VEC3PC4VEC3T2fT2ff(float *x, void *b, void *c, void *d, float *t, float xv, float f, float g);
extern int IntersectRayWithUniformOBB__FPfP4VEC3PC4VEC3T2fT2N42f(float *x, void *b, void *c, void *d, float *t, float *s, float *v0, float *v1, float *v2,
                       float xv, float lenq);

int MOBYCOLL_CollideRayWithPrims__FPfP4VEC3PC4VEC3T2fPC12MobyCollPrimiPC7MATRIX4(float *out, void *b, void *c, void *d, Shape *items, int n, float *v, float x)
{
    float tmp[4];
    float lenq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    Shape *end = items + n;
    int result = 0;

    for (; items != end; items++) {
        float *s;

        switch (items->type) {
        case 0: {
            float r;

            s = items->s;
            r = s[4] * sqrtf(lenq);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, s);
            if (IntersectRayWithSphere__FPfP4VEC3PC4VEC3T2fT2f(&x, b, c, d, tmp, x, r * r))
                result = 1;
            break;
        }
        case 4: {
            float f;
            float g;
            float q;

            s = items->s;
            q = sqrtf(lenq);
            f = s[4] * q;
            g = s[5] * q;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, s);
            if (IntersectRayWithCapsuleUp__FPfP4VEC3PC4VEC3T2fT2ff(&x, b, c, d, tmp, x, f, g))
                result = 1;
            break;
        }
        case 5:
            s = items->s + 4;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, items->s);
            if ((unsigned char)IntersectRayWithUniformOBB__FPfP4VEC3PC4VEC3T2fT2N42f(&x, b, c, d, tmp, s, v, v + 4, v + 8, x, lenq))
                result = 1;
            break;
        }
    }
    *out = x;
    return result;
}
