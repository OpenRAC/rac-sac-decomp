/* Update__21StaticMidge_IntroPathf -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the player is inside the trigger, if there is one, walks the midge along its intro
 * path and notes when the end is reached. The results of the turn, of the clamp to the
 * floor and of the position check are not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Trigger Trigger;
typedef struct Curve Curve;
typedef struct Navigate Navigate;

typedef struct SpringParams {
    float unk_00[3];
} SpringParams;

typedef struct MidgeParams {
    char pad_00[0x6C];
    const Curve *path;              /* 0x6C */
    const Trigger *pathTrigger;     /* 0x70 */
} MidgeParams;

typedef struct MATRIX4 {
    VEC4 row[3];                    /* 0x00 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    MidgeParams *params;            /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct IntroPathData {
    VEC3 target;                    /* 0x00 */
    float turnSpeed;                /* 0x0C */
    float turnAngle;                /* 0x10 */
    unsigned char point;            /* 0x14 */
} IntroPathData;

typedef struct StateContext {
    char pad_00[0xC];
    IntroPathData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct MoveConfig {
    char pad_00[0xC];
    SpringParams turnSpring;        /* 0x0C */
    float speed;                    /* 0x18 */
} MoveConfig;

typedef struct IntroPathConfig {
    unsigned int anim;              /* 0x00 */
    const MoveConfig *move;         /* 0x04 */
} IntroPathConfig;

typedef struct StaticMidge_IntroPath {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const IntroPathConfig *config;  /* 0x0C */
    Navigate *navigate;             /* 0x10 */
    unsigned char done;             /* 0x14 */
    unsigned char started;          /* 0x15 */
} StaticMidge_IntroPath;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *point, float speed, float reach, int flat, VEC3 *dir, float *moved, int once);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void StaticMidge_Moved__FP4Moby(Moby *moby);

void Update__21StaticMidge_IntroPathf(StaticMidge_IntroPath *self, float dt)
{
    IntroPathData *data = self->context->data;
    Moby *moby = self->context->moby;
    MidgeParams *params = moby->params;

    if (params->pathTrigger == 0 || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->pathTrigger, &g_pActivePlayer->pos)) {
        self->started = 1;
    }
    if (self->started) {
        VEC4 *pos = &moby->matrix.pos;

        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(pos, &data->target, params->path, &data->point, self->config->move->speed, 1.2f, 1, 0, 0, 1)) {
            self->done = 1;
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &data->turnSpeed, &data->turnAngle, &data->target, &self->config->move->turnSpring);
        GU_DamageBreakables__FPC4VEC3fUi(pos, 0.5f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(pos, 0.2f, 0, 1);
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, pos, 0, 4);
        StaticMidge_Moved__FP4Moby(moby);
    }
}
