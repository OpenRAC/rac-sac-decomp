/* GCS_RailReset__Fv -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the camera walker at the start of the stored rail segment, samples the
 * position and direction there, builds the view axes from the direction and
 * resets the camera to that pose. It also clears one word of the level state.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/MOBYS/GCS/GCS/LEVEL_15_0F64E8.c.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    double x;
    double y;
    double z;
} Position;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
} Axes;

typedef struct {
    void *segments;
    int count;
    int w_08;
} Path;

typedef struct {
    int index;
    float distance;
} Walker;

typedef struct {
    char pad_00[4];
    Path path;
    Walker walker;
    int rail_18;
    char pad_1C[0x44080 - 0x1C];
    int w_44080;
} Mission;

extern Mission g_gcs;

extern void GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(Walker *walker, int index);
extern void GCSUTIL_EvalCurve__FP5DVEC3P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator(Position *position, Vec3 *forward, Vec3 *up, Path *path, Walker *walker);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *right, Vec3 *up, const Vec3 *forward);
extern void GCSWORLD_Reset__FPC5DVEC3PC7MATRIX3(Position *position, Axes *axes);

static __inline__ void SetForward(Axes *axes, const Vec3 *direction)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&axes->right, &axes->up, direction);
    axes->forward.x = direction->x;
    axes->forward.y = direction->y;
    axes->forward.z = direction->z;
}

void GCS_RailReset__Fv(void)
{
    Position position;
    Vec3 forward;
    Vec3 up;
    Axes axes;
    Path *path = &g_gcs.path;

    GCSUTIL_ResetCurveInterpolator__FP21GCS_CurveInterpolatori(&g_gcs.walker, g_gcs.rail_18);
    GCSUTIL_EvalCurve__FP5DVEC3P4VEC3T1PC9GCS_CurvePC21GCS_CurveInterpolator(&position, &forward, &up, path, &g_gcs.walker);
    SetForward(&axes, &forward);
    GCSWORLD_Reset__FPC5DVEC3PC7MATRIX3(&position, &axes);
    g_gcs.w_44080 = 0;
}
