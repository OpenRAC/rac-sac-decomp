/* GCSTRAWLER_Emit__FPC17GCS_EntitySpawner -- 1376 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a trawler for an entity spawner: picks its place in the emitter volume,
 * turns it from there toward its goal, gives it a random scale, creates its
 * animation, laser, motors, jets and sound, and enters its first state.
 * The direction that the volume gives is not used.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    VEC3 axis[3];
    VEC3 position;
} MATRIX43;

typedef struct GCSENEMY_VolumeHeader GCSENEMY_VolumeHeader;
typedef struct ApeInstance ApeInstance;
typedef struct Compositor Compositor;
typedef struct GCSTRAWLER_Actor GCSTRAWLER_Actor;

typedef struct {
    GCSENEMY_VolumeHeader *volume;  /* 0x00 */
    float minScale;                 /* 0x04 */
    float maxScale;                 /* 0x08 */
} GCSENEMY_Emitter;

typedef struct {
    int stateTable;                 /* 0x000 */
    float field_04;                 /* 0x004 */
    char pad_08[0x110];
    char recoil[4];                 /* 0x118 */
} GCSTRAWLER_Config;

typedef struct {
    char pad_00[8];
    int field_08;                   /* 0x08 */
    int index;                      /* 0x0C */
    int count;                      /* 0x10 */
    char pad_14[4];
    VEC3 goal;                      /* 0x18 */
    char pad_24[4];
    float field_28;                 /* 0x28 */
    GCSENEMY_Emitter *emitter;      /* 0x2C */
    GCSTRAWLER_Config *config;      /* 0x30 */
} GCS_EntitySpawner;

typedef struct {
    float a, b, c;
} JetCounters;

typedef struct {
    int id[4];
} GCSSOUND_Handle;

typedef struct {
    char data[0x68];
} JET_Effect;

typedef struct {
    int words[3];
} LWANIM_Context;

typedef struct {
    Compositor *compositor;         /* 0x00 */
    char pad_04[0x44];
} ANIM_Mixer;

typedef struct {
    char data[0x34];
} ANIM_Manipulator;

typedef struct {
    void (*create)(GCSTRAWLER_Actor *actor);    /* 0x00 */
    char pad_04[4];
    void (*enter)(GCSTRAWLER_Actor *actor);     /* 0x08 */
    char pad_0C[0x10];
} StateFuncs;

typedef struct {
    StateFuncs *states;             /* 0x00 */
    int count;                      /* 0x04 */
} StateTable;

struct GCSTRAWLER_Actor {
    char pad_000[4];
    int state;                      /* 0x004 */
    unsigned char flags;            /* 0x008 */
    unsigned char events;           /* 0x009 */
    unsigned char visible;          /* 0x00A */
    unsigned char tractorOn;        /* 0x00B */
    char pad_00C[0x30];
    char laser[0x34];               /* 0x03C */
    int field_70;                   /* 0x070 */
    int field_74;                   /* 0x074 */
    ANIM_Manipulator manipulator;   /* 0x078 */
    MATRIX43 basis;                 /* 0x0AC */
    MATRIX43 local;                 /* 0x0DC */
    MATRIX43 world;                 /* 0x10C */
    MATRIX43 render;                /* 0x13C */
    char motor[0x110];              /* 0x16C */
    VEC3 start;                     /* 0x27C */
    VEC3 goal;                      /* 0x288 */
    char pad_294[0xC];
    float scale;                    /* 0x2A0 */
    float field_2A4;                /* 0x2A4 */
    float field_2A8;                /* 0x2A8 */
    int field_2AC;                  /* 0x2AC */
    float field_2B0;                /* 0x2B0 */
    char turrets[0x90];             /* 0x2B4 */
    GCSTRAWLER_Config *config;      /* 0x344 */
    void (*const *callbacks)(void); /* 0x348 */
    LWANIM_Context context;         /* 0x34C */
    ANIM_Mixer mixer;               /* 0x358 */
    JET_Effect jets[2];             /* 0x3A0 */
    JetCounters counters;           /* 0x470 */
    int field_47C;                  /* 0x47C */
    char recoil[0x24];              /* 0x480 */
    char knock[0x1C];               /* 0x4A4 */
    GCSSOUND_Handle sound;          /* 0x4C0 */
    GCSSOUND_Handle tractorSound;   /* 0x4D0 */
    ApeInstance *instance;          /* 0x4E0 */
};

typedef struct AnimVtbl {
    char pad_00[0x50];
    short createDelta;              /* 0x50 */
    short createIndex;
    ApeInstance *(*create)(void *self, int type);   /* 0x54 */
} AnimVtbl;

typedef struct AnimDef {
    char pad_00[0xC];
    AnimVtbl *vtbl;                 /* 0x0C */
} AnimDef;

typedef struct LWMODEL_File {
    int words[4];
    AnimDef *def;                   /* 0x10 */
} LWMODEL_File;

typedef struct LWANIM_Table {
    int words[2];
} LWANIM_Table;

typedef struct TrawlerTroupe {
    char actors[0x1C];              /* 0x00 */
    int material;                   /* 0x1C */
    LWMODEL_File model;             /* 0x20 */
    int anim[2];                    /* 0x34 */
    LWANIM_Table table;             /* 0x3C */
} TrawlerTroupe;

typedef struct LWANIM_State {
    int words[7];
} LWANIM_State;

extern TrawlerTroupe D_L24_003A5040;
extern LWANIM_State D_L24_003A53C8[];
extern MATRIX43 D_L24_003A3078;
extern void (*const D_L24_0025C610[])(void);
extern StateTable D_L24_0025C608[];
extern int D_L24_00224EA0;
extern char D_L24_0025C540[];
extern char D_L24_00224D48[];
extern char D_L24_0035C5D8[];
extern VEC3 D_L24_0025C208;
extern VEC3 D_L24_0025C238[2];

extern GCSTRAWLER_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, void *troupe, int count);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(VEC3 *position, VEC3 *direction, const GCSENEMY_VolumeHeader *volume, float t);
extern float sqrtf(float x);
extern int rand(void);
extern void LWANIM_ContextCreate__FP14LWANIM_Context(LWANIM_Context *context);
extern void ANIM_InitMixer__FP10ANIM_Mixer(ANIM_Mixer *mixer);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern void SetVisible__6ApeObjbT1(ApeInstance *self, int visible, int recurse);
extern Compositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeInstance *instance, unsigned int count);
extern void DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(char *group, const char *config, int system);
extern void GCSTRAWLER_TurretReset__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self);
extern void LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(LWANIM_Table *table, LWANIM_Context *context, LWANIM_State *state, float time, float rate);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(char *motor);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *out, char *motor);
extern void GCSENEMY_RecoilMotorReset__FP32GCSENEMY_RecoilMotorInstanceDataPC26GCSENEMY_RecoilMotorConfig(char *data, const char *config);
extern void GCSENEMY_KnockMotorReset__FP31GCSENEMY_KnockMotorInstanceDataPC25GCSENEMY_KnockMotorConfig(char *data, const char *config);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(const LWMODEL_File *file, int index);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *matrix, float x, float y, float z);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(JET_Effect *effect, const char *config, const MATRIX43 *matrix, const VEC3 *offset, const VEC3 *forward);
extern void GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(GCSSOUND_Handle *handle);
extern void GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(int source, const VEC3 *pos, GCSSOUND_Handle *handle, unsigned char loop, unsigned char force);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(ANIM_Manipulator *manipulator, unsigned int bone, unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(ANIM_Mixer *mixer, ANIM_Manipulator *manipulator);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

/* Normalizes a vector, or takes the default for one without a direction. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *other)
{
    float lengthSq = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSq < 9.5367431640625e-07f) {
        Copy(out, other);
    } else {
        float length = sqrtf(lengthSq);

        Scale(out, v, 1.0f / length);
    }
}

static __inline__ float RandRange(float lo, float hi)
{
    float span;

    span = hi - lo;
    return lo + span * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void SetForward(MATRIX43 *matrix, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&matrix->axis[0], &matrix->axis[1], forward);
    Copy(&matrix->axis[2], forward);
}

static __inline__ void ClearCounters(JetCounters *counters)
{
    counters->c = 0.0f;
    counters->a = 0.0f;
    counters->b = 0.0f;
}

static __inline__ void UpdateMatrix(GCSTRAWLER_Actor *self, MATRIX43 *matrix)
{
    float scale;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(matrix, &self->local, &self->basis);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&self->world, 0, matrix, self->scale, self->scale, self->scale);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&D_L24_003A5040.model, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->render, 0, &self->world, D_L24_0025C208.x, D_L24_0025C208.y, D_L24_0025C208.z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->render, scale, scale, scale);
}

static __inline__ void CreateStates(GCSTRAWLER_Actor *self)
{
    const StateTable *table = &D_L24_0025C608[self->config->stateTable];
    StateFuncs *state = table->states;
    StateFuncs *end = state + table->count;

    for (; state != end; state++) {
        if (state->create != 0) {
            state->create(self);
        }
    }
}

static __inline__ void EnterState(GCSTRAWLER_Actor *self, int state)
{
    StateFuncs *funcs;

    self->state = state;
    funcs = D_L24_0025C608[self->config->stateTable].states + state;
    if (funcs->enter != 0) {
        funcs->enter(self);
    }
}

void GCSTRAWLER_Emit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner)
{
    VEC3 position;
    VEC3 direction;
    VEC3 goal;
    VEC3 offset;
    VEC3 forward;
    MATRIX43 matrix;
    int ok;
    const MATRIX43 *camera = &D_L24_003A3078;
    TrawlerTroupe *troupe = &D_L24_003A5040;
    float field_28 = spawner->field_28;
    GCSENEMY_Emitter *emitter = spawner->emitter;
    GCSTRAWLER_Config *config = spawner->config;
    float t;
    float scale;
    GCSTRAWLER_Actor *self;
    AnimDef *def;
    unsigned int i;

    self = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, troupe, 1);
    if (ok == 0) {
        return;
    }
    t = (float)spawner->index / (float)spawner->count;
    GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&position, &direction, emitter->volume, t);
    Copy(&goal, &spawner->goal);
    Sub(&offset, &goal, &position);
    NormalizeOr(&forward, &offset, &camera->axis[2]);
    scale = RandRange(emitter->minScale, emitter->maxScale);
    LWANIM_ContextCreate__FP14LWANIM_Context(&self->context);
    ANIM_InitMixer__FP10ANIM_Mixer(&self->mixer);
    self->field_2A4 = field_28;
    SetForward(&self->basis, &forward);
    self->scale = scale;
    Copy(&self->basis.position, &goal);
    self->start = position;
    self->goal = goal;
    self->callbacks = D_L24_0025C610;
    self->config = config;
    self->field_2A8 = config->field_04;
    self->field_2B0 = 1.0f;
    self->tractorOn = 0;
    self->field_70 = 0;
    self->field_74 = 0;
    VEC_SetIdentity__FP8MATRIX43(&self->local);
    self->field_2AC = 0;
    self->field_47C = spawner->field_08;
    self->flags = 0;
    self->visible = 0;
    self->events = 0;
    def = troupe->model.def;
    if (def != 0) {
        self->instance = def->vtbl->create((char *)def + def->vtbl->createDelta, 5);
        SetVisible__6ApeObjbT1(self->instance, 0, 0);
        self->mixer.compositor = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(self->instance, 1);
    }
    DustyLaser_CreateGroup__FP15DustyLaserGroupPC16DustyLaserConfigi(self->laser, D_L24_0025C540, D_L24_00224EA0);
    GCSTRAWLER_TurretReset__FP16GCSTRAWLER_Actor(self);
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(&D_L24_003A5040.table, &self->context, D_L24_003A53C8, 0.0f, 1.0f);
    GCSENEMY_MotorReset__FP14GCSENEMY_Motor(self->motor);
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&self->local, self->motor);
    GCSENEMY_RecoilMotorReset__FP32GCSENEMY_RecoilMotorInstanceDataPC26GCSENEMY_RecoilMotorConfig(self->recoil, config->recoil);
    GCSENEMY_KnockMotorReset__FP31GCSENEMY_KnockMotorInstanceDataPC25GCSENEMY_KnockMotorConfig(self->knock, D_L24_00224D48);
    UpdateMatrix(self, &matrix);
    ClearCounters(&self->counters);
    for (i = 0; i < 2; i++) {
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(&self->jets[i], D_L24_0035C5D8, &self->world, &D_L24_0025C238[i], &matrix.axis[2]);
    }
    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(&self->sound);
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(14, &self->world.position, &self->sound, 0, 0);
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->manipulator, 7, 4);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(&self->mixer, &self->manipulator);
    CreateStates(self);
    EnterState(self, 0);
}
