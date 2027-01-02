/* Update__14GadgetBotSwingf -- 1544 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves a gadget bot through the use of a swing: it walks to the swing, eases
 * into its place and direction, waits for the swing's animation and then swings
 * in step with it.
 */

typedef unsigned int u32;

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

typedef struct Navigate Navigate;

typedef struct SpringParams {
    float unk_00;
    float unk_04;
} SpringParams;

typedef struct NavigateParams {
    float unk_00;
    float unk_04;
    float unk_08;
} NavigateParams;

typedef struct SwingMoveParams {
    NavigateParams navigate;        /* 0x00 */
    SpringParams turn;              /* 0x0C */
} SwingMoveParams;

typedef struct AnimInstance {
    char pad_00[0x38];
    float time;                     /* 0x38 */
} AnimInstance;

typedef struct AnimState {
    char pad_00[0xBC];
    AnimInstance *current;          /* 0xBC */
} AnimState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0xC];
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    Navigate *navigate;             /* 0x54 */
} Moby;

/* A direction on the ground. */
typedef struct FlatDir {
    float x;
    float z;
} FlatDir;

typedef struct AnimTranslator {
    char pad_00[0x68];
} AnimTranslator;

/* What the swing action keeps while it runs. */
typedef struct GadgetBotSwingData {
    AnimTranslator translator;      /* 0x00 */
    int phase;                      /* 0x68 */
    Moby *swing;                    /* 0x6C */
    float progress;                 /* 0x70 */
    FlatDir startDir;               /* 0x74 */
    VEC3 startPos;                  /* 0x7C */
    float turnSpeed;                /* 0x88 */
    float turnAngle;                /* 0x8C */
    float unk_90;                   /* 0x90 */
} GadgetBotSwingData;

typedef struct StateMachine {
    char pad_00[0xC];
    GadgetBotSwingData *data;       /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} State;

extern SwingMoveParams D_L04_002CCCE8;
extern float D_L04_002C7C5C;
extern float G_yClampDist;
extern float sqrtf(float x);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, u32 flags, float yClamp);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GadgetBot_Moved__FP4Moby(Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void AnimTranslator_Start__FP14AnimTranslatorb(AnimTranslator *translator, int restart);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float FlatDistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

/* Eases from a to b, slow at both ends. */
static __inline__ float SmoothStep(const float *a, const float *b, float t)
{
    float t2;

    if (t <= 0.0001f) {
        return *a;
    }
    if (t >= 0.999f) {
        return *b;
    }
    t2 = t * t;
    return (*b - *a) * (t2 * -2.0f * t + t2 * 3.0f) + *a;
}

static __inline__ void SmoothStepDir(VEC4 *out, const FlatDir *a, const VEC4 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->z = SmoothStep(&a->z, &b->z, t);
}

static __inline__ void SmoothStepVec(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    out->x = SmoothStep(&a->x, &b->x, t);
    out->y = SmoothStep(&a->y, &b->y, t);
    out->z = SmoothStep(&a->z, &b->z, t);
}

static __inline__ void NormalizeFlat(VEC4 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367432e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

void Update__14GadgetBotSwingf(State *self, float dt)
{
    GadgetBotSwingData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;

    if (data->phase == 0) {
        int result;

        Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &data->swing->pos, 0);
        result = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCCE8.navigate, 0x40, G_yClampDist);
        if (result == 2) {
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle,
                &data->swing->pos, &D_L04_002CCCE8.turn);
        }
        GadgetBot_Moved__FP4Moby(moby);
        if (result == 0 || FlatDistanceSquared(&data->swing->pos, &moby->pos) <= 0.0625f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.125f, 0, 1, 0.0f);
            data->phase = 1;
            data->progress = 0.0f;
            data->startDir.x = moby->forward.x;
            data->startDir.z = moby->forward.z;
            Copy(&data->startPos, &moby->pos);
            data->unk_90 = 0.25f;
        }
    } else if (data->phase == 1) {
        data->progress += 1.0f / (0.5f * 25.0f);
        if (data->progress > 1.0f)
            data->progress = 1.0f;
        SmoothStepDir(&moby->forward, &data->startDir, &data->swing->forward, data->progress);
        SmoothStepVec(&moby->pos, &data->startPos, &data->swing->pos, data->progress);
        NormalizeFlat(&moby->forward);
        moby->right.x = moby->forward.z;
        moby->right.z = -moby->forward.x;
        GadgetBot_Moved__FP4Moby(moby);
        if (data->progress >= 1.0f) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
            if (MOBY_GetMobyAnimTime__FPC4Moby(data->swing) > 0.0f)
                data->phase = 2;
            else
                data->phase = 3;
        }
    } else if (data->phase == 2) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(data->swing, 1))
            data->phase = 3;
    } else if (data->phase == 3) {
        if (MOBY_GetMobyAnimTime__FPC4Moby(data->swing) >= 0.0f) {
            data->unk_90 = D_L04_002C7C5C;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x15, 0.125f, 0, 1, 0.0f);
            AnimTranslator_Start__FP14AnimTranslatorb(&data->translator, 1);
            data->phase = 4;
            moby->anim->current->time = MOBY_GetMobyAnimTime__FPC4Moby(data->swing);
        }
    }
}
