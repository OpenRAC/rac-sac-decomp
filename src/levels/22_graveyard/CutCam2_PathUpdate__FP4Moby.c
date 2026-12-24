/* CutCam2_PathUpdate__FP4Moby -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a cut camera along its path and turns it towards the direction of
 * travel; returns true once the path is done and the camera faces that way.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Curve {
    int count;
    VEC4 *points;               /* 0x04 */
} Curve;

typedef struct SpringParams {
    float damping;
    float stiffness;
    float maxSpeed;
} SpringParams;

typedef struct CutCam2Params {
    char pad_00[0x08];
    Curve *path;                /* 0x08 */
} CutCam2Params;

typedef struct CutCam2State {
    char pad_00[0x21];
    unsigned char pathDone;     /* 0x21 */
    char pad_22[0x02];
    SpringParams spring;        /* 0x24 */
    float speed;                /* 0x30 */
    float yaw;                  /* 0x34 */
    float yawSpeed;             /* 0x38 */
    unsigned char pathIndex;    /* 0x3C */
    char pad_3D[0x03];
    VEC3 pathTarget;            /* 0x40 */
} CutCam2State;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x14];
    CutCam2Params *params;      /* 0x54 */
    CutCam2State *state;        /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern unsigned char GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *path, unsigned char *index, float speed, float smooth, int flat, VEC3 *direction, float *distance, int stopAtEnd);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *matrix, float *angle, float *angleSpeed, const VEC3 *direction, const SpringParams *spring);

typedef struct Bool { unsigned char value; } Bool;

static __inline__ void SubtractXZ(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void SetLengthXZ(VEC3 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ float DotXZ(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->z * b->z;
}

static __inline__ Bool IsNear(float a, float b)
{
    Bool result;

    result.value = __builtin_fabsf(a - b) <= 0.00001f;
    return result;
}

int CutCam2_PathUpdate__FP4Moby(Moby *moby)
{
    CutCam2State *state = moby->state;
    CutCam2Params *params = moby->params;
    VEC3 direction;

    if (!state->pathDone) {
        state->pathDone = GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &state->pathTarget, params->path, &state->pathIndex, state->speed, 1.2f, 1, &direction, 0, 0);
    } else {
        SubtractXZ(&direction, &params->path->points[state->pathIndex - 1], &params->path->points[state->pathIndex - 2]);
    }
    direction.y = 0.0f;
    SetLengthXZ(&direction, 1.0f);
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &state->yaw, &state->yawSpeed, &direction, &state->spring);
    if (state->pathDone && IsNear(DotXZ((VEC3 *)&moby->forward, &direction), 1.0f).value) {
        return 1;
    }
    return 0;
}
