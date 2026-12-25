/* Update__13Amoeboid_Pathf -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the amoeboid along its path and finishes the state at the end of it.
 * Splashes once when the moby is outside its splash trigger. The path update is
 * given a time step of zero; the dt argument is not used.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Update__18AmoeboidSmall_Pathf.c.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct AmoeboidParams {
    char pad_00[0x60];
    void *splashTrigger;            /* 0x60 */
} AmoeboidParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    AmoeboidParams *params;            /* 0x54 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct StateVtbl {
    char pad_00[0x78];
    short finishedDelta;            /* 0x78 */
    short finishedIndex;            /* 0x7A */
    void (*finished)(void *self);   /* 0x7C */
} StateVtbl;

typedef struct PathFollow {
    char pad_00[0xC];
} PathFollow;

typedef struct Amoeboid_Path {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    StateVtbl *vtbl;                /* 0x08 */
    PathFollow follow;              /* 0x0C */
    const void *followParams;       /* 0x18 */
    const void *curve;              /* 0x1C */
} Amoeboid_Path;

struct GooSplashConfig;

extern const struct GooSplashConfig D_L16_002B70C0;
extern int PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf(PathFollow *follow, Moby *matrix,
    const void *curve, const void *params, float dt);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern void GooSplash_Spawn__FP4MobyPC15GooSplashConfig(Moby *moby, const struct GooSplashConfig *config);

void Update__13Amoeboid_Pathf(Amoeboid_Path *self, float dt)
{
    Moby *moby = self->machine->moby;
    AmoeboidParams *params = moby->params;

    if (PathFollow_Update__FP10PathFollowP7MATRIX4PC5CurvePC16PathFollowParamsf(&self->follow, moby, self->curve,
            self->followParams, 0.0f))
        self->vtbl->finished((char *)self + self->vtbl->finishedDelta);
    if (params->splashTrigger != 0
        && !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->splashTrigger, &moby->pos)) {
        GooSplash_Spawn__FP4MobyPC15GooSplashConfig(moby, &D_L16_002B70C0);
        params->splashTrigger = 0;
    }
}
