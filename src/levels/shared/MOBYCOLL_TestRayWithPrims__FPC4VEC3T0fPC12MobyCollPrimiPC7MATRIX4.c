/* MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4 -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_020188.c (commit 3470a58cb).
 */

typedef struct {
    int type;
    float s[9];
} Shape;

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *out, float *vec, float *s);
extern int TestRayWithSphere__FPC4VEC3T0fT0f(int a, int b, float scale, float r2, float *dir);
extern int TestRayWithCapsuleUp__FPC4VEC3T0fT0ff(int a, int b, float scale, float r, float h, float *dir);
extern int IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(float *out, int a, int b, float scale, float *dir, float *param, float *v, float *v4, float *v8, float len2);

int MOBYCOLL_TestRayWithPrims__FPC4VEC3T0fPC12MobyCollPrimiPC7MATRIX4(float scale, int a, int b, Shape *items, int n, float *v)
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
            if (TestRayWithSphere__FPC4VEC3T0fT0f(a, b, scale, r * r, tmp))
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
            if (TestRayWithCapsuleUp__FPC4VEC3T0fT0ff(a, b, scale, f, g, tmp))
                return 1;
            break;
        }
        case 5:
            s = items->s + 4;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, items->s);
            if ((unsigned char)IntersectRayWithUniformOBB__FPfPC4VEC3T1fT1N41f(tmp + 4, a, b, scale, tmp, s, v, v + 4, v + 8, lenq))
                return 1;
            break;
        }
    }
    return 0;
}
