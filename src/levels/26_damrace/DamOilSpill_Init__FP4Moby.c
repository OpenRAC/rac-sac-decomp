/* DamOilSpill_Init__FP4Moby -- 328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets an oil spill up: places its three damage spheres in the world, scaled by
 * the length of the forward axis, and remembers where the spill lies.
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
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Sphere {
    VEC3 pos;                       /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct OilSpillState {
    Sphere spheres[3];              /* 0x00 */
    struct Moby *creator;           /* 0x30 */
    VEC3 lastPos;                   /* 0x34 */
} OilSpillState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    OilSpillState *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

extern const Sphere D_L26_002371A0[3];
extern float sqrtf(float x);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

int DamOilSpill_Init__FP4Moby(Moby *self)
{
    OilSpillState *state = self->state;
    float scale = Length((const VEC3 *)&self->matrix.row[2]);
    unsigned char i;

    for (i = 0; i < 3; i++) {
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&state->spheres[i].pos, &self->matrix, &D_L26_002371A0[i].pos);
        state->spheres[i].radius = D_L26_002371A0[i].radius * scale;
    }
    state->creator = 0;
    CopyVector(&state->lastPos, (const VEC3 *)&self->matrix.row[3]);
    self->flags |= 0x4000000;
    self->flags &= ~0x2000000;
    return 1;
}
