/* MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4 -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_01FD30.c (commit 3470a58cb).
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
extern int IntersectDownRayWithSphere__FPfP4VEC3PC4VEC3fT2f(Head *a, int b, int c, float *out, float x, float r);
extern int IntersectDownRayWithCapsuleUp__FPfP4VEC3PC4VEC3fT2ff(Head *a, int b, int c, float *out, float x, float y, float z);
extern int IntersectDownRayWithUniformOBB__FPfP4VEC3PC4VEC3fT2N42f(Head *a, int b, int c, float *out, float *s, float *v0, float *v1, float *v2,
                       float x, float r);

int MOBYCOLL_CollideDownRayWithPrims__FPfP4VEC3PC4VEC3PC12MobyCollPrimiPC7MATRIX4(Head *a, int b, int c, Shape *items, int n, float *v)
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
            if (IntersectDownRayWithSphere__FPfP4VEC3PC4VEC3fT2f(a, b, c, tmp, a->x, r * r))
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
            if (IntersectDownRayWithCapsuleUp__FPfP4VEC3PC4VEC3fT2ff(a, b, c, tmp, a->x, f, g))
                result = 1;
            break;
        }
        case 5:
            s = items->s + 4;
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(tmp, v, items->s);
            if ((unsigned char)IntersectDownRayWithUniformOBB__FPfP4VEC3PC4VEC3fT2N42f(a, b, c, tmp, s, v, v + 4, v + 8, a->x, lenq))
                result = 1;
            break;
        }
    }
    return result;
}
