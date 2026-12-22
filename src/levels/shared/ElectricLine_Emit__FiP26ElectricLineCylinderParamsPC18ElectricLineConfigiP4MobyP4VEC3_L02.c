/* ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3 -- 708 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits electric arcs between the two ends of a cylinder: every arc starts at a random point
 * around the far end and stops at a random point around the near end. The near points are
 * written to the given table when there is one, so that other effects can follow the arcs.
 */

typedef struct { float x, y, z; } VEC3;
extern int rand(void);
typedef struct Moby Moby;
typedef struct ElectricLineConfig ElectricLineConfig;

/* The cylinder around which the arcs are drawn. */
typedef struct ElectricLineCylinderParams {
    VEC3 origin;                            /* 0x00 */
    VEC3 axis;                              /* 0x0C */
    VEC3 side;                              /* 0x18 */
    float length;                           /* 0x24 */
    float minStartRadius;                   /* 0x28 */
    float maxStartRadius;                   /* 0x2C */
    float minEndRadius;                     /* 0x30 */
    float maxEndRadius;                     /* 0x34 */
} ElectricLineCylinderParams;

/* One arc. */
typedef struct ElectricLineEmitParams {
    VEC3 end;                               /* 0x00 */
    VEC3 start;                             /* 0x0C */
    float scale;                            /* 0x18 */
} ElectricLineEmitParams;

extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(int system, ElectricLineEmitParams *params, const ElectricLineConfig *config, Moby *moby);

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

/* The point at the given distance along a direction. */
static __inline__ void PointAlong(VEC3 *out, const VEC3 *origin, const VEC3 *direction, float distance)
{
    out->x = origin->x + direction->x * distance;
    out->y = origin->y + direction->y * distance;
    out->z = origin->z + direction->z * distance;
}

/* Same, for a direction that is replaced by the point. */
static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    float x = a->x + b->x * scale;
    float y = a->y + b->y * scale;
    float z = a->z + b->z * scale;

    out->x = x;
    out->y = y;
    out->z = z;
}

void ElectricLine_Emit__FiP26ElectricLineCylinderParamsPC18ElectricLineConfigiP4MobyP4VEC3(int system, ElectricLineCylinderParams *cylinder, const ElectricLineConfig *config, int count, Moby *moby, VEC3 *points)
{
    VEC3 far;
    VEC3 end;
    VEC3 start;
    int i;

    PointAlong(&far, &cylinder->origin, &cylinder->axis, cylinder->length);
    for (i = 0; i < count; i++) {
        ElectricLineEmitParams params;

        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&end, &cylinder->side, &cylinder->axis, RandomRange(-3.14159265f, 3.14159265f));
        AddScaled(&end, &far, &end, RandomRange(cylinder->minEndRadius, cylinder->maxEndRadius));
        VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&start, &cylinder->side, &cylinder->axis, RandomRange(-3.14159265f, 3.14159265f));
        AddScaled(&start, &cylinder->origin, &start, RandomRange(cylinder->minStartRadius, cylinder->maxStartRadius));
        if (points) {
            CopyVec3(&points[i], &start);
        }
        CopyVec3(&params.start, &start);
        CopyVec3(&params.end, &end);
        params.scale = 1.0f;
        ElectricLine_Emit__FiP22ElectricLineEmitParamsPC18ElectricLineConfigP4Moby(system, &params, config, moby);
    }
}
