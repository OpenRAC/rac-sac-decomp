/* CutCam2_PathSetup__FP4Moby -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a cut camera at the start of its path, facing along the first segment
 * in the horizontal plane, and resets the path-following state.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct Curve {
    int count;
    VEC4 *points;               /* 0x04 */
} Curve;

typedef struct CutCam2Params {
    char pad_00[0x08];
    Curve *path;                /* 0x08 */
} CutCam2Params;

typedef struct CutCam2State {
    char pad_00[0x21];
    unsigned char pathDone;     /* 0x21 */
    char pad_22[0x12];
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
extern const VEC3 G_UpVector;

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (lengthSq < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

static __inline__ void NormalizeXZ(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void SubtractXZ(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

void CutCam2_PathSetup__FP4Moby(Moby *moby)
{
    CutCam2State *state = moby->state;
    CutCam2Params *params = moby->params;

    state->yaw = 0.0f;
    state->yawSpeed = 0.0f;
    Copy((VEC3 *)&moby->pos, (VEC3 *)&params->path->points[0]);
    SubtractXZ((VEC3 *)&moby->forward, &params->path->points[1], &params->path->points[0]);
    moby->forward.y = 0.0f;
    NormalizeXZ((VEC3 *)&moby->forward);
    Add(&state->pathTarget, (VEC3 *)&params->path->points[0], (VEC3 *)&moby->forward);
    Cross((VEC3 *)&moby->right, &G_UpVector, (VEC3 *)&moby->forward);
    moby->right.w = 0.0f;
    Normalize((VEC3 *)&moby->right);
    Cross((VEC3 *)&moby->up, (VEC3 *)&moby->forward, (VEC3 *)&moby->right);
    moby->up.w = 0.0f;
    state->pathIndex = 1;
    state->pathDone = 0;
}
