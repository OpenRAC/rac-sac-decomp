/* GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3 -- 920 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * When its third component exceeds 0.9 in size the direction becomes the
 * third axis; otherwise it becomes the second or first axis, whichever
 * component is larger, negated when needed, and the remaining axes come from
 * cross products with the reference third axis, one of them normalized.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_10B2B8.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Basis;

extern Basis D_L24_003A3078;

extern float fabsf(float x);
extern float sqrtf(float x);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(float *out, float *matrix, float *in, int flag);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *alternate);

static __inline__ void Copy(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Negate(Vec3 *out, Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(Vec3 *v)
{
    float length = sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
    float inverse = 1.0f / length;

    v->x = inverse * v->x;
    v->y = inverse * v->y;
    v->z = inverse * v->z;
}

void GCSLANCER_GetFacingMatrix__FP7MATRIX3PC4VEC3(Basis *out, Vec3 *direction)
{
    Vec3 local;
    Basis *reference = &D_L24_003A3078;

    VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC319HintOrthonormalEnum(&local.x, &reference->right.x, &direction->x, 0);
    if (fabsf(local.z) > 0.9f) {
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3N22(&out->right, &out->up, direction, &reference->up, &reference->right);
        Copy(&out->forward, direction);
        return;
    }
    if (fabsf(local.y) > fabsf(local.x)) {
        if (local.y < 0.0f) {
            Negate(&out->up, direction);
        } else {
            out->up = *direction;
        }
        Cross(&out->right, &reference->forward, &out->up);
        Normalize(&out->right);
    } else {
        if (local.x > 0.0f) {
            Negate(&out->right, direction);
        } else {
            out->right = *direction;
        }
        Cross(&out->up, &out->right, &reference->forward);
        Normalize(&out->up);
    }
    Cross(&out->forward, &out->right, &out->up);
}
