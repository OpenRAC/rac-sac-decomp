/* Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb -- 336 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the camera towards its next path point and moves it along the patrol
 * curve; returns true when it reached a point where it has to stop.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[3];
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct CurvePoint {
    VEC3 pos;
    int stop; /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;
    CurvePoint *points; /* 0x04 */
} Curve;

typedef struct Lvl07CameraPvars {
    char pad_00[0x3C];
    const Curve *path;      /* 0x3C */
    unsigned char pingPong; /* 0x40 */
} Lvl07CameraPvars;

typedef struct Lvl07Camera_PatrolTempData {
    VEC3 target;     /* 0x00 */
    float turnSpeed; /* 0x0C */
    float turnAngle; /* 0x10 */
} Lvl07Camera_PatrolTempData;

typedef struct SpringParams {
    float unk_00[3];
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turnSpring; /* 0x0C */
    float speed;             /* 0x18 */
} NavigateParams;

extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
    MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
    VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *index, float speed, float scale, int reverse,
    VEC3 *velocity, float *distance, int flag);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height, unsigned int flags);

int Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb(
    const Lvl07CameraPvars *pvars, MATRIX4 *matrix, Lvl07Camera_PatrolTempData *temp, unsigned char *index,
    unsigned char *reverse, const NavigateParams *params, int damage)
{
    int stop = 0;
    unsigned char oldIndex = *index;

    if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
            matrix, &temp->turnSpeed, &temp->turnAngle, &temp->target, &params->turnSpring) > -0.1f) {
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(
                &matrix->pos, &temp->target, pvars->path, index, params->speed, 1.1f, *reverse, 0, 0, 1)
            && pvars->pingPong) {
            *reverse ^= 1;
            stop = 1;
        }
        if (oldIndex != *index && pvars->path->points[*index].stop) {
            stop = 1;
        }
        if (damage) {
            GU_DamageBreakables__FPC7MATRIX4ffUi(matrix, 0.75f, 0.75f, 0);
        }
    }
    return stop;
}
