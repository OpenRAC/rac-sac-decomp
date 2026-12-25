/* Begin__15ArenaPathFollow -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts following a path: takes one from the controller, finds the closest node
 * to the enemy and starts the walking animation. The closest point, its distance,
 * its place between two nodes and the result of that search are not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct AnimData;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points;                    /* 0x04 */
    int field_08;                    /* 0x08 */
} Curve;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
} Moby;

typedef struct PathFollowData {
    VEC3 target;                     /* 0x00 */
    int field_0C;                    /* 0x0C */
    int field_10;                    /* 0x10 */
    char pad_14[0x4];
    unsigned char node;              /* 0x18 */
} PathFollowData;

typedef struct StateMachine {
    char pad_00[0x4];
    struct ArenaPathFollow *current; /* 0x04 */
    char pad_08[0x4];
    PathFollowData *data;            /* 0x0C */
    Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct ArenaPathFollowConfig {
    float damageDistanceSq;          /* 0x00 */
    int damageDelay;                 /* 0x04 */
    char pad_08[0x8];
    const struct AnimData *anim;     /* 0x10 */
} ArenaPathFollowConfig;

typedef struct ArenaPathFollow {
    char pad_00[0x4];
    StateMachine *machine;           /* 0x04 */
    char pad_08[0x8];
    const ArenaPathFollowConfig *config; /* 0x10 */
    int delay;                       /* 0x14 */
    Curve *path;                     /* 0x18 */
    char pad_1C[0x4];
    unsigned char field_20;          /* 0x20 */
} ArenaPathFollow;

extern Curve *Arena5Controller_GetPath__FP4Moby(Moby *moby);
extern int GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(VEC3 *out, Curve *path, const VEC3 *point,
    const VEC3 *direction, float *distance, int *node, float *t);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaPathFollow *self, const struct AnimData *anim, int restart, int loop, float time);

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__15ArenaPathFollow(ArenaPathFollow *self)
{
    Moby *moby = self->machine->moby;
    PathFollowData *data = self->machine->data;

    self->delay = 0;
    data->field_0C = 0;
    self->path = Arena5Controller_GetPath__FP4Moby(moby);
    if (self->path != 0) {
        data->node = 0;
        if (self->path->field_08 != 0) {
            VEC3 closest;
            float distance = 1.0e30f;
            int node;
            float t;

            GU_ClosestPointOnPathToPoint_slow__FP4VEC3P5CurvePC4VEC3T2PfPiT4(&closest, self->path, &moby->pos, 0, &distance, &node, &t);
            data->node = node;
        }
        Copy3(&data->target, &self->path->points[data->node]);
        data->field_10 = 0;
        BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->anim, 0, 1, 0.125f);
        self->field_20 = 1;
    }
}
