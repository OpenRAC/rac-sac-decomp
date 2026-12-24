/* GadgetBotHelm_Find__FPC4VEC3fT0f -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the first helm lying on the ground within a squared distance of a point
 * and within a cone around a direction, or returns null.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 right;                     /* 0x00 */
    float pad_0C;
    VEC3 forward;                   /* 0x10 */
    float pad_1C;
    VEC3 up;                        /* 0x20 */
    float pad_2C;
    VEC3 pos;                       /* 0x30 */
    float pad_3C;
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x40];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    unsigned int numMobys;          /* 0x3C */
} MobyType;

extern MobyType *D_L20_002069F4;
extern float sqrtf(float x);
extern int GadgetBotHelm_IsInOnGround__FP4Moby(Moby *self);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void Normalize(VEC3 *v, float epsilon)
{
    float length2 = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(length2 < epsilon)) {
        float length = sqrtf(length2);
        float scale = 1.0f / length;

        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

Moby *GadgetBotHelm_Find__FPC4VEC3fT0f(const VEC3 *pos, float maxDistance2, const VEC3 *direction, float minCosine)
{
    unsigned int i;

    for (i = 0; i < D_L20_002069F4->numMobys; i++) {
        Moby *helm = &D_L20_002069F4->mobys[i];

        if (GadgetBotHelm_IsInOnGround__FP4Moby(helm)) {
            VEC3 toHelm;

            if (DistanceSquared(pos, &helm->matrix.pos) > maxDistance2)
                continue;
            Sub(&toHelm, &helm->matrix.pos, pos);
            Normalize(&toHelm, 9.5367432e-07f);
            if (Dot(&toHelm, direction) >= minCosine)
                return helm;
        }
    }
    return 0;
}
