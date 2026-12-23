/* PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf -- 536 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an object along the points of a curve: turns it towards the current
 * point, drives it forwards and keeps it on the floor. The next point is
 * taken once the current one is close. Returns 1 when the last one is
 * reached.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1CF9B0.c.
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
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 position;                  /* 0x30 */
} MATRIX4;

typedef struct PathFollow {
    float turnSpeed;                /* 0x00 */
    float floorHeight;              /* 0x04 */
    unsigned char point;            /* 0x08 */
} PathFollow;

typedef struct Curve {
    char pad_00[4];
    VEC4 *points;                   /* 0x04 */
    char pad_08[0xC];
    unsigned short pointCount;      /* 0x14 */
} Curve;

typedef struct PathFollowParams {
    char spring[0xC];               /* 0x00 */
    float speed;                    /* 0x0C */
} PathFollowParams;

extern float sqrtf(float x);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed,
    float *height, const VEC4 *direction, const PathFollowParams *params);

static __inline__ void SetDeltaXZ(VEC4 *out, const VEC4 *to, const VEC4 *from)
{
    out->y = 0.0f;
    out->w = 0.0f;
    out->x = to->x - from->x;
    out->z = to->z - from->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void CopyVec3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Gives a level vector of the given squared length a new length. */
static __inline__ void SetLengthXZ(VEC4 *v, float lengthSq, float newLength)
{
    if (!(lengthSq < 9.5367431640625e-07f)) {
        float length = sqrtf(lengthSq);

        lengthSq = newLength / length;
        v->x = lengthSq * v->x;
        v->z = lengthSq * v->z;
    }
}

int PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf(PathFollow *self,
    MATRIX4 *matrix, const Curve *curve, const PathFollowParams *params, float range)
{
    VEC4 direction;
    float distanceSq;
    float ahead;

    range = range * range;
    SetDeltaXZ(&direction, &curve->points[self->point], &matrix->position);
    distanceSq = direction.x * direction.x + direction.z * direction.z;
    ahead = distanceSq;
    if (distanceSq < range)
        ahead = direction.x * matrix->forward.x + direction.z * matrix->forward.z;
    SetLengthXZ(&direction, distanceSq, 1.0f);
    if (ahead <= 0.2f) {
        self->point++;
        if (self->point == curve->pointCount) {
            CopyVec3(&matrix->position, &curve->points[self->point - 1]);
            return 1;
        }
    }
    GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(matrix, &self->turnSpeed, &self->floorHeight,
                                                           &direction, params);
    AddScaled(&matrix->position, &matrix->position, &matrix->forward, params->speed);
    GU_ClampToFloor__FP4VEC3fPfb(&matrix->position, 0.31f, 0, 1);
    return 0;
}
