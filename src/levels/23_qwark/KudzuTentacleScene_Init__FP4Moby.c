/* KudzuTentacleScene_Init__FP4Moby -- 516 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the tentacle scene: resolves its links, puts the scene on the floor, starts its
 * animation and scales the model. The retail code copies the current scale into the new one
 * and then overwrites it without reading it; this source keeps that copy.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct Moby Moby;

typedef struct { float x, y, z; } VEC3;

typedef union AVec3 {
    u128 q;
    VEC3 v;
} AVec3;

typedef struct ApeObj {
    char pad_00[0x90];
    AVec3 scale;                            /* 0x90 */
    unsigned long long unk_A0_0 : 34;       /* 0xA0 */
    unsigned long long scaled : 1;
    unsigned long long unk_A0_35 : 29;
} ApeObj;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);           /* 0xB0 */
} Sub;

typedef struct MobyLink {
    Moby *moby;                             /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct KudzuTentacleSceneParams {
    MobyLink target;                        /* 0x00 */
    TriggerLink trigger;                    /* 0x04 */
    MobyLink unk_08;                        /* 0x08 */
} KudzuTentacleSceneParams;

typedef struct KudzuTentacleSceneState {
    char pad_00[0xD4];
    void *effects;                          /* 0xD4 */
} KudzuTentacleSceneState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0xC];
    Sub *sub;                               /* 0x48 */
    ApeObj *object;                         /* 0x4C */
    char pad_50[4];
    KudzuTentacleSceneParams *params;       /* 0x54 */
    KudzuTentacleSceneState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;               /* 0x74 */
};

extern Moby *D_L23_0020C594;
extern const AVec3 _10AVec3Const$ONE;

extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void KudzuTentacleScene_PostAnimCallback__FP4Moby(Moby *self);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Dirty__6ApeObj(ApeObj *object);

static __inline__ void SetVec(AVec3 *a, float x, float y, float z)
{
    a->v.x = x;
    a->v.y = y;
    a->v.z = z;
}

static __inline__ unsigned char IsNear(float a, float b, float epsilon)
{
    if (!(__builtin_fabsf(a - b) < epsilon))
        return 0;
    return 1;
}

static __inline__ void SetUnitScale(ApeObj *object, unsigned char unit)
{
    object->scaled = !unit;
}

/* Notes whether the scale is anything but one. */
static __inline__ void UpdateUnitScale(ApeObj *object, const AVec3 *a, const AVec3 *b, float epsilon)
{
    SetUnitScale(object, IsNear(a->v.x, b->v.x, epsilon) && IsNear(a->v.y, b->v.y, epsilon)
        && IsNear(a->v.z, b->v.z, epsilon));
}

static __inline__ void SetScale(ApeObj *object, const AVec3 *scale)
{
    object->scale.q = scale->q;
    UpdateUnitScale(object, &object->scale, &_10AVec3Const$ONE, 0.00001f);
    Dirty__6ApeObj(object);
}

int KudzuTentacleScene_Init__FP4Moby(Moby *self)
{
    KudzuTentacleSceneParams *params = self->params;
    KudzuTentacleSceneState *state = self->state;

    if (!MOBY_InitMobyLink__FP8MobyLinkb(&params->target, 0)
        || !MOBY_InitMobyLink__FP8MobyLinkb(&params->unk_08, 0)
        || !MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger)) {
        return 0;
    }
    GU_ClampToFloor__FP4VEC3fPfb(&self->pos, 3.0f, 0, 1);
    params->target.moby->flags |= 0x10;
    self->drawFlags = 0xFFFA;
    self->sub->postAnim = KudzuTentacleScene_PostAnimCallback__FP4Moby;
    state->effects = 0;
    D_L23_0020C594 = self;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    if (D_L23_0020C594->object != 0) {
        AVec3 scale;
        AVec3 value;

        scale.q = D_L23_0020C594->object->scale.q;
        SetVec(&value, 1.6f, 1.6f, 1.6f);
        scale.q = value.q;
        SetScale(D_L23_0020C594->object, &scale);
    }
    return 1;
}
