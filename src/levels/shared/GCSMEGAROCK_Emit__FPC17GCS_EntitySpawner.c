/* GCSMEGAROCK_Emit__FPC17GCS_EntitySpawner -- 1852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a mega rock for an entity spawner: picks its place in the emitter volume,
 * turns it from there toward its goal, gives it a random scale, creates its animation,
 * turrets, doors, launchers, motors, jets and sound, and enters its first state.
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
typedef struct GCSMEGAROCK_Actor GCSMEGAROCK_Actor;

typedef struct {
    GCSENEMY_VolumeHeader *volume;  /* 0x00 */
    float minScale;                 /* 0x04 */
    float maxScale;                 /* 0x08 */
} GCSENEMY_Emitter;

typedef struct {
    int words[3];
} GCSENEMY_TurretConfig;

typedef struct {
    char data[0x30];
} GCSENEMY_Turret;

typedef struct {
    float position;                 /* 0x00 */
    float speed;                    /* 0x04 */
} Door;

typedef struct {
    char data[0x14];
} GCSMEGAROCK_Launcher;

/* What the collision of one part of the rock refers to. */
typedef struct {
    void (*const *callbacks)(void); /* 0x00 */
    struct GCSMEGAROCK_Actor *actor;    /* 0x04 */
} Part;

typedef struct {
    char pad_00[4];
    int bone;                       /* 0x04 */
    char pad_08[0xC4];
} TurretBone;

typedef struct {
    int stateTable;                 /* 0x000 */
    float field_04;                 /* 0x004 */
    float field_08;                 /* 0x008 */
    char pad_00C[0xC0];
    float turretDelay;              /* 0x0CC */
    float turretPeriod;             /* 0x0D0 */
    char pad_0D4[0x14];
    GCSENEMY_TurretConfig turrets[4];   /* 0x0E8 */
    char pad_118[0x98];
    char recoil[4];                 /* 0x1B0 */
} GCSMEGAROCK_Config;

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
    GCSMEGAROCK_Config *config;      /* 0x30 */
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
    void (*create)(GCSMEGAROCK_Actor *actor);    /* 0x00 */
    char pad_04[4];
    void (*enter)(GCSMEGAROCK_Actor *actor);     /* 0x08 */
    char pad_0C[0x10];
} StateFuncs;

typedef struct {
    StateFuncs *states;             /* 0x00 */
    int count;                      /* 0x04 */
} StateTable;

struct GCSMEGAROCK_Actor {
    char pad_000[4];
    int state;                      /* 0x004 */
    unsigned char flags;            /* 0x008 */
    unsigned char events;           /* 0x009 */
    unsigned char visible;          /* 0x00A */
    char pad_00B[0x19D];
    MATRIX43 basis;                 /* 0x1A8 */
    MATRIX43 local;                 /* 0x1D8 */
    MATRIX43 world;                 /* 0x208 */
    MATRIX43 render;                /* 0x238 */
    char motor[0x110];              /* 0x268 */
    void *roll;                     /* 0x378 */
    VEC3 start;                     /* 0x37C */
    VEC3 goal;                      /* 0x388 */
    char pad_394[0xC];
    float scale;                    /* 0x3A0 */
    float field_3A4;                /* 0x3A4 */
    float field_3A8;                /* 0x3A8 */
    int field_3AC;                  /* 0x3AC */
    float field_3B0;                /* 0x3B0 */
    GCSENEMY_Turret turrets[4];     /* 0x3B4 */
    ANIM_Manipulator turretBones[4];    /* 0x474 */
    ANIM_Manipulator manipulator;   /* 0x544 */
    float turretRecoil[4];          /* 0x578 */
    Door doors[1];                  /* 0x588 */
    GCSMEGAROCK_Launcher launchers[1];  /* 0x590 */
    GCSMEGAROCK_Config *config;     /* 0x5A4 */
    Part parts[5];                  /* 0x5A8 */
    LWANIM_Context context;         /* 0x5D0 */
    ANIM_Mixer mixer;               /* 0x5DC */
    JET_Effect jets[8];             /* 0x624 */
    JetCounters counters;           /* 0x964 */
    int field_970;                  /* 0x970 */
    char recoil[0x24];              /* 0x974 */
    char knock[0x1C];               /* 0x998 */
    GCSSOUND_Handle sound;          /* 0x9B4 */
    ApeInstance *instance;          /* 0x9C4 */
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

typedef struct MegaRockTroupe {
    char actors[0x1C];              /* 0x00 */
    int material;                   /* 0x1C */
    LWMODEL_File model;             /* 0x20 */
    int anim[2];                    /* 0x34 */
    LWANIM_Table table;             /* 0x3C */
} MegaRockTroupe;

typedef struct LWANIM_State {
    int words[7];
} LWANIM_State;

typedef void (*MotorUpdate)(MATRIX43 *out, void *data, float weight);
extern MegaRockTroupe D_L24_003A4A78;
extern LWANIM_State D_L24_003A4FA0[];
extern MATRIX43 D_L24_003A3078;
extern void (*const D_L24_0025C048[])(void);
extern StateTable D_L24_0025C040[];
extern TurretBone D_L24_0025BC68[4];
extern int D_L24_002247C4;
extern char D_L24_002245D8[];
extern char D_L24_0035B7B8[];
extern VEC3 D_L24_0025BBA0;
extern VEC3 D_L24_0025BBE0[8];
extern GCSMEGAROCK_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, void *troupe, int count);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(VEC3 *position, VEC3 *direction, const GCSENEMY_VolumeHeader *volume, float t);
extern float sqrtf(float x);
extern int rand(void);
extern void LWANIM_ContextCreate__FP14LWANIM_Context(LWANIM_Context *context);
extern void ANIM_InitMixer__FP10ANIM_Mixer(ANIM_Mixer *mixer);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern void SetVisible__6ApeObjbT1(ApeInstance *self, int visible, int recurse);
extern Compositor *CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(ApeInstance *instance, unsigned int count);
extern void GCSMEGAROCK_LauncherReset__FP20GCSMEGAROCK_Launcher(GCSMEGAROCK_Launcher *launcher);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(GCSENEMY_Turret *turret, const GCSENEMY_TurretConfig *config, float delay, float period);
extern void GCSENEMY_RollMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(MATRIX43 *out, void *data, float weight);
extern void *GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(char *motor, MotorUpdate update, float rate);
extern void GCSENEMY_RollMotorReset__FP30GCSENEMY_RollMotorInstanceDataf(void *data, float value);
extern void GCSMEGAROCK_TurretReset__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *self);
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

static __inline__ void UpdateMatrix(GCSMEGAROCK_Actor *self, MATRIX43 *matrix)
{
    float scale;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(matrix, &self->local, &self->basis);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&self->world, 0, matrix, self->scale, self->scale, self->scale);
    scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(&D_L24_003A4A78.model, 0);
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&self->render, 0, &self->world, D_L24_0025BBA0.x, D_L24_0025BBA0.y, D_L24_0025BBA0.z);
    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &self->render, scale, scale, scale);
}

/* Lets one turret fire; hard and easy games scale its period. */
static __inline__ void ActivateTurret(GCSMEGAROCK_Actor *self, int turret, float delay, float period)
{
    const GCSENEMY_TurretConfig *turretConfig = &self->config->turrets[turret];
    float scaled;

    scaled = period;
    scaled *= MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    GCSENEMY_TurretActivate__FP15GCSENEMY_TurretPC21GCSENEMY_TurretConfigff(&self->turrets[turret], turretConfig, delay, scaled);
}

void GCSMEGAROCK_Emit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner)
{
    VEC3 position;
    VEC3 direction;
    VEC3 goal;
    VEC3 offset;
    VEC3 forward;
    MATRIX43 matrix;
    int ok;
    const MATRIX43 *camera = &D_L24_003A3078;
    MegaRockTroupe *troupe = &D_L24_003A4A78;
    float field_28 = spawner->field_28;
    GCSENEMY_Emitter *emitter = spawner->emitter;
    float t;
    float scale;
    AnimDef *def;
    void *roll;
    unsigned int i;
    float minScale;
    float maxScale;
    unsigned int part;
    unsigned int launcher;
    int door;
    int bone;
    ApeInstance *instance;
    const StateTable *table;
    StateFuncs *state;
    StateFuncs *end;
    StateFuncs *first;
    GCSMEGAROCK_Config *config;
    GCSMEGAROCK_Actor *self;

    config = spawner->config;
    self = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, troupe, 1);
    if (ok == 0) {
        return;
    }
    t = (float)spawner->index / (float)spawner->count;
    GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&position, &direction, emitter->volume, t);
    Copy(&goal, &spawner->goal);
    Sub(&offset, &goal, &position);
    NormalizeOr(&forward, &offset, &camera->axis[2]);
    minScale = emitter->minScale;
    maxScale = emitter->maxScale;
    scale = RandRange(minScale, maxScale);
    LWANIM_ContextCreate__FP14LWANIM_Context(&self->context);
    ANIM_InitMixer__FP10ANIM_Mixer(&self->mixer);
    self->field_3A4 = field_28;
    SetForward(&self->basis, &forward);
    self->scale = scale;
    Copy(&self->basis.position, &goal);
    self->start = position;
    self->goal = goal;
    self->config = config;
    for (part = 0; part < 5; part++) {
        self->parts[part].callbacks = D_L24_0025C048;
        self->parts[part].actor = self;
    }
    self->field_3A8 = config->field_04;
    self->field_3B0 = 1.0f;
    VEC_SetIdentity__FP8MATRIX43(&self->local);
    self->field_3AC = 0;
    self->field_970 = spawner->field_08;
    self->flags = 0;
    self->visible = 0;
    self->events = 0;
    def = troupe->model.def;
    if (def != 0) {
        instance = def->vtbl->create((char *)def + def->vtbl->createDelta, 5);
        self->instance = instance;
        SetVisible__6ApeObjbT1(instance, 0, 0);
        self->mixer.compositor = CreateSimpleCompositor__12ApeAnimationP11ApeInstanceUi(self->instance, 1);
    }
    GCSMEGAROCK_TurretReset__FP17GCSMEGAROCK_Actor(self);
    ActivateTurret(self, 2, config->turretDelay, config->turretPeriod);
    ActivateTurret(self, 1, config->turretDelay, config->turretPeriod);
    ActivateTurret(self, 0, config->turretDelay, config->turretPeriod);
    ActivateTurret(self, 3, config->turretDelay, config->turretPeriod);
    for (door = 0; door < 1; door++) {
        self->doors[door].position = 1.0f;
        self->doors[door].speed = 0.0f;
    }
    LWANIM_ImmediateSetActive__FP12LWANIM_TableP14LWANIM_ContextP12LWANIM_Stateff(&D_L24_003A4A78.table, &self->context, D_L24_003A4FA0, 0.0f, 1.0f);
    GCSENEMY_MotorReset__FP14GCSENEMY_Motor(self->motor);
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&self->local, self->motor);
    GCSENEMY_RecoilMotorReset__FP32GCSENEMY_RecoilMotorInstanceDataPC26GCSENEMY_RecoilMotorConfig(self->recoil, config->recoil);
    GCSENEMY_KnockMotorReset__FP31GCSENEMY_KnockMotorInstanceDataPC25GCSENEMY_KnockMotorConfig(self->knock, D_L24_002245D8);
    roll = GCSENEMY_MotorBlendActive__FP14GCSENEMY_MotorPFP8MATRIX43P26GCSENEMY_MotorInstanceDataf_vf(self->motor, GCSENEMY_RollMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf, 8.0f);
    GCSENEMY_RollMotorReset__FP30GCSENEMY_RollMotorInstanceDataf(roll, 0.0f);
    self->roll = roll;
    UpdateMatrix(self, &matrix);
    ClearCounters(&self->counters);
    for (i = 0; i < 8; i++) {
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(&self->jets[i], D_L24_0035B7B8, &self->world, &D_L24_0025BBE0[i], &matrix.axis[2]);
    }
    for (bone = 0; bone < 4; bone++) {
        ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->turretBones[bone], D_L24_0025BC68[bone].bone, 4);
        ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(&self->mixer, &self->turretBones[bone]);
        self->turretRecoil[bone] = config->field_08;
    }
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(&self->manipulator, D_L24_002247C4, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(&self->mixer, &self->manipulator);
    for (launcher = 0; launcher < 1; launcher++) {
        GCSMEGAROCK_LauncherReset__FP20GCSMEGAROCK_Launcher(&self->launchers[launcher]);
    }
    GCSSOUND_CreateHandle__FP15GCSSOUND_Handle(&self->sound);
    GCSSOUND_Play__F17GCSSOUND_SourceIDPC4VEC3P15GCSSOUND_HandlebT3(17, &self->world.position, &self->sound, 0, 0);
    table = &D_L24_0025C040[self->config->stateTable];
    state = table->states;
    end = state + table->count;
    for (; state != end; state++) {
        if (state->create != 0) {
            state->create(self);
        }
    }
    self->state = 0;
    first = D_L24_0025C040[self->config->stateTable].states;
    if (first->enter != 0) {
        first->enter(self);
    }
}
