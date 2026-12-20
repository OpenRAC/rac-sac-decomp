/* GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a spawn position and direction from a volume: a fixed point and
 * direction, or a random angle within a swept arc transformed into the world.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_0FFB58.c.
 */
extern int rand(void);
extern float sqrtf(float);

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mat {
    unsigned char pad00[0x18];
    Vec3 v18;
} Mat;

typedef struct GCSENEMY_VolumeHeader {
    int type;
    union {
        struct {
            Vec3 v04;
            Vec3 v10;
        } m0;
        struct {
            float lo;
            float hi;
            float spread;
            Vec3 base;
        } m1;
    } u;
} GCSENEMY_VolumeHeader;

extern Mat D_L24_003A3078[];

extern void VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(Vec3 *out, Vec3 *base, float angle);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(Vec3 *out, Mat *m, Vec3 *in);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(Vec3 *out, Mat *m, Vec3 *in);

static __inline__ unsigned char Vec3Normalize(Vec3 *dst, Vec3 *src)
{
    float d2 = src->x * src->x + src->y * src->y + src->z * src->z;

    if (d2 < 9.5367431640625e-07f) {
        return 0;
    }
    {
        float inv = 1.0f / sqrtf(d2);
        dst->x = inv * src->x;
        dst->y = inv * src->y;
        dst->z = inv * src->z;
    }
    return 1;
}

static __inline__ void Vec3Neg(Vec3 *dst, Vec3 *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(Vec3 *out0, Vec3 *out1, GCSENEMY_VolumeHeader *src, float t)
{
    switch (src->type) {
    case 0:
        *out0 = src->u.m0.v04;
        *out1 = src->u.m0.v10;
        break;
    case 1:
        {
            float base = (src->u.m1.hi - src->u.m1.lo) * t + src->u.m1.lo;
            float neg = -src->u.m1.spread;
            float span = src->u.m1.spread - neg;
            float ang = base + (neg + span * ((float)rand() * 4.656612873077393e-10f));
            Vec3 tmp;
            Vec3 norm;
            Mat *m;

            if (ang > 3.1415927410125732f) {
                ang -= 6.2831854820251465f;
            } else if (ang < -3.1415927410125732f) {
                ang += 6.2831854820251465f;
            }

            m = D_L24_003A3078;
            VEC_RotateVec3AroundZ__FP4VEC3PC4VEC3f(&tmp, &src->u.m1.base, ang);
            VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(out0, m, &tmp);
            if (Vec3Normalize(&norm, &tmp)) {
                VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(out1, m, &norm);
            } else {
                Vec3Neg(out1, &m->v18);
            }
        }
        break;
    }
}
