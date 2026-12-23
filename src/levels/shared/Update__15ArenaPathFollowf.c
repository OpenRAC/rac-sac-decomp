/* Update__15ArenaPathFollowf -- 1040 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Leads an arena enemy along a path: moves its target point ahead on the curve,
 * waits at the marked points and navigates the enemy to the target.
 */

typedef struct VEC2 {
    float x, z;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
} Moby;

typedef struct PointInfo {
    float wait;                 /* 0x00 */
} PointInfo;

typedef struct CurvePoint {
    VEC3 pos;                   /* 0x00 */
    PointInfo *info;            /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int unk_00;
    CurvePoint *points;         /* 0x04 */
} Curve;

typedef struct NavigateParams {
    char pad_00[0x18];
    float speed;                /* 0x18 */
} NavigateParams;

typedef struct Navigate {
    char pad_00[0x1C];
    float arriveDistance;       /* 0x1C */
} Navigate;

typedef struct SlowMotion {
    char pad_00[0x14];
} SlowMotion;

typedef struct PathData {
    VEC3 target;                /* 0x00 */
    int unk_0C;
    float fallSpeed;            /* 0x10 */
    int timer;                  /* 0x14 */
    unsigned char node;         /* 0x18 */
} PathData;

typedef struct ArenaBehavior {
    char pad_00[0xC];
    PathData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
    SlowMotion slowMotion;      /* 0x14 */
    char mover[4];              /* 0x28 */
} ArenaBehavior;

typedef struct ArenaPathFollowConfig {
    float followDistance;       /* 0x00 */
    int unk_04;
    const void *navSpring;      /* 0x08 */
    const NavigateParams *navParams;    /* 0x0C */
    char pad_10[8];
    int (*wait)(Moby *moby, int timer); /* 0x18 */
    float waitRadius;           /* 0x1C */
} ArenaPathFollowConfig;

typedef struct ArenaPathFollow {
    int unk_00;
    ArenaBehavior *behavior;    /* 0x04 */
    char pad_08[8];
    const ArenaPathFollowConfig *config;        /* 0x10 */
    int timer;                  /* 0x14 */
    Curve *path;                /* 0x18 */
    Navigate *navigate;         /* 0x1C */
    unsigned char moving;       /* 0x20 */
    unsigned char lastNode;     /* 0x21 */
} ArenaPathFollow;

extern int rand(void);
extern float sqrtf(float x);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *node, float speed, float smooth, int backwards, VEC3 *velocity, float *distance, int flat);
extern void Arena5Controller_ReleasePath__FP5Curve(Curve *path);
extern void func_L03_155930(Moby *moby, Navigate *navigate, VEC4 *pos);
extern int Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
    float *fallSpeed, Moby *moby, Navigate *navigate, const NavigateParams *params, const void *spring, const SlowMotion *slowMotion, void *mover);

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SubVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddVec3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *direction, float scale)
{
    out->x += direction->x * scale;
    out->y += direction->y * scale;
    out->z += direction->z * scale;
}

static __inline__ float LengthSquared(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float RandRange(float min, float max)
{
    float range = max - min;

    return min + range * ((float)rand() * (1.0f / 2147483648.0f));
}

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

/* Makes a point of the ground plane the target of the navigation. */
static __inline__ void SetTarget(Moby *moby, Navigate *navigate, const VEC2 *point)
{
    VEC4 pos;

    SetVec4(&pos, point->x, 0.0f, point->z, 1.0f);
    func_L03_155930(moby, navigate, &pos);
}

void Update__15ArenaPathFollowf(ArenaPathFollow *self, float elapsed)
{
    if (self->path != 0) {
        Moby *moby = self->behavior->moby;
        PathData *data = self->behavior->data;

        if (self->moving == 1) {
            {
                VEC4 pos;
                VEC3 offset;

                CopyVec4(&pos, &moby->pos);
                SubVec3(&offset, (VEC3 *)&pos, &data->target);
                offset.y = 0.0f;
                if (LengthSquared(&offset) < self->config->followDistance) {
                    if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&pos, &data->target, self->path, &data->node, self->config->navParams->speed, 1.2f, 1, 0, 0, 1)) {
                        Arena5Controller_ReleasePath__FP5Curve(self->path);
                        self->path = 0;
                    }
                } else if (self->lastNode + 1 < data->node) {
                    PointInfo *info = self->path->points[data->node - 1].info;

                    if (info != 0 && info->wait > 0.0f) {
                        data->timer = self->config->wait(moby, -1);
                        self->moving = 0;
                        self->lastNode = data->node - 1;
                    }
                }
            }
        } else if (self->moving == 0) {
            {
                VEC3 offset;

                SubVec3(&offset, (VEC3 *)&moby->pos, &data->target);
                offset.y = 0.0f;
                if (LengthSquared(&offset) < 4.0f) {
                    float radius = self->config->waitRadius;
                    float side;
                    VEC3 random;

                    random.z = RandRange(-radius, radius);
                    side = sqrtf(radius * radius - random.z * random.z);
                    random.x = RandRange(-side, side);
                    random.y = moby->pos.y;
                    AddVec3(&data->target, &random, &self->path->points[data->node].pos);
                }
                if (self->config->wait(moby, data->timer) > 0)
                    self->moving = 1;
            }
        }

        {
            VEC3 offset;
            VEC2 point;

            SubVec3(&offset, &data->target, (VEC3 *)&moby->pos);
            offset.y = 0.0f;
            if (LengthSquared(&offset) < self->navigate->arriveDistance + 0.1f)
                AddScaled(&data->target, &offset, self->navigate->arriveDistance + 0.2f);
            point.x = data->target.x;
            point.z = data->target.z;
            SetTarget(moby, self->navigate, &point);
        }
        Arena_NavigateGoToPoint__FPfP4MobyP8NavigatePC14NavigateParamsPC9NavSpringPC10SlowMotionP9MobyMover(
            &data->fallSpeed, moby, self->navigate, self->config->navParams, self->config->navSpring, &self->behavior->slowMotion, self->behavior->mover);
    }
}
