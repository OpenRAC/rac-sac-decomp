/* GCSMAXI_Emit__FPC17GCS_EntitySpawner -- 1196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits one actor for a spawner: picks its start point in the spawn volume, aims
 * it at the spawner position with a random scale, resets its animation, motors,
 * turrets and two jets, runs the reset callback of every state of its type and
 * enters state 0.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_10EB08.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct SampleDesc SampleDesc;
typedef struct { char data[0x20]; } Pool;
typedef struct Actor Actor;

typedef struct {
    float a, b, c;
} Counts;

typedef struct { char data[0x54]; } LWANIM_Context;
typedef struct FactorHolder FactorHolder;

typedef struct {
    SampleDesc *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int class_index;
    float f04;
    char pad08[0x10C];
    char recoil[1];
} ActorConfig;

typedef struct {
    char pad00[4];
    unsigned int flags;
    int parameter;
    int sample_index;
    int sample_count;
    char pad14[4];
    Vec3 position;
    char pad24[4];
    float f28;
    SpawnRange *range;
    ActorConfig *config;
} SpawnArgs;

typedef struct {
    void (*init)(Actor *);
    char pad04[4];
    void (*enter)(Actor *);
    char pad0C[0x10];
} StateCallbacks;

typedef struct {
    StateCallbacks *table;
    int count;
} CallbackTable;

typedef struct {
    char data[0x68];
} Jet;

struct Actor {
    char pad00[4];
    int state;
    unsigned char flag08;
    unsigned char flag09;
    unsigned char flag0A;
    char pad0B[0x31];
    Transform basis;
    Transform rotation;
    Transform transform;
    Transform translated;
    char motor[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad224[0xC];
    float scale;
    float f234;
    float f238;
    float f23C;
    float f240;
    char pad244[0x90];
    ActorConfig *config;
    const void *callbacks;
    LWANIM_Context animation;
    Jet jets[2];
    Counts counts;
    int parameter;
    char recoil[0x24];
    char knock[4];
};

typedef struct {
    char pad00[0x18];
    Vec3 fallback_axis;
} SceneBasis;

typedef struct {
    Pool pool;
    char model[0x1C];
    char animations[4];
} ActorSystem;

extern ActorSystem D_L24_003A4870;
extern SceneBasis D_L24_003A3078;
extern CallbackTable D_L24_0025BB38[];
extern const unsigned char D_L24_0025BB40[];
extern FactorHolder D_L24_003A4A58;
extern char D_L24_00224488[];
extern Vec3 D_L24_0025B870;
extern char D_L24_0035AF28[];
extern Vec3 D_L24_0025B890[2];

extern Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *, Pool *, int);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(Vec3 *, Vec3 *, SampleDesc *, float);
extern float sqrtf(float);
extern int rand(void);
extern void LWANIM_ContextCreate__FP14LWANIM_Context(LWANIM_Context *);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *, Vec3 *, Vec3 *);
extern void VEC_SetIdentity__FP8MATRIX43(Transform *);
extern void GCSMAXI_TurretReset__FP13GCSMAXI_Actor(Actor *);
extern void LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(void *, void *, FactorHolder *, float, float);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(void *);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(Transform *, const void *);
extern void GCSENEMY_RecoilMotorReset__FP32GCSENEMY_RecoilMotorInstanceDataPC26GCSENEMY_RecoilMotorConfig(char *, char *);
extern void GCSENEMY_KnockMotorReset__FP31GCSENEMY_KnockMotorInstanceDataPC25GCSENEMY_KnockMotorConfig(char *, char *);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(Transform *, Transform *, Transform *);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(Transform *, void *, const Transform *, float, float, float);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(Transform *, void *, const Transform *, float, float, float);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int, Transform *, float, float, float);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(Jet *, char *, Transform *, Vec3 *, Vec3 *);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *, int);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void SetDirection(Transform *t, Vec3 *direction)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&t->axis[0], &t->axis[1], direction);
    Copy3(&t->axis[2], direction);
}

static __inline__ float RandomBetween(float low, float high)
{
    float span = high - low;

    return low + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Multiply(Transform *out, Transform *a, Transform *b)
{
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, a, b);
}

static __inline__ void Scale(Transform *out, const Transform *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ void ClearCounts(Counts *counts)
{
    counts->c = 0;
    counts->a = 0;
    counts->b = 0;
}

static __inline__ void ScaleInPlace(Transform *t, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, t, scale, scale, scale);
}

static __inline__ void Translate(Transform *out, const Transform *in, const Vec3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, in, offset->x, offset->y, offset->z);
}

static __inline__ void NormalizeOr(Vec3 *out, const Vec3 *v, const Vec3 *fallback)
{
    float squared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (squared < 9.5367431640625e-07f) {
        Copy3(out, fallback);
    } else {
        float length = Sqrt(squared);
        float inverse = 1.0f / length;

        out->x = inverse * v->x;
        out->y = inverse * v->y;
        out->z = inverse * v->z;
    }
}

static __inline__ void ResetFlags(Actor *actor)
{
    actor->flag08 = 0;
    actor->flag0A = 0;
    actor->flag09 = 0;
}

static __inline__ void SetState(Actor *actor, int state)
{
    StateCallbacks *entry;

    actor->state = state;
    entry = &D_L24_0025BB38[actor->config->class_index].table[state];
    if (entry->enter)
        entry->enter(actor);
}

static __inline__ void InitStates(Actor *actor)
{
    CallbackTable *table = &D_L24_0025BB38[actor->config->class_index];
    StateCallbacks *state = table->table;
    StateCallbacks *end = state + table->count;

    for (; state != end; ++state)
        if (state->init)
            state->init(actor);
}

void GCSMAXI_Emit__FPC17GCS_EntitySpawner(SpawnArgs *args)
{
    Vec3 sample;
    Vec3 sample_direction;
    Vec3 position;
    Vec3 direction;
    Vec3 axis;
    Transform transform;
    int allocated;
    float f28 = args->f28;
    SpawnRange *range = args->range;
    ActorConfig *config = args->config;
    const SceneBasis *scene = &D_L24_003A3078;
    Actor *actor;
    float scale;
    float model_scale;
    float phase;
    unsigned int i;

    actor = ACTOR_Emit__FPiP12ACTOR_Troupei(&allocated, &D_L24_003A4870.pool, 1);
    if (!allocated)
        return;

    phase = (float)args->sample_index / (float)args->sample_count;
    GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&sample, &sample_direction, range->sample, phase);
    Copy3(&position, &args->position);
    Subtract(&direction, &position, &sample);
    NormalizeOr(&axis, &direction, &scene->fallback_axis);
    scale = range->minimum_scale;
    scale = RandomBetween(scale, range->maximum_scale);
    LWANIM_ContextCreate__FP14LWANIM_Context(&actor->animation);
    actor->f234 = f28;
    SetDirection(&actor->basis, &axis);
    actor->scale = scale;
    Copy3(&actor->basis.position, &position);
    actor->sample_position = sample;
    actor->position = position;
    actor->callbacks = D_L24_0025BB40;
    actor->config = config;
    actor->f238 = config->f04;
    actor->f240 = 1.0f;
    VEC_SetIdentity__FP8MATRIX43(&actor->rotation);
    actor->f23C = 0.0f;
    actor->parameter = args->parameter;
    ResetFlags(actor);
    GCSMAXI_TurretReset__FP13GCSMAXI_Actor(actor);
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(D_L24_003A4870.animations, &actor->animation, &D_L24_003A4A58, 0.0f, 1.0f);

    GCSENEMY_MotorReset__FP14GCSENEMY_Motor(actor->motor);
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->rotation, actor->motor);
    GCSENEMY_RecoilMotorReset__FP32GCSENEMY_RecoilMotorInstanceDataPC26GCSENEMY_RecoilMotorConfig(actor->recoil, config->recoil);
    GCSENEMY_KnockMotorReset__FP31GCSENEMY_KnockMotorInstanceDataPC25GCSENEMY_KnockMotorConfig(actor->knock, D_L24_00224488);
    Multiply(&transform, &actor->rotation, &actor->basis);
    Scale(&actor->transform, &transform, actor->scale);
    model_scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4870.model, 0);
    Translate(&actor->translated, &actor->transform, &D_L24_0025B870);
    ScaleInPlace(&actor->translated, model_scale);
    ClearCounts(&actor->counts);
    for (i = 0; i < 2; ++i)
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(&actor->jets[i], D_L24_0035AF28, &actor->transform, &D_L24_0025B890[i], &transform.axis[2]);
    InitStates(actor);
    SetState(actor, 0);
}
