/* MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby -- 564 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Attaches an object to a mover and stores its matrix relative to the mover.
 * The inverse is computed by the cheapest method the mover's scale allows.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;
typedef struct { VEC3 row[4]; } MATRIX43;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;                     /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;                        /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
} Moby;

typedef struct MoverConfig {
    float range;                            /* 0x00 */
    unsigned int interval;                  /* 0x04 */
    unsigned int mask;                      /* 0x08 */
    unsigned int value;                     /* 0x0C */
    unsigned char destroyWithMover;         /* 0x10 */
    unsigned char rigidOnly;                /* 0x11 */
    unsigned char search;                   /* 0x12 */
} MoverConfig;

typedef struct MoverMoby {
    Moby *mover;                            /* 0x00 */
    MATRIX43 moverMatrix;                   /* 0x04 */
    MATRIX43 localMatrix;                   /* 0x34 */
    unsigned int searchFrame;               /* 0x64 */
    Moby *moby;                             /* 0x68 */
    const MoverConfig *config;              /* 0x6C */
} MoverMoby;

extern void VEC_CopyMat__FP8MATRIX43PC7MATRIX4(MATRIX43 *out, const MATRIX4 *in);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintInvertibleEnum(MATRIX4 *out, const MATRIX4 *in, int hint);
extern void MatrixMul__FP8MATRIX43PC7MATRIX4T1(MATRIX43 *out, const MATRIX4 *a, const MATRIX4 *b);

static __inline__ float LengthSquared(const VEC4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 { unsigned char value; } Bool8;

static __inline__ unsigned char NearlyEqual(float a, float b, float eps)
{
    Bool8 equal;

    equal.value = 1;
    if (!(__builtin_fabsf(a - b) <= eps)) {
        equal.value = 0;
    }
    return equal.value;
}

void MOVERMOBY_SetMoverMoby__FP9MoverMobyP4Moby(MoverMoby *self, Moby *mover)
{
    MATRIX4 inverse;

    if (self->mover == mover) {
        return;
    }
    if ((mover->type->info->flags & self->config->mask) == self->config->value) {
        float lengthX = LengthSquared(&mover->matrix.row[0]);
        float lengthY = LengthSquared(&mover->matrix.row[1]);
        float lengthZ = LengthSquared(&mover->matrix.row[2]);

        if (NearlyEqual(lengthX, 1.0f, 1e-5f) && NearlyEqual(lengthY, 1.0f, 1e-5f) && NearlyEqual(lengthZ, 1.0f, 1e-5f)) {
            VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&self->moverMatrix, &mover->matrix);
            self->mover = mover;
            VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, &mover->matrix, 0);
        } else if (self->config->rigidOnly) {
            self->mover = 0;
            return;
        } else {
            if (NearlyEqual(lengthX, lengthY, 1e-5f) && NearlyEqual(lengthX, lengthZ, 1e-5f)) {
                VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&self->moverMatrix, &mover->matrix);
                self->mover = mover;
                VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX425HintUniformOrthogonalEnum(&inverse, &mover->matrix, 0);
            } else {
                VEC_CopyMat__FP8MATRIX43PC7MATRIX4(&self->moverMatrix, &mover->matrix);
                self->mover = mover;
                VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX418HintInvertibleEnum(&inverse, &mover->matrix, 0);
            }
        }
        MatrixMul__FP8MATRIX43PC7MATRIX4T1(&self->localMatrix, &self->moby->matrix, &inverse);
    } else {
        self->mover = 0;
    }
}
