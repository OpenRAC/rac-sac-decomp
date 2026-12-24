/* TangleVine_UpdateMatrix__FP4Moby -- 820 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Points the vine at the object it holds and stretches it to reach that far.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

typedef struct VineState {
    struct Moby *target;            /* 0x00 */
    MATRIX3 orientation;            /* 0x04 */
} VineState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    struct VineState *state;            /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern void MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4(MATRIX4 *out, const MATRIX3 *a, const MATRIX4 *b);

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

/* Makes a vector one unit long and returns the length it had. */
static __inline__ float Normalize(VEC4 *v)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float inverse;

    if (length2 < 9.5367431640625e-07f) {
        return 0.0f;
    }
    length = sqrtf(length2);
    inverse = 1.0f / length;
    Scale(v, inverse);
    return length;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void TangleVine_UpdateMatrix__FP4Moby(Moby *self)
{
    VineState *state = self->state;

    if (state->target != 0) {
        float stretch;
        float limit;
        float length;
        float width;

        Subtract(&self->matrix.forward, &state->target->matrix.pos, &self->matrix.pos);
        self->matrix.forward.y += 0.1f;
        length = Normalize(&self->matrix.forward);
        Cross(&self->matrix.right, &G_UpVector, &self->matrix.forward);
        Normalize(&self->matrix.right);
        Cross(&self->matrix.up, (const VEC3 *)&self->matrix.forward, &self->matrix.right);
        stretch = length * 0.25f;
        limit = 1.0f;
        Scale(&self->matrix.forward, stretch);
        width = *Min(&limit, &stretch);
        Scale(&self->matrix.right, width);
        Scale(&self->matrix.up, width);
        MatrixMul__FP7MATRIX4PC7MATRIX3PC7MATRIX4(&self->matrix, &state->orientation, &self->matrix);
    }
}
