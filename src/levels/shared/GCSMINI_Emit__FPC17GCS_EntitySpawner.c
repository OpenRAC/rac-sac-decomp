/* GCSMINI_Emit__FPC17GCS_EntitySpawner -- 744 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a new mini into the world for a spawner: places it in the spawn volume,
 * sets up its health, motor and jet, and enters its first state.
 *
 * The original clears turnSpeed twice with no read in between; both stores are
 * kept as the retail code performs them.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_111B38.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 position; } MATRIX43;

typedef struct GCSENEMY_VolumeHeader { int type; } GCSENEMY_VolumeHeader;
typedef struct GCSENEMY_Motor { char pad_00[0x110]; } GCSENEMY_Motor;
typedef struct GCSWORLD_Collider { const void *callbacks; } GCSWORLD_Collider;
typedef struct JET_Effect { char pad_00[0x30]; } JET_Effect;
typedef struct JET_EffectConfig { char pad_00[0xB0]; } JET_EffectConfig;
typedef struct ACTOR_Troupe { char pad_00[0x18]; } ACTOR_Troupe;

typedef struct GCSMINI_Config {
    int startState;                         /* 0x00 */
    float health;                           /* 0x04 */
} GCSMINI_Config;

typedef struct GCSMINI_SpawnArea {
    const GCSENEMY_VolumeHeader *volume;    /* 0x00 */
    float minScale;                         /* 0x04 */
    float maxScale;                         /* 0x08 */
} GCSMINI_SpawnArea;

typedef struct GCS_EntitySpawner {
    int unk_00;                             /* 0x00 */
    int flags;                              /* 0x04 */
    unsigned short reward;                  /* 0x08 */
    int index;                              /* 0x0C */
    int count;                              /* 0x10 */
    int unk_14;                             /* 0x14 */
    VEC3 home;                              /* 0x18 */
    int unk_24;                             /* 0x24 */
    float lifetime;                         /* 0x28 */
    const GCSMINI_SpawnArea *area;          /* 0x2C */
    const GCSMINI_Config *config;           /* 0x30 */
} GCS_EntitySpawner;

typedef struct Throttle {
    float value;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float target;                           /* 0x08 */
} Throttle;

typedef struct GCSMINI_Actor {
    struct GCSMINI_Actor *next;             /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x74];
    MATRIX43 matrix;                        /* 0x07C */
    MATRIX43 local;                         /* 0x0AC */
    MATRIX43 world;                         /* 0x0DC */
    unsigned char flags;                    /* 0x10C */
    unsigned char colliderFlags;            /* 0x10D */
    short reward;                           /* 0x10E */
    GCSENEMY_Motor motor;                   /* 0x110 */
    VEC3 start;                             /* 0x220 */
    VEC3 home;                              /* 0x22C */
    char pad_238[0xC];
    float scale;                            /* 0x244 */
    float lifetime;                         /* 0x248 */
    float health;                           /* 0x24C */
    float turnSpeed;                        /* 0x250 */
    const GCSMINI_Config *config;           /* 0x254 */
    GCSWORLD_Collider collider;             /* 0x258 */
    JET_Effect jet;                         /* 0x25C */
    char pad_28C[0x38];
    Throttle throttle;                      /* 0x2C4 */
} GCSMINI_Actor;

typedef struct StateInfo {
    void (*create)(GCSMINI_Actor *self);    /* 0x00 */
    void (*destroy)(GCSMINI_Actor *self);   /* 0x04 */
    void (*enter)(GCSMINI_Actor *self);     /* 0x08 */
    int rest[4];                            /* 0x0C */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025C0E0;
extern const int D_L24_0025C0E8[];
extern const int D_L24_0025C0F0[];
extern const VEC3 D_L24_0025C0D0;
extern ACTOR_Troupe D_L24_003A4FC0;
extern const JET_EffectConfig D_L24_0035C298;

extern int rand(void);
extern GCSMINI_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(VEC3 *pos, VEC3 *dir,
    const GCSENEMY_VolumeHeader *volume, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *m);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(GCSENEMY_Motor *motor);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *matrix, GCSENEMY_Motor *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(JET_Effect *effect,
    const JET_EffectConfig *config, const MATRIX43 *matrix, const VEC3 *pos, const VEC3 *dir);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float RandomFloat(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void MATRIX3_LookAt(MATRIX3 *m, const VEC3 *dir)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->row[0], &m->row[1], dir);
    VEC_Copy(&m->row[2], dir);
}

static __inline__ void CreateStates(GCSMINI_Actor *self)
{
    const StateInfo *info = D_L24_0025C0E0.states;
    const StateInfo *end = info + D_L24_0025C0E0.count;

    for (; info != end; info++) {
        if (info->create != 0) {
            info->create(self);
        }
    }
}

static __inline__ void EnterState(GCSMINI_Actor *self, int state)
{
    const StateInfo *info;

    self->state = state;
    info = &D_L24_0025C0E0.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ void UpdateMatrix(GCSMINI_Actor *self, MATRIX43 *world)
{
    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&self->local, &self->motor);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(world, &self->local, &self->matrix);
    MatrixScale(&self->world, world, self->scale);
}

static __inline__ void ThrottleReset(Throttle *throttle)
{
    throttle->target = 0.0f;
    throttle->value = 0.0f;
    throttle->speed = 0.0f;
}

void GCSMINI_Emit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner)
{
    VEC3 pos;
    VEC3 dir;
    MATRIX43 world;
    int ok;
    float lifetime = spawner->lifetime;
    GCSMINI_Actor *self = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L24_003A4FC0, 1);

    if (ok) {
        const GCSMINI_Config *config = spawner->config;
        const int *startState = &D_L24_0025C0E8[config->startState];
        const GCSMINI_SpawnArea *area = spawner->area;
        float t = (float)spawner->index / (float)spawner->count;
        float scale;

        GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&pos, &dir, area->volume, t);
        scale = RandomFloat(area->minScale, area->maxScale);
        self->lifetime = lifetime;
        MATRIX3_LookAt(&self->matrix.rotation, &dir);
        self->scale = scale;
        VEC_Copy(&self->matrix.position, &pos);
        self->start = pos;
        self->home = spawner->home;
        self->collider.callbacks = D_L24_0025C0F0;
        self->config = config;
        self->health = config->health;
        VEC_SetIdentity__FP8MATRIX43(&self->local);
        self->turnSpeed = 0.0f;
        self->flags = 0;
        self->colliderFlags = 0;
        self->reward = spawner->reward;
        self->turnSpeed = 0.0f;
        if (spawner->flags & 1) {
            self->flags = 2;
        }
        CreateStates(self);
        GCSENEMY_MotorReset__FP14GCSENEMY_Motor(&self->motor);
        UpdateMatrix(self, &world);
        ThrottleReset(&self->throttle);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(&self->jet,
            &D_L24_0035C298, &self->world, &D_L24_0025C0D0, &world.rotation.row[2]);
        EnterState(self, *startState);
    }
}
