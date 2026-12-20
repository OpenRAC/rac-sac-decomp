/* MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4 -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020388.c (commit 3470a58cb).
 */

typedef struct {
    int type;
    float s[9];
} Shape;

typedef struct {
    float x;
} Head;

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *out, float *v, float *s);
extern int TestDownRayWithSphere__FPC4VEC3fT0f(Head *a, float x, float *out, float r);
extern int TestDownRayWithCapsuleUp__FPC4VEC3fT0ff(Head *a, float x, float *out, float f, float g);
extern int IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(float *out, Head *a, float x, float *tmp, float *s, float *v0, float *v1, float *v2, float lenq);

int MOBYCOLL_TestDownRayWithPrims__FPC4VEC3fPC12MobyCollPrimiPC7MATRIX4(Head *a, Shape *items, int n, float *v, float x)
{
    float tmp[8];
    float lenq = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    Shape *end = items + n;

    for (; items != end; items++) {
        float *s;

        switch (items->type) {
        case 0: {
            float r;

            s = items->s;
            r = s[4] * sqrtf(lenq);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, s);
            if (TestDownRayWithSphere__FPC4VEC3fT0f(a, x, tmp, r * r))
                return 1;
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
            if (TestDownRayWithCapsuleUp__FPC4VEC3fT0ff(a, x, tmp, f, g))
                return 1;
            break;
        }
        case 5:
            s = items->s + 4;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, items->s);
            if ((unsigned char)IntersectDownRayWithUniformOBB__FPfPC4VEC3fT1N41f(tmp + 4, a, x, tmp, s, v, v + 4, v + 8, lenq))
                return 1;
            break;
        }
    }
    return 0;
}
