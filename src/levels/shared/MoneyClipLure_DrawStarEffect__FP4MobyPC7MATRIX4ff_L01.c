/* MoneyClipLure_DrawStarEffect__FP4MobyPC7MATRIX4ff -- 576 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws five small star cards on a circle around the given matrix; each one
 * bobs up and down along a cubic curve, a fifth of a cycle after the last.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;    /* 0x00 */
    VEC4 forward;  /* 0x10 */
    VEC4 up;       /* 0x20 */
    VEC4 pos;      /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;
} Moby;

extern const VEC3 G_AtVector;
extern unsigned int D_L01_003B2518;
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void *DRAW_Draw2DCard__FPC4VEC3UiffUiif(const VEC3 *pos, unsigned int material, float w, float h, unsigned int color, int unused, float angle);

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ float WrapRef(float t, const float *low, const float *high)
{
    if (t < *low) {
        t = *high - (*low - t);
    } else if (t > *high) {
        t = t - *high + *low;
    }
    return t;
}

static __inline__ float Wrap(float t, float low, float high)
{
    return WrapRef(t, &low, &high);
}

static __inline__ float Cubic(float t, float a, float b, float c, float d)
{
    float t2 = t * t;

    return a * t2 * t + b * t2 + c * t + d;
}

static __inline__ float Bob(float t, float height)
{
    return Cubic(t, 0.0f, -1.0f, 1.0f, 1.0f) * height;
}

void MoneyClipLure_DrawStarEffect__FP4MobyPC7MATRIX4ff(Moby *self, const MATRIX4 *m, float spread, float phase)
{
    VEC3 dir;
    VEC3 pos;
    float radius = spread + 0.5f;
    unsigned int i;

    VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, &G_AtVector, (VEC3 *)&self->matrix.forward, phase * 0.2f * 6.28318548f);
    for (i = 0; i < 5; i++) {
        float t;

        AddScaled(&pos, (const VEC3 *)&m->pos, &dir, radius);
        t = Wrap(phase + i * 0.2f, 0.0f, 1.0f);
        pos.y += Bob(t, 0.5f) - 0.25f;
        DRAW_Draw2DCard__FPC4VEC3UiffUiif(&pos, D_L01_003B2518, 0.1f, 0.1f, 0xFF0088FF, 0, 0.0f);
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&dir, &dir, (VEC3 *)&self->matrix.forward, 1.2566371f);
    }
}
