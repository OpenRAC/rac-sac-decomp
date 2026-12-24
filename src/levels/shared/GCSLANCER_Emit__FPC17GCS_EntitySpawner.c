/* GCSLANCER_Emit__FPC17GCS_EntitySpawner -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts a new lancer into the world for a spawner: places it in the spawn
 * volume, sets up its health, motor and effects, and enters its first state.
 *
 * The original clears turnSpeed twice with no read in between; both stores are
 * kept as the retail code performs them.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 pos; } MATRIX43;

typedef struct GCSENEMY_VolumeHeader { int type; } GCSENEMY_VolumeHeader;
typedef struct GCSENEMY_Motor { char pad_00[0x110]; } GCSENEMY_Motor;
typedef struct GCSWORLD_Collider { const void *callbacks; } GCSWORLD_Collider;
typedef struct JET_Effect { char pad_00[0x30]; } JET_Effect;
typedef struct JET_EffectConfig { char pad_00[0xB0]; } JET_EffectConfig;
typedef struct GCSSHIELD_Effect { char pad_00[0x8C]; } GCSSHIELD_Effect;
typedef struct GCSSHIELD_EffectType { char pad_00[0x20]; } GCSSHIELD_EffectType;
typedef struct GCSLASER_Instance { char pad_00[0xA8]; } GCSLASER_Instance;
typedef struct GCSLASER_Type { char pad_00[0x20]; } GCSLASER_Type;

typedef struct GCSLANCER_Config {
    int startState;                         /* 0x00 */
    float health;                           /* 0x04 */
    float shield;                           /* 0x08 */
    char pad_0C[0x58];
    VEC3 formation;                         /* 0x64 */
} GCSLANCER_Config;

typedef struct GCSLANCER_SpawnArea {
    const GCSENEMY_VolumeHeader *volume;    /* 0x00 */
    float minScale;                         /* 0x04 */
    float maxScale;                         /* 0x08 */
} GCSLANCER_SpawnArea;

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
    const GCSLANCER_SpawnArea *area;        /* 0x2C */
    const GCSLANCER_Config *config;         /* 0x30 */
} GCS_EntitySpawner;

typedef struct Throttle {
    float value;                            /* 0x00 */
    float speed;                            /* 0x04 */
    float target;                           /* 0x08 */
} Throttle;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    char pad_008[0x30];
    VEC3 formation;                         /* 0x038 */
    char pad_044[4];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    short reward;                           /* 0x0C6 */
    GCSENEMY_Motor motor;                   /* 0x0C8 */
    VEC3 spawnPos;                          /* 0x1D8 */
    char pad_1E4[0x0C];
    VEC3 home;                              /* 0x1F0 */
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    float timer;                            /* 0x210 */
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float unk_21C;                          /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    const GCSLANCER_Config *config;         /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    JET_Effect jet;                         /* 0x22C */
    char pad_25C[0x38];
    Throttle throttle;                      /* 0x294 */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
    GCSLASER_Instance laser;                /* 0x32C */
} GCSLANCER_Actor;

typedef struct ACTOR_Troupe { int unk_00; } ACTOR_Troupe;

typedef struct StateInfo {
    void (*create)(GCSLANCER_Actor *self);  /* 0x00 */
    void (*destroy)(GCSLANCER_Actor *self); /* 0x04 */
    void (*enter)(GCSLANCER_Actor *self);   /* 0x08 */
    int rest[4];                            /* 0x0C */
} StateInfo;

typedef struct StateTable {
    const StateInfo *states;                /* 0x00 */
    int count;                              /* 0x04 */
} StateTable;

extern StateTable D_L24_0025B778;
extern const int D_L24_0025B780[];
extern const int D_L24_0025B788[];
extern const VEC3 D_L24_0025B738;
extern const MATRIX3 D_L24_003A3078;
extern ACTOR_Troupe D_L24_003A47C0;
extern const JET_EffectConfig D_L24_0035AA28;
extern const GCSSHIELD_EffectType g_gcslancer_shield_type;
extern const GCSLASER_Type g_gcslancer_laser_type;

extern int rand(void);
extern GCSLANCER_Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, ACTOR_Troupe *troupe, int count);
extern void GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(VEC3 *pos, VEC3 *dir,
    const GCSENEMY_VolumeHeader *volume, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(QUAT *q, const MATRIX3 *m);
extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_SetIdentity__FP8MATRIX43(MATRIX43 *m);
extern void GCSENEMY_MotorReset__FP14GCSENEMY_Motor(GCSENEMY_Motor *motor);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *matrix, GCSENEMY_Motor *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op,
    const MATRIX43 *in, float x, float y, float z);
extern void JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(JET_Effect *effect,
    const JET_EffectConfig *config, const MATRIX43 *matrix, const VEC3 *pos, const VEC3 *dir);
extern void GCSSHIELD_Create__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43(
    GCSSHIELD_Effect *effect, const GCSSHIELD_EffectType *type, const MATRIX43 *matrix);
extern void GCSLASER_Create__FP17GCSLASER_InstancePC13GCSLASER_Type(GCSLASER_Instance *laser,
    const GCSLASER_Type *type);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void VEC_AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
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

static __inline__ void CreateStates(GCSLANCER_Actor *self)
{
    const StateInfo *info = D_L24_0025B778.states;
    const StateInfo *end = info + D_L24_0025B778.count;

    for (; info != end; info++) {
        if (info->create != 0) {
            info->create(self);
        }
    }
}

static __inline__ void EnterState(GCSLANCER_Actor *self, int state)
{
    const StateInfo *info;

    self->state = state;
    info = &D_L24_0025B778.states[state];
    if (info->enter != 0) {
        info->enter(self);
    }
}

static __inline__ void GetPose(MATRIX43 *out, const QUAT *rotation, const VEC3 *position)
{
    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&out->rotation, rotation);
    out->pos = *position;
}

static __inline__ void GetWorldMatrix(MATRIX43 *out, const MATRIX43 *local, const QUAT *rotation,
    const VEC3 *position, MATRIX43 *pose)
{
    GetPose(pose, rotation, position);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(out, local, pose);
}

static __inline__ void MatrixScale(MATRIX43 *out, const MATRIX43 *in, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(out, 0, in, scale, scale, scale);
}

static __inline__ void UpdateMatrix(GCSLANCER_Actor *self, MATRIX43 *world)
{
    MATRIX43 pose;

    GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&self->local, &self->motor);
    GetWorldMatrix(world, &self->local, &self->rotation, &self->pos, &pose);
    MatrixScale(&self->world, world, self->scale);
}

static __inline__ void ThrottleReset(Throttle *throttle)
{
    throttle->target = 0.0f;
    throttle->value = 0.0f;
    throttle->speed = 0.0f;
}

void GCSLANCER_Emit__FPC17GCS_EntitySpawner(const GCS_EntitySpawner *spawner)
{
    const MATRIX3 *camera = &D_L24_003A3078;
    float lifetime = spawner->lifetime;
    int ok;
    GCSLANCER_Actor *self = ACTOR_Emit__FPiP12ACTOR_Troupei(&ok, &D_L24_003A47C0, 1);

    if (ok) {
        const GCSLANCER_Config *config = spawner->config;
        const GCSLANCER_SpawnArea *area = spawner->area;
        const int *startState = &D_L24_0025B780[config->startState];
        VEC3 pos;
        VEC3 dir;
        MATRIX3 facing;
        MATRIX43 world;

        GCSENEMY_GetPositionInVolume__FP4VEC3T0PC21GCSENEMY_VolumeHeaderf(&pos, &dir, area->volume,
            (float)spawner->index / (float)spawner->count);
        self->scale = RandomFloat(area->minScale, area->maxScale);
        self->timer = lifetime;
        VEC_Copy(&self->pos, &pos);
        MATRIX3_LookAt(&facing, &dir);
        Quat_ConvertFromMatrix__FP4QUATPC7MATRIX3(&self->rotation, &facing);
        VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&self->formation, camera, &config->formation);
        VEC_AddScaled(&self->home, &spawner->home, &self->formation, -0.5f);
        self->spawnPos = pos;
        self->collider.callbacks = D_L24_0025B788;
        self->config = config;
        self->health = config->health;
        self->shield = config->shield;
        self->unk_21C = 1.0f;
        VEC_SetIdentity__FP8MATRIX43(&self->local);
        self->turnSpeed = 0.0f;
        self->flags_C4 = 0;
        self->flags_C5 = 0;
        self->reward = spawner->reward;
        self->turnSpeed = 0.0f;
        if (spawner->flags & 1) {
            self->flags_C4 = 2;
        }
        CreateStates(self);
        GCSENEMY_MotorReset__FP14GCSENEMY_Motor(&self->motor);
        UpdateMatrix(self, &world);
        ThrottleReset(&self->throttle);
        JET_EffectReset__FP10JET_EffectPC16JET_EffectConfigPC8MATRIX43PC4VEC3T3(&self->jet,
            &D_L24_0035AA28, &self->world, &D_L24_0025B738, &world.rotation.row[2]);
        GCSSHIELD_Create__FP16GCSSHIELD_EffectPC20GCSSHIELD_EffectTypePC8MATRIX43(&self->shieldEffect,
            &g_gcslancer_shield_type, &self->world);
        GCSLASER_Create__FP17GCSLASER_InstancePC13GCSLASER_Type(&self->laser, &g_gcslancer_laser_type);
        EnterState(self, *startState);
    }
}
