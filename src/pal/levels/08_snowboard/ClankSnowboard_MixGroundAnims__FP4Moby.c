/* ClankSnowboard_MixGroundAnims__FP4Moby -- 596 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Mixes the ground animations of the snowboard: picks the sideways and the
 * forward animation from the signs of the steering and weights them by size.
 * The node that setting a mix compositor returns is not used.
 */

struct ApeAnimPlayAnimNode;
struct ApeAnimCompositor;
struct GDE_Animation;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct ANIM_Instance {
    char pad_00[0x8];
    float time;                 /* 0x08 */
    float weight;               /* 0x0C */
    char pad_10[0x10];
} ANIM_Instance;

typedef struct BlendWeights {
    float first;                /* 0x00 */
    float second;               /* 0x04 */
} BlendWeights;

typedef struct BlendNode {
    char pad_00[0x28];
    BlendWeights *weights;      /* 0x28 */
} BlendNode;

typedef struct PlayNode {
    char pad_00[0x38];
    float time;                 /* 0x38 */
} PlayNode;

typedef struct SnowboardState {
    char pad_000[0xFC];
    ANIM_Instance idle;         /* 0x0FC */
    ANIM_Instance side;         /* 0x11C */
    ANIM_Instance front;        /* 0x13C */
    char pad_15C[0x4];
    VEC2 mix;                   /* 0x160 */
    char pad_168[0x3C];
    BlendNode *frontBlend;      /* 0x1A4 */
    BlendNode *sideBlend;       /* 0x1A8 */
    char pad_1AC[0x8];
    struct ApeAnimCompositor *frontCompositor; /* 0x1B4 */
    struct ApeAnimCompositor *sideCompositor; /* 0x1B8 */
    PlayNode *idleNode;         /* 0x1BC */
    struct ApeAnimPlayAnimNode *frontNode; /* 0x1C0 */
    struct ApeAnimPlayAnimNode *sideNode; /* 0x1C4 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x58];
    SnowboardState *state;      /* 0x58 */
} Moby;

extern void ANIM_AdvanceTime__FP13ANIM_Instancef(ANIM_Instance *instance, float time);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(struct GDE_Animation *animation, ANIM_Instance *instance);
extern int MOBY_GetNumMobyAnimations__FPC4Moby(const Moby *moby);
extern int ClankSnowboard_SameAnimDef__FP4MobyP19ApeAnimPlayAnimNodeUi(Moby *moby, struct ApeAnimPlayAnimNode *node, unsigned int anim);
extern char *ClankSnowboard_SetMixCompositor__FP4MobyP17ApeAnimCompositorUif(Moby *moby, struct ApeAnimCompositor *compositor, unsigned int anim, float time);
extern float sqrtf(float x);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ float MinValue(float a, float b)
{
    return *Min(&a, &b);
}

static __inline__ void SetWeights(BlendNode **node, float weight)
{
    (*node)->weights->first = 1.0f - weight;
    (*node)->weights->second = weight;
}

/* Restarts an instance at a time if the moby has the animation. */
static __inline__ void ResetInstance(Moby *moby, ANIM_Instance *instance, int anim, float time)
{
    if (anim < MOBY_GetNumMobyAnimations__FPC4Moby(moby)) {
        ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(0, instance);
        instance->time = time;
    }
}

void ClankSnowboard_MixGroundAnims__FP4Moby(Moby *moby)
{
    SnowboardState *state = moby->state;
    float x;
    float y;
    float time;
    float amount;
    int anim;

    ANIM_AdvanceTime__FP13ANIM_Instancef(&state->idle, 1.0f / 25.0f);
    x = state->mix.x;
    y = state->mix.y;
    time = state->idleNode->time;

    anim = 2;
    if (x < 0.0f) {
        anim = 3;
    }
    ResetInstance(moby, &state->side, anim, time);
    if (!ClankSnowboard_SameAnimDef__FP4MobyP19ApeAnimPlayAnimNodeUi(moby, state->sideNode, anim)) {
        ClankSnowboard_SetMixCompositor__FP4MobyP17ApeAnimCompositorUif(moby, state->sideCompositor, anim, time);
    }

    anim = y < 0.0f ? 1 : 0;
    ResetInstance(moby, &state->front, anim, time);
    if (!ClankSnowboard_SameAnimDef__FP4MobyP19ApeAnimPlayAnimNodeUi(moby, state->frontNode, anim)) {
        ClankSnowboard_SetMixCompositor__FP4MobyP17ApeAnimCompositorUif(moby, state->frontCompositor, anim, time);
    }

    amount = MinValue(1.0f, sqrtf(x * x + y * y));
    if (amount > 0.05f) {
        float side = __builtin_fabsf(x);
        float front = __builtin_fabsf(y);
        float sum = side + front;

        state->idle.weight = 1.0f - amount;
        side = side / sum;
        front = front / sum;
        state->side.weight = side;
        state->front.weight = front;
        SetWeights(&state->sideBlend, side);
        SetWeights(&state->frontBlend, front);
    } else {
        amount = 0.0f;
        SetWeights(&state->sideBlend, amount);
        SetWeights(&state->frontBlend, amount);
    }
}
