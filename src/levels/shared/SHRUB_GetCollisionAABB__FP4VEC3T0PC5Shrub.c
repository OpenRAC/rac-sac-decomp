/* SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub -- 392 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the box around the collision sphere of a shrub in world space.
 * Returns 0 when the shrub has no collision data.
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

typedef struct ShrubCollision {
    char pad_00[0x5C];
    VEC3 center;                    /* 0x5C */
    float radius;                   /* 0x68 */
} ShrubCollision;

typedef struct ShrubType {
    char pad_00[8];
    ShrubCollision *collision;      /* 0x08 */
} ShrubType;

typedef struct Shrub {
    MATRIX4 matrix;                 /* 0x00 */
    ShrubType *type;                /* 0x40 */
} Shrub;

/* The largest and the smallest float: the bounds of an empty box. */
extern const float D_L01_00298548;
extern const float D_L01_0029854C;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ const float *Max(const float *a, const float *b)
{
    return *b > *a ? b : a;
}

/* Grows a box so that it also holds another box. */
static __inline__ void MergeBox(VEC3 *min, VEC3 *max, const VEC3 *boxMin, const VEC3 *boxMax)
{
    min->x = *Min(&boxMin->x, &min->x);
    min->y = *Min(&boxMin->y, &min->y);
    min->z = *Min(&boxMin->z, &min->z);
    max->x = *Max(&boxMax->x, &max->x);
    max->y = *Max(&boxMax->y, &max->y);
    max->z = *Max(&boxMax->z, &max->z);
}

static __inline__ void SetAll(VEC3 *v, float value)
{
    v->x = value;
    v->y = value;
    v->z = value;
}

static __inline__ void AddScalar(VEC3 *out, const VEC3 *v, float value)
{
    out->x = value + v->x;
    out->y = value + v->y;
    out->z = value + v->z;
}

int SHRUB_GetCollisionAABB__FP4VEC3T0PC5Shrub(VEC3 *min, VEC3 *max, const Shrub *shrub)
{
    const ShrubCollision *collision = shrub->type->collision;

    if (collision != 0) {
        VEC3 center;
        VEC3 boxMin;
        VEC3 boxMax;

        SetAll(min, D_L01_00298548);
        SetAll(max, D_L01_0029854C);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&center, &shrub->matrix, &collision->center);
        AddScalar(&boxMin, &center, -collision->radius);
        AddScalar(&boxMax, &center, collision->radius);
        MergeBox(min, max, &boxMin, &boxMax);
        return 1;
    }
    return 0;
}
