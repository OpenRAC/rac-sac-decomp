/* VehicleTunnel_GetCameraTargetPos__FP4VEC3PC4VEC3T0 -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the point of the tunnel path closest to a position and the direction of the path there.
 * The result of the path search call is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CurvePoint {
    VEC3 pos;                   /* 0x00 */
    float field_0C;             /* 0x0C */
} CurvePoint;

typedef struct Curve {
    char pad_00[4];
    CurvePoint *points;         /* 0x04 */
} Curve;

typedef struct TunnelParams {
    char pad_00[8];
    Curve *path;                /* 0x08 */
} TunnelParams;

typedef struct Moby {
    char pad_00[0x54];
    TunnelParams *params;       /* 0x54 */
} Moby;

extern Moby *D_L08_001F0818;    /* the current tunnel */
extern int GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(VEC3 *out, Curve *path, const VEC3 *pos,
    const VEC3 *offset, float *distance, int *index, float *fraction);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

void VehicleTunnel_GetCameraTargetPos__FP4VEC3PC4VEC3T0(VEC3 *target, const VEC3 *pos, VEC3 *direction)
{
    TunnelParams *params = D_L08_001F0818->params;
    float distance = 1.0e30f;
    Curve *path = params->path;
    int index;

    GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(target, path, pos, 0, &distance, &index, 0);
    Subtract(direction, &path->points[index + 1].pos, &path->points[index].pos);
}
