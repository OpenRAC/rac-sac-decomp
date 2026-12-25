/* Begin__21StaticMidge_IntroPath -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the walk along the intro path from where the midge stands, with the walking
 * animation at a random time.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} Moby;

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

typedef struct IntroPathConfig {
    unsigned int anim;              /* 0x00 */
} IntroPathConfig;

typedef struct StaticMidge_IntroPath {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[4];
    const IntroPathConfig *config;  /* 0x0C */
} StaticMidge_IntroPath;

extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* A random number from 0 to 1. */
static __inline__ float RandomFloat(void)
{
    return rand() * 4.656613e-10f;
}

void Begin__21StaticMidge_IntroPath(StaticMidge_IntroPath *self)
{
    IntroPathData *data = self->context->data;
    Moby *moby = self->context->moby;
    float duration;
    float start;

    data->point = 0;
    CopyVec3(&data->target, &moby->pos);
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, self->config->anim);
    start = duration * RandomFloat();
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, start);
}
