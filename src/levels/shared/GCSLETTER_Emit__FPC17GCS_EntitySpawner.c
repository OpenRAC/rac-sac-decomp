/* GCSLETTER_Emit__FPC17GCS_EntitySpawner -- 728 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a letter for an entity spawner: picks its place and direction in the
 * emitter volume, gives it a random scale, creates its model and motor and
 * enters its first state. The word at 0x240 is cleared twice.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 axis[3];
    VEC3 position;
} MATRIX43;

typedef struct GCSENEMY_VolumeHeader GCSENEMY_VolumeHeader;
typedef struct ApeGeomDef ApeGeomDef;
typedef struct ApeGeomInstance ApeGeomInstance;
typedef struct GCSLETTER_Actor GCSLETTER_Actor;

typedef struct GCSENEMY_Emitter {
    GCSENEMY_VolumeHeader *volume;  /* 0x00 */
    float minScale;                 /* 0x04 */
    float maxScale;                 /* 0x08 */
} GCSENEMY_Emitter;

typedef struct GCSLETTER_Config {
    int behavior;                   /* 0x00 */
    float health;                   /* 0x04 */
} GCSLETTER_Config;

typedef struct GCS_EntitySpawner {
    char pad_00[4];
    unsigned int flags;             /* 0x04 */
    unsigned short payload;         /* 0x08 */
    int index;                      /* 0x0C */
    int count;                      /* 0x10 */
    char pad_14[4];
    VEC3 goal;                      /* 0x18 */
    char pad_24[4];
    float field_28;                 /* 0x28 */
    GCSENEMY_Emitter *emitter;      /* 0x2C */
    GCSLETTER_Config *config;       /* 0x30 */
} GCS_EntitySpawner;

typedef struct GCSENEMY_Motor {
    int words[68];
} GCSENEMY_Motor;

typedef struct StateFuncs {
    void (*create)(GCSLETTER_Actor *actor);     /* 0x00 */
    char pad_04[4];
    void (*enter)(GCSLETTER_Actor *actor);      /* 0x08 */
    char pad_0C[0x10];
} StateFuncs;

typedef struct StateTable {
    StateFuncs *states;             /* 0x00 */
    int count;                      /* 0x04 */
} StateTable;

struct GCSLETTER_Actor {
    char pad_000[4];
    int state;                      /* 0x004 */
    char pad_008[0x64];
    MATRIX43 basis;                 /* 0x06C */
    MATRIX43 local;                 /* 0x09C */
    MATRIX43 world;                 /* 0x0CC */
    unsigned char flags;            /* 0x0FC */
    unsigned char events;           /* 0x0FD */
    unsigned short payload;         /* 0x0FE */
    GCSENEMY_Motor motor;           /* 0x100 */
    VEC3 start;                     /* 0x210 */
    VEC3 goal;                      /* 0x21C */
    char pad_228[0xC];
    float scale;                    /* 0x234 */
    float field_238;                /* 0x238 */
    float health;                   /* 0x23C */
    int field_240;                  /* 0x240 */
    GCSLETTER_Config *config;       /* 0x244 */
    void (*const *callbacks)(void); /* 0x248 */
    ApeGeomInstance *instance;      /* 0x24C */
};

typedef struct GCS_State {
    char pad_000[0x54C];
    ApeGeomDef *letterModel;        /* 0x54C */
} GCS_State;

extern char D_L24_003A4830[];
extern GCS_State *g_gcs;
extern StateTable D_L24_0025B800;
extern const int D_L24_0025B808[];
extern void (*const D_L24_0025B810[])(void);

extern GCSLETTER_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, void *troupe, int count);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(VEC3 *position, VEC3 *direction, const GCSENEMY_VolumeHeader *volume, float t);
extern int rand(void);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *left, VEC3 *up, const VEC3 *forward);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *matrix);
extern ApeGeomInstance *Create__18ApeGeomInstanceMgrP10ApeGeomDef(ApeGeomDef *def);
extern void SetVisible__6ApeObjbT1(ApeGeomInstance *self, int visible, int recurse);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(GCSENEMY_Motor *motor);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *out, GCSENEMY_Motor *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *in, float x, float y, float z);

static __inline__ void Copy(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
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

static __inline__ void UpdateMatrix(GCSLETTER_Actor *self)
{
    MATRIX43 matrix;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&matrix, &self->local, &self->basis);
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&self->world, 0, &matrix, self->scale, self->scale, self->scale);
}

static __inline__ void CreateStates(GCSLETTER_Actor *self)
{
    StateFuncs *state = D_L24_0025B800.states;
    StateFuncs *end = state + D_L24_0025B800.count;

    for (; state != end; state++) {
        if (state->create != 0) {
            state->create(self);
        }
    }
}

static __inline__ void EnterState(GCSLETTER_Actor *self, int state)
{
    StateFuncs *funcs;

    self->state = state;
    funcs = D_L24_0025B800.states + state;
    if (funcs->enter != 0) {
        funcs->enter(self);
    }
}

void GCSLETTER_Emit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner)
{
    VEC3 position;
    VEC3 direction;
    int ok;
    float field_28 = spawner->field_28;
    GCSENEMY_Emitter *emitter;
    GCSLETTER_Config *config;
    const int *firstState;
    float t;
    float scale;
    GCSLETTER_Actor *self;

    self = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, D_L24_003A4830, 1);
    if (ok == 0) {
        return;
    }
    emitter = spawner->emitter;
    config = spawner->config;
    firstState = &D_L24_0025B808[config->behavior];
    t = (float)spawner->index / (float)spawner->count;
    GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&position, &direction, emitter->volume, t);
    scale = RandRange(emitter->minScale, emitter->maxScale);
    self->field_238 = field_28;
    SetForward(&self->basis, &direction);
    self->scale = scale;
    Copy(&self->basis.position, &position);
    self->start = position;
    self->goal = spawner->goal;
    self->callbacks = D_L24_0025B810;
    self->config = config;
    self->health = config->health;
    VEC_SetIdentity__FP8MATRIX43(&self->local);
    self->field_240 = 0;
    self->flags = 0;
    self->events = 0;
    self->payload = spawner->payload;
    self->field_240 = 0;
    if (spawner->flags & 1) {
        self->flags = 2;
    }
    self->instance = Create__18ApeGeomInstanceMgrP10ApeGeomDef(g_gcs->letterModel);
    SetVisible__6ApeObjbT1(self->instance, 1, 0);
    CreateStates(self);
    GCSENEMY_MotorReset__FP14GCSENEMY_Motor(&self->motor);
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&self->local, &self->motor);
    UpdateMatrix(self);
    EnterState(self, *firstState);
}
