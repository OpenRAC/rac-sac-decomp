/* Begin__18HenchbotFollowPath -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds where to join the path, puts the first target one unit along its first
 * segment, starts the walking animation and begins the movement. The closest point itself
 * is not used: its vector is reused for the direction of the first segment.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
    char pad_40[0x14];
    void *params;           /* 0x54 */
    void *state;            /* 0x58 */
} Moby;

typedef struct Curve {
    int count;              /* 0x00 */
    VEC4 *points;           /* 0x04 */
    int closest;            /* 0x08 */
} Curve;

typedef struct FollowPathConfig {
    int anim;               /* 0x00 */
    int unk_04;
    float nearDistanceSq;   /* 0x08 */
    float speed;            /* 0x0C */
} FollowPathConfig;

typedef struct FollowPathData {
    char pad_00[0x14];
    void *state;            /* 0x14 */
    VEC3 target;            /* 0x18 */
    float timer;            /* 0x24 */
    unsigned char segment;  /* 0x28 */
} FollowPathData;

typedef struct StateMachine {
    char pad_00[0xC];
    FollowPathData *data;   /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct HenchbotFollowPath {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x34];
    FollowPathConfig *config;   /* 0x3C */
    Curve *curve;               /* 0x40 */
} HenchbotFollowPath;

extern float sqrtf(float x);
extern int GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(VEC3 *out, Curve *curve, const VEC3 *point, const VEC3 *axis, float *distance, int *segment, float *t);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Begin__18HenchbotGoToTarget(HenchbotFollowPath *self);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void SetLength(VEC3 *v, float length)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSq < 9.5367431640625e-07f)) {
        float scale = length / sqrtf(lengthSq);

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void Begin__18HenchbotFollowPath(HenchbotFollowPath *self)
{
    FollowPathData *data = self->machine->data;
    Moby *moby;
    VEC3 point;

    data->state = self;
    moby = self->machine->moby;
    data->segment = 0;
    if (self->curve->closest) {
        float distance = 1.0e30f;
        int segment;
        float t;

        GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(&point, self->curve, (VEC3 *)&moby->pos, 0, &distance, &segment, &t);
        data->segment = segment;
    }
    Subtract(&point, (VEC3 *)&self->curve->points[1], (VEC3 *)&self->curve->points[0]);
    SetLength(&point, 1.0f);
    Add(&data->target, (VEC3 *)&self->curve->points[0], &point);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    data->timer = 0.0f;
    Begin__18HenchbotGoToTarget(self);
}
