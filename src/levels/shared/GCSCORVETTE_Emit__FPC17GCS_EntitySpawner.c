/* GCSCORVETTE_Emit__FPC17GCS_EntitySpawner -- 1316 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a corvette from a spawn record: picks its start point and size, turns
 * it toward the requested position, resets its animation, turrets, launchers,
 * motor and jets, builds its matrices and enters its first state.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_106A90.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 axis[3];
    Vec3 position;
} Transform;

typedef struct VolumeHeader VolumeHeader;
typedef struct { char data[0x20]; } Pool;
typedef struct { char data[0x1C]; } ModelFile;
typedef struct Corvette Corvette;

typedef struct {
    float a, b, c;
} JetCounts;

typedef struct {
    char data[0x54];
} Animation;
typedef struct AnimationState AnimationState;

typedef struct {
    VolumeHeader *sample;
    float minimum_scale;
    float maximum_scale;
} SpawnRange;

typedef struct {
    int class_index;
    float f04;
} CorvetteConfig;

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
    CorvetteConfig *config;
} SpawnArgs;

typedef struct {
    void (*init)(Corvette *);
    char pad04[4];
    void (*enter)(Corvette *);
    char pad0C[0x10];
} StateCallbacks;

typedef struct {
    StateCallbacks *table;
    int count;
} CallbackTable;

typedef struct {
    char data[0x68];
} JetEffect;

typedef struct {
    char pad00[0x2D];
    unsigned char active;
    char pad2E[2];
} Turret;

typedef struct {
    float weight;
    int count;
} Slot;

typedef struct {
    char data[0x14];
} Launcher;

struct Corvette {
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
    Transform scaled;
    char motor[0x110];
    Vec3 sample_position;
    Vec3 position;
    char pad254[0xC];
    float scale;
    float f264;
    float f268;
    float f26C;
    float f270;
    float f274;
    Turret turrets[8];
    Slot slots[2];
    Launcher launchers[2];
    CorvetteConfig *config;
    const void *callbacks;
    Animation animation;
    JetEffect jets[3];
    JetCounts counts;
    int parameter;
};

typedef struct {
    char pad00[0x18];
    Vec3 fallback_axis;
} SceneBasis;

typedef struct {
    Pool pool;
    ModelFile model;
    char animations[4];
} CorvetteTroupe;

extern CorvetteTroupe D_L24_003A43B0;
extern SceneBasis D_L24_003A3078;
extern CallbackTable D_L24_0025B6B0[];
extern const unsigned char D_L24_0025B6B8[];
extern AnimationState D_L24_003A47A0;
extern Vec3 D_L24_0025AF88;
extern char *D_L24_00224288[3];
extern float D_L24_0025AFC8[3][3];
extern Corvette *ACTOR_Emit__FPiP12ACTOR_Troupei(int *, Pool *, int);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(Vec3 *, Vec3 *, VolumeHeader *, float);
extern float sqrtf(float);
extern int rand(void);
extern void LWANIM_ContextCreate__FP14LWANIM_Context(Animation *);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const ModelFile *, int);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *, Vec3 *, Vec3 *);
extern void VEC_SetIdentity__FP8MATRIX43(Transform *);
extern void GCSCORVETTE_TurretReset__FP17GCSCORVETTE_Actor(Corvette *);
extern void GCSCORVETTE_LauncherReset__FP20GCSCORVETTE_Launcher(Launcher *);
extern void LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(void *, void *, AnimationState *, float, float);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(void *);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(Transform *, const void *);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(Transform *, Transform *, Transform *);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(Transform *, int, const Transform *, float, float, float);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(Transform *, int, const Transform *, float, float, float);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(char *, char *, Transform *, float *, Vec3 *);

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

static __inline__ void ClearJetCounts(JetCounts *counts)
{
    counts->c = 0;
    counts->a = 0;
    counts->b = 0;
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

static __inline__ void ClearTurrets(Turret *turrets)
{
    int i;

    for (i = 0; i < 8; i++)
        turrets[i].active = 0;
}

static __inline__ void ResetSlots(Corvette *corvette)
{
    int i;

    for (i = 0; i < 2; i++) {
        corvette->slots[i].weight = 1.0f;
        corvette->slots[i].count = 0;
    }
}

static __inline__ void ResetLaunchers(Corvette *corvette)
{
    unsigned int i;

    for (i = 0; i < 2; ++i)
        GCSCORVETTE_LauncherReset__FP20GCSCORVETTE_Launcher(&corvette->launchers[i]);
}

static __inline__ void ResetFlags(Corvette *corvette)
{
    corvette->flag08 = 0;
    corvette->flag0A = 0;
    corvette->flag09 = 0;
}

static __inline__ void SetState(Corvette *corvette, int state)
{
    StateCallbacks *entry;

    corvette->state = state;
    entry = &D_L24_0025B6B0[corvette->config->class_index].table[state];
    if (entry->enter)
        entry->enter(corvette);
}

static __inline__ void InitStates(Corvette *corvette)
{
    CallbackTable *table = &D_L24_0025B6B0[corvette->config->class_index];
    StateCallbacks *state = table->table;
    StateCallbacks *end = state + table->count;

    for (; state != end; ++state)
        if (state->init)
            state->init(corvette);
}

void GCSCORVETTE_Emit__FPC17GCS_EntitySpawner(SpawnArgs *args)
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
    CorvetteConfig *config = args->config;
    const SceneBasis *scene = &D_L24_003A3078;
    Corvette *corvette;
    float scale;
    float phase;
    unsigned int i;

    corvette = ACTOR_Emit__FPiP12ACTOR_Troupei(&allocated, &D_L24_003A43B0.pool, 1);
    if (!allocated)
        return;

    phase = (float)args->sample_index / (float)args->sample_count;
    GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&sample, &sample_direction, range->sample, phase);
    Copy3(&position, &args->position);
    Subtract(&direction, &position, &sample);
    NormalizeOr(&axis, &direction, &scene->fallback_axis);
    scale = range->minimum_scale;
    scale = RandomBetween(scale, range->maximum_scale);
    LWANIM_ContextCreate__FP14LWANIM_Context(&corvette->animation);
    corvette->f268 = f28;
    corvette->f264 = 0.0f;
    SetDirection(&corvette->basis, &axis);
    corvette->scale = scale;
    Copy3(&corvette->basis.position, &position);
    corvette->sample_position = sample;
    corvette->position = position;
    corvette->callbacks = D_L24_0025B6B8;
    corvette->config = config;
    corvette->f26C = config->f04;
    corvette->f270 = 1.0f;
    VEC_SetIdentity__FP8MATRIX43(&corvette->rotation);
    corvette->f274 = 0.0f;
    corvette->parameter = args->parameter;
    ResetFlags(corvette);
    ClearTurrets(corvette->turrets);
    GCSCORVETTE_TurretReset__FP17GCSCORVETTE_Actor(corvette);
    ResetSlots(corvette);
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(D_L24_003A43B0.animations, &corvette->animation, &D_L24_003A47A0, 0.0f, 1.0f);

    GCSENEMY_MotorReset__FP14GCSENEMY_Motor(corvette->motor);
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&corvette->rotation, corvette->motor);
    Multiply(&transform, &corvette->rotation, &corvette->basis);
    Scale(&corvette->transform, &transform, corvette->scale);
    Translate(&corvette->translated, &corvette->transform, &D_L24_0025AF88);
    Scale(&corvette->scaled, &corvette->translated, LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&D_L24_003A43B0.model, 0));
    ResetLaunchers(corvette);
    ClearJetCounts(&corvette->counts);
    for (i = 0; i < 3; ++i)
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(corvette->jets[i].data, D_L24_00224288[i], &corvette->transform, D_L24_0025AFC8[i], &transform.axis[2]);
    InitStates(corvette);
    SetState(corvette, 0);
}
