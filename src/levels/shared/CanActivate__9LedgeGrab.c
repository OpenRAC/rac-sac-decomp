/* CanActivate__9LedgeGrab -- 2276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks for a ledge the falling player can grab: probes for a wall in front, for level
 * ground above it on both sides, for room over the player and for the wall face below
 * the edge, then records the ledge's height, direction and distance.
 * The retail code also writes some segment heights twice, and after the probe over the
 * player tests the surface flags of the previous probe instead of the new ones.
 * It also compares the heights of the two side probes, which were just set equal.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

struct Moby;

typedef struct PLAYER {
    VEC4 right;                             /* 0x000 */
    VEC4 up;                                /* 0x010 */
    VEC4 forward;                           /* 0x020 */
    VEC4 pos;                               /* 0x030 */
    char pad_40[0x70];
    float verticalSpeed;                    /* 0x0B0 */
    char pad_B4[0x214];
    VEC3 groundVelocity;                    /* 0x2C8 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct LedgeGrabConfig {
    char pad_00[0x2C];
    float reachHeight;                      /* 0x2C */
    float minHeight;                        /* 0x30 */
} LedgeGrabConfig;

typedef struct LedgeGrab {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    VEC3 forward;                           /* 0x0C: into the ledge */
    VEC3 side;                              /* 0x18: along the ledge */
    float ledgeHeight;                      /* 0x24 */
    float distance;                         /* 0x28 */
    float delay;                            /* 0x2C */
    struct Moby *moby;                      /* 0x30: object the ledge belongs to */
    int probe;                              /* 0x34 */
    const LedgeGrabConfig *config;          /* 0x38 */
} LedgeGrab;

typedef struct LineSegment {
    VEC3 start;                             /* 0x00 */
    VEC3 end;                               /* 0x0C */
    VEC3 delta;                             /* 0x18 */
} LineSegment;

typedef struct CollSurfaceInfo {
    VEC3 normal;                            /* 0x00 */
    unsigned short flags;                   /* 0x0C */
    short field_0E;                         /* 0x0E */
    struct Moby *moby;                      /* 0x10 */
    int type;                               /* 0x14 */
} CollSurfaceInfo;

typedef struct WorldGrid {
    char pad_00[0x0C];
    float bottom;                           /* 0x0C */
    char pad_10[0x58];
} WorldGrid;

extern const VEC3 G_UpVector;
extern WorldGrid G_dynaGrid[];
extern const float D_L01_002AE950[5];       /* distance to stay off the wall, per probe */

extern float sqrtf(float x);
extern int MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(const LineSegment *segment, float *t, CollSurfaceInfo *info);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *distance, CollSurfaceInfo *info, const VEC4 *origin, float length, int a, int b);

#define ABS(x) __builtin_fabsf(x)

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Copy3(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Add3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale3(VEC3 *out, const VEC3 *v, float k)
{
    out->x = v->x * k;
    out->y = v->y * k;
    out->z = v->z * k;
}

static __inline__ void Multiply3(VEC3 *out, float k, const VEC3 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Negate3(VEC3 *out, const VEC3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = sqrtf(LengthSq(v));
    float k = 1.0f / length;

    v->x = k * v->x;
    v->y = k * v->y;
    v->z = k * v->z;
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float k = 1.0f / length;

        v->x = v->x * k;
        v->y = v->y * k;
        v->z = v->z * k;
    }
}

static __inline__ unsigned char ProbeDown(float *drop, CollSurfaceInfo *info, const VEC4 *pos)
{
    float bottom = G_dynaGrid[0].bottom;

    return MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(drop, info, pos, pos->y - bottom, 0x2078, 0);
}

int CanActivate__9LedgeGrab(LedgeGrab *self)
{
    PLAYER *player = self->machine->player;
    CollSurfaceInfo info;
    LineSegment wall;
    VEC3 side;
    VEC3 normal;
    VEC4 right;
    VEC4 left;
    VEC3 halfWidth;
    VEC3 offset;
    VEC4 above;
    CollSurfaceInfo aboveInfo;
    LineSegment face;
    LineSegment path;
    float wallTime;
    float drop;
    float aboveDrop;
    float faceTime;
    float pathTime;
    float reach;

    if (LengthSq(&player->groundVelocity) >= 9.99999944e-11f) {
        return 0;
    }
    if (self->delay > 0.0f) {
        self->delay -= 1.0f;
        return 0;
    }
    if (player->verticalSpeed > 0.0f) {
        return 0;
    }
    self->moby = 0;
    reach = 0.8f;
    Copy3(&wall.start, (VEC3 *)&player->pos);
    wall.start.y += self->config->reachHeight;
    Scale3(&wall.delta, (VEC3 *)&player->forward, 1.8f);
    Add3(&wall.end, &wall.delta, &wall.start);
    wall.end.y = wall.start.y;
    Copy3(&side, (VEC3 *)&player->right);
    if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&wall, &wallTime, &info)) {
        reach = wallTime * 1.8f - D_L01_002AE950[self->probe];
        Copy3(&normal, &info.normal);
        if (ABS(normal.y) > 0.95f) {
            return 0;
        }
        normal.y = 0.0f;
        Cross(&side, &G_UpVector, &normal);
        Normalize(&side);
    } else {
        reach -= D_L01_002AE950[self->probe];
    }
    self->probe = (self->probe + 1) % 5;

    Copy4(&right, &player->pos);
    Copy4(&left, &player->pos);
    Scale3(&halfWidth, &side, 0.3f);
    Add3((VEC3 *)&right, (VEC3 *)&right, &halfWidth);
    Subtract3((VEC3 *)&left, (VEC3 *)&left, &halfWidth);
    Multiply3(&offset, reach, (VEC3 *)&player->forward);
    Add3((VEC3 *)&right, (VEC3 *)&right, &offset);
    Add3((VEC3 *)&left, (VEC3 *)&left, &offset);
    left.y += self->config->reachHeight;
    right.y = left.y;

    if (!ProbeDown(&drop, &info, &right)) {
        return 0;
    }
    if (info.flags & 1) {
        return 0;
    }
    normal = info.normal;
    if (ABS(normal.y - 1.0f) >= 0.01f) {
        return 0;
    }
    if (drop >= 0.4f) {
        return 0;
    }
    if (ProbeDown(&drop, &info, &left)) {
        if (info.flags & 1) {
            return 0;
        }
        if (ABS(left.y - right.y) >= 0.01f) {
            return 0;
        }
        normal = info.normal;
        if (ABS(normal.y - 1.0f) >= 0.01f) {
            return 0;
        }
        if (drop >= 0.4f) {
            return 0;
        }
        left.y -= drop;
    } else {
        return 0;
    }
    self->ledgeHeight = right.y - drop;

    Copy4(&above, &player->pos);
    above.y += self->config->reachHeight;
    if (ProbeDown(&aboveDrop, &aboveInfo, &above)) {
        if (info.flags & 1) {
            return 0;
        }
        if (self->ledgeHeight - (above.y - aboveDrop) < self->config->minHeight) {
            return 0;
        }
    }

    Add3(&offset, (VEC3 *)&player->pos, (VEC3 *)&player->forward);
    Copy3(&face.start, (VEC3 *)&player->pos);
    Copy3(&face.end, &offset);
    face.start.y = self->ledgeHeight - 0.2f;
    face.end.y = face.start.y;
    Copy3(&face.delta, (VEC3 *)&player->forward);
    if (!MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&face, &faceTime, &info)) {
        return 0;
    }
    if (faceTime <= 0.0001f) {
        faceTime = 0.01f;
    }
    Negate3(&self->forward, &info.normal);
    if (ABS(self->forward.y) >= 0.01f) {
        return 0;
    }

    Copy3(&path.start, (VEC3 *)&player->pos);
    path.start.y = left.y + 0.02f;
    Copy3(&path.end, (VEC3 *)&left);
    path.end.y = path.start.y;
    Subtract3(&path.delta, &path.end, &path.start);
    if (MOBYCOLL_FindFirstIntersectingTri__FRC11LineSegmentPfP15CollSurfaceInfo(&path, &pathTime, 0)) {
        return 0;
    }
    Cross(&self->side, &G_UpVector, &self->forward);
    NormalizeSafe(&self->side);
    self->distance = Dot((VEC3 *)&player->forward, &self->forward) * faceTime;
    self->moby = info.moby;
    return 1;
}
