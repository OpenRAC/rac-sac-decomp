/* GCS_RailUpdate__Fv -- 488 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the player's space along the rail, ends the level at the last point and
 * turns the world smoothly towards the rail's direction.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct DVEC3 {
    double x;
    double y;
    double z;
} DVEC3;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct GCS_CurvePoint {
    char pad_00[0x2C];
    float duration;                     /* 0x2C */
    char pad_30[0x08];
} GCS_CurvePoint;

typedef struct GCS_Curve {
    GCS_CurvePoint *points;             /* 0x00 */
    int count;                          /* 0x04 */
    int unk_08;                         /* 0x08 */
} GCS_Curve;

typedef struct GCS_CurveInterpolator {
    int index;                          /* 0x00 */
    float t;                            /* 0x04 */
} GCS_CurveInterpolator;

typedef struct GCS_Rail {
    GCS_Curve curve;                    /* 0x00 */
    GCS_CurveInterpolator position;     /* 0x0C */
} GCS_Rail;

typedef struct GCS {
    char pad_00[0x18];
    int result;                         /* 0x18 */
    unsigned char stopped;              /* 0x1C */
} GCS;

extern GCS g_gcs;
extern GCS_Rail D_L24_0035EE7C;
extern int D_L24_003A2EB8;
extern float D_L24_003A2EF8[];
extern MATRIX3 D_L24_003A3078;

extern void GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(GCS_CurveInterpolator *position, const GCS_Curve *curve, float distance, int loop, int clamp);
extern void GCSUTIL_EvalCurve__FP5DVEC3P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator(DVEC3 *pos, VEC3 *forward, VEC3 *up, const GCS_Curve *curve, const GCS_CurveInterpolator *position);
extern void MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(VEC3 *value, float *velocity, const VEC3 *target, float stiffness, float damping);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void GCSWORLD_SetOrigin__FPC5DVEC3b(const DVEC3 *origin, int stopped);
extern void GCSWORLD_RotateSpace__FPC7MATRIX3(const MATRIX3 *rotation);

static __inline__ VEC3 *Row(MATRIX3 *m, int i)
{
    return &m->row[i];
}

static __inline__ void CopyVec(VEC3 *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ int IsAtEnd(const GCS_CurveInterpolator *position, const GCS_Curve *curve)
{
    return position->index == curve->count - 2
        && position->t >= curve->points[position->index].duration;
}

static __inline__ void LookAlong(MATRIX3 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], forward);
    CopyVec(&m->row[2], forward);
}

void GCS_RailUpdate__Fv(void)
{
    float speed = 60.0f * (1.0f / 25.0f);
    float stopped = g_gcs.stopped || D_L24_003A2EB8;
    const GCS_Curve *curve;
    DVEC3 origin;
    VEC3 target;
    VEC3 up;
    MATRIX3 space;
    VEC3 forward;

    if (stopped != 0.0f)
        speed = 0.0f;
    curve = &D_L24_0035EE7C.curve;
    if (speed != 0.0f)
        GCSUTIL_MoveCurveInterpolator__FP21GCS_CurveInterpolatorPC9GCS_CurvefbT3(&D_L24_0035EE7C.position, curve, speed, 0, 1);
    if (speed > 0.0f) {
        unsigned char atEnd = IsAtEnd(&D_L24_0035EE7C.position, curve);

        if (atEnd) {
            g_gcs.result = -1;
            return;
        }
    }
    GCSUTIL_EvalCurve__FP5DVEC3P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator(&origin, &target, &up, curve, &D_L24_0035EE7C.position);
    forward = *Row(&D_L24_003A3078, 2);
    MU_DampedSpringSlerp3D__FP4VEC3PfPC4VEC3ff(&forward, D_L24_003A2EF8, &target, 10.0f * (1.0f / 25.0f), 0.716531f);
    LookAlong(&space, &forward);
    GCSWORLD_SetOrigin__FPC5DVEC3b(&origin, stopped != 0.0f);
    GCSWORLD_RotateSpace__FPC7MATRIX3(&space);
}
