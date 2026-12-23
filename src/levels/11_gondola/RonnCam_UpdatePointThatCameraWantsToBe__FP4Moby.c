/* RonnCam_UpdatePointThatCameraWantsToBe__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Offsets the player's position along the camera's up axis and stores the
 * closest point on the first segment of the camera's curve as the point the
 * camera wants to be at.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    float distance;                 /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct RonnCamParams {
    char pad_00[4];
    Curve *curve;                   /* 0x04 */
    float offset;                   /* 0x08 */
} RonnCamParams;

typedef struct RonnCamState {
    char pad_00[0x58];
    VEC3 wantedPoint;               /* 0x58 */
} RonnCamState;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                        /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    RonnCamParams *params;          /* 0x54 */
    RonnCamState *state;            /* 0x58 */
} Moby;

extern Moby *g_pActivePlayer;
extern void MU_ClosestPointOnLineToPoint__FP4VEC3PC4VEC3N21(VEC3 *out, const VEC3 *start,
                                                            const VEC3 *end, const VEC3 *point);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC3 *axis, float scale)
{
    out->x = base->x + axis->x * scale;
    out->y = base->y + axis->y * scale;
    out->z = base->z + axis->z * scale;
}

void RonnCam_UpdatePointThatCameraWantsToBe__FP4Moby(Moby *self)
{
    RonnCamParams *params = self->params;
    RonnCamState *state = self->state;
    VEC3 target;
    VEC3 point;

    CopyVec3(&target, &g_pActivePlayer->pos);
    AddScaled(&point, &target, &self->up, -params->offset);
    MU_ClosestPointOnLineToPoint__FP4VEC3PC4VEC3N21(&state->wantedPoint,
                                                    &params->curve->points[0].pos,
                                                    &params->curve->points[1].pos, &point);
}
