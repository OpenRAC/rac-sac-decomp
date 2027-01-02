/* Update__18HenchbotFollowPathf -- 584 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the target along the path, faster while the henchbot is close to it, and
 * steers the henchbot one unit towards the target. The current animation is
 * queried first, but its number is never used.
 * The w component of a local vector is stored and not read, as in the retail code.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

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

struct HenchbotFollowPath;
struct Navigate;

typedef struct VirtualEntry {
    short delta;
    short index;
    void (*call)(void *self);
} VirtualEntry;

typedef struct FollowPathTable {
    char pad_00[0x78];
    VirtualEntry hitEnd;        /* 0x78 */
} FollowPathTable;

typedef struct HenchbotFollowPath {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    FollowPathTable *table;     /* 0x08 */
    char pad_0C[0x24];
    struct Navigate *navigate;  /* 0x30 */
    char pad_34[8];
    FollowPathConfig *config;   /* 0x3C */
    Curve *curve;               /* 0x40 */
} HenchbotFollowPath;

extern float sqrtf(float x);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern int GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(VEC3 *position, const Curve *curve, unsigned char *segment, float speed, int a, VEC3 *b, float *c, int d);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC4 *position, int now);
extern void Update__18HenchbotGoToTargetf(HenchbotFollowPath *self, float dt);

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ void FlatOffset(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

void Update__18HenchbotFollowPathf(HenchbotFollowPath *self, float dt)
{
    Moby *moby = self->machine->moby;
    FollowPathData *data;
    float speed;
    VEC2 offset;
    VEC4 goal;
    float lengthSq;
    VEC4 *pos;

    MOBY_GetMobyAnim__FPC4Moby(moby);
    data = self->machine->data;
    data->timer -= 1.0f / 25.0f;
    if (data->timer >= 0.0f) {
        return;
    }
    if (DistanceSq(&data->target, (VEC3 *)&self->machine->moby->pos) <= self->config->nearDistanceSq) {
        speed = self->config->speed * 2.0f;
    } else {
        speed = self->config->speed;
    }
    if (GU_FollowCurve__FP4VEC3PC5CurvePUcfbT0PfT4(&data->target, self->curve, &data->segment, speed, 1, 0, 0, 1)) {
        self->table->hitEnd.call((char *)self + self->table->hitEnd.delta);
    }
    pos = &moby->pos;
    FlatOffset(&offset, &data->target, (VEC3 *)pos);
    lengthSq = offset.x * offset.x + offset.y * offset.y;
    if (lengthSq >= 0.01f) {
        float scale;

        goal.y = goal.w = 0.0f;
        scale = 1.0f / sqrtf(lengthSq);
        goal.x = pos->x + offset.x * scale;
        goal.z = pos->z + offset.y * scale;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &goal, 1);
    } else {
        goal.y = goal.w = 0.0f;
        goal.x = pos->x + moby->forward.x;
        goal.z = pos->z + moby->forward.z;
        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &goal, 0);
    }
    Update__18HenchbotGoToTargetf(self, dt);
}
