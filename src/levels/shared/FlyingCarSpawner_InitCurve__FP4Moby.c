/* FlyingCarSpawner_InitCurve__FP4Moby -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the spawner's path into Hermite segments with scaled tangents and resets the
 * per-point flags.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Cubic3D {
    float coef[12];
} Cubic3D;

typedef struct Curve {
    int unk_00;
    VEC4 *points; /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount; /* 0x14 */
} Curve;

typedef struct SpawnerParams {
    Curve *curve;  /* 0x00 */
    float tension; /* 0x04 */
} SpawnerParams;

typedef struct SpawnerState {
    char pad_00[0x4C];
    int segmentCount; /* 0x4C */
    int unk_50;
    Cubic3D *segments;     /* 0x54 */
    unsigned char *free;   /* 0x58 */
    unsigned char *passed; /* 0x5C */
} SpawnerState;

typedef struct Moby {
    char pad_00[0x54];
    SpawnerParams *params; /* 0x54 */
    SpawnerState *state;   /* 0x58 */
} Moby;

extern void MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(Cubic3D *out, const VEC3 *start, const VEC3 *startTangent,
                                                      const VEC3 *end, const VEC3 *endTangent);

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SubPoint(VEC3 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetVec3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void ScaleVec3(VEC3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void FlyingCarSpawner_InitCurve__FP4Moby(Moby *moby)
{
    SpawnerParams *params = moby->params;
    SpawnerState *state = moby->state;
    Curve *curve = params->curve;
    VEC3 start;
    VEC3 end;
    VEC3 startTangent;
    int i;
    int k;

    for (i = 1; i < curve->pointCount - 1; i++) {
        VEC3 endTangent;

        CopyPoint(&start, &curve->points[i]);
        CopyPoint(&end, &curve->points[i + 1]);
        SubPoint(&startTangent, &start, &curve->points[i - 1]);
        SubVec3(&endTangent, &end, &start);
        ScaleVec3(&startTangent, params->tension);
        ScaleVec3(&endTangent, params->tension);
        MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(&state->segments[i], &start, &startTangent, &end, &endTangent);
    }
    {
        VEC3 endTangent;

        CopyPoint(&start, &curve->points[0]);
        CopyPoint(&end, &curve->points[1]);
        SetVec3(&startTangent, 0.0f, 0.0f, 0.0f);
        SubVec3(&endTangent, &end, &start);
        ScaleVec3(&startTangent, params->tension);
        ScaleVec3(&endTangent, params->tension);
        MU_CalcHermiteCubic__FP7Cubic3DPC4VEC3N31(&state->segments[0], &start, &startTangent, &end, &endTangent);
    }
    state->segmentCount = curve->pointCount - 1;
    for (k = 0; k < curve->pointCount; k++) {
        state->passed[k] = 0;
        state->free[k] = 1;
    }
}
