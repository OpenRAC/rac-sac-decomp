/* GCSTRAWLER_Update__FP12ACTOR_Troupe -- 3356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of every trawler: removes the ones that ran out of time or health,
 * and for the others runs the state, motors, turrets, tractor beam dust, jets, target
 * registration and sounds. The jet flares are drawn at the end.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 right, up, forward;
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 right, up, forward, pos;
} MATRIX43;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} Moby;

typedef struct MobyRef {
    Moby *moby;
} MobyRef;

typedef struct GCSSOUND_Handle {
    int id[4];
} GCSSOUND_Handle;

typedef struct GCSENEMY_Motor {
    char pad_00[0x134];
} GCSENEMY_Motor;

typedef struct GCSENEMY_RecoilMotorInstanceData {
    char pad_00[0x24];
} GCSENEMY_RecoilMotorInstanceData;

typedef struct GCSENEMY_KnockMotorInstanceData {
    char pad_00[0x1C];
} GCSENEMY_KnockMotorInstanceData;

typedef struct GCSENEMY_Turret {
    char pad_00[0x30];
} GCSENEMY_Turret;

typedef struct GCSENEMY_TurretForm {
    char pad_00[0xCC];
} GCSENEMY_TurretForm;

typedef struct GCSENEMY_TurretTransform {
    char pad_00[0x250];
} GCSENEMY_TurretTransform;

typedef struct GCSENEMY_TurretConfig {
    char pad_00[0xC];
} GCSENEMY_TurretConfig;

typedef struct GCSTRAWLER_Config {
    int behavior;                           /* 0x000 */
    char pad_004[0x58];
    GCSENEMY_TurretConfig turrets[3];       /* 0x05C */
    char pad_080[0x94];
    float recoil;                           /* 0x114 */
} GCSTRAWLER_Config;

/* Where a jet is and where it points. */
typedef struct JET_Pose {
    VEC3 pos;                               /* 0x00 */
    VEC3 direction;                         /* 0x0C */
} JET_Pose;

typedef struct JET_Effect {
    char pad_00[0x30];
    JET_Pose previous;                      /* 0x30 */
    JET_Pose current;                       /* 0x48 */
    float time[2];                          /* 0x60 */
} JET_Effect;

typedef struct JET_EffectConfig {
    int pad_00;
    unsigned int flareColor;                /* 0x04 */
    float flareBase;                        /* 0x08 */
    float flareRange;                       /* 0x0C */
    char flares[0xA0];                      /* 0x10 */
} JET_EffectConfig;

/* A value that follows its target as a critically damped spring. */
typedef struct Spring {
    float value;                            /* 0x00 */
    float velocity;                         /* 0x04 */
    float target;                           /* 0x08 */
} Spring;

typedef struct GCSTRAWLER_Actor {
    struct GCSTRAWLER_Actor *next;          /* 0x000 */
    int state;                              /* 0x004 */
    unsigned char fled;                     /* 0x008 */
    char pad_009;
    unsigned char turretFlags;              /* 0x00A */
    unsigned char tractorOn;                /* 0x00B */
    char pad_00C[0x4C];
    VEC3 tractorEnd;                        /* 0x058 */
    VEC3 tractorStart;                      /* 0x064 */
    float dustTime[2];                      /* 0x070 */
    char pad_078[0x34];
    MATRIX43 localMatrix;                   /* 0x0AC */
    MATRIX43 motorMatrix;                   /* 0x0DC */
    MATRIX43 matrix;                        /* 0x10C */
    MATRIX43 modelMatrix;                   /* 0x13C */
    GCSENEMY_Motor motor;                   /* 0x16C */
    float scale;                            /* 0x2A0 */
    float timer;                            /* 0x2A4 */
    float health;                           /* 0x2A8 */
    char pad_2AC[4];
    float fade;                             /* 0x2B0 */
    GCSENEMY_Turret turrets[3];             /* 0x2B4 */
    const GCSTRAWLER_Config *config;        /* 0x344 */
    char target[4];                         /* 0x348 */
    void *anim;                             /* 0x34C */
    char pad_350[0x50];
    JET_Effect jets[2];                     /* 0x3A0 */
    Spring thrust;                          /* 0x470 */
    int reward;                             /* 0x47C */
    GCSENEMY_RecoilMotorInstanceData recoil; /* 0x480 */
    GCSENEMY_KnockMotorInstanceData knock;  /* 0x4A4 */
    GCSSOUND_Handle engineSound;            /* 0x4C0 */
    GCSSOUND_Handle tractorSound;           /* 0x4D0 */
    void *geom;                             /* 0x4E0 */
} GCSTRAWLER_Actor;

typedef struct GCSTRAWLER_ActorList {
    GCSTRAWLER_Actor *first;                /* 0x00 */
    GCSTRAWLER_Actor *free;                 /* 0x04 */
} GCSTRAWLER_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    GCSTRAWLER_ActorList *list;             /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
} ACTOR_Troupe;

typedef struct State {
    int pad_00[2];
    void (*enter)(GCSTRAWLER_Actor *self);  /* 0x08 */
    void (*exit)(GCSTRAWLER_Actor *self);   /* 0x0C */
    void (*update)(GCSTRAWLER_Actor *self); /* 0x10 */
    int pad_14;
    void (*postAnimate)(GCSTRAWLER_Actor *self); /* 0x18 */
} State;

typedef struct StateTable {
    State *states;                          /* 0x00 */
    int pad_04;
} StateTable;

typedef struct DUST_ConeConfig {
    int words[14];
} DUST_ConeConfig;

typedef struct DUST_ConeEmitter {
    MATRIX43 matrix;                        /* 0x00 */
    float unk_30[3];                        /* 0x30 */
    const DUST_ConeConfig *config;          /* 0x3C */
    int unk_40[3];                          /* 0x40 */
    const Moby *parent;                     /* 0x4C */
} DUST_ConeEmitter;

/* One sphere the player's weapons can lock on to. */
typedef struct TargetSphere {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    int flags;                              /* 0x10 */
    void *owner;                            /* 0x14 */
} TargetSphere;

typedef struct TargetCell {
    TargetSphere *spheres;                  /* 0x00 */
    int count;                              /* 0x04 */
} TargetCell;

typedef struct TargetGrid {
    char pad_00[0x78];
    VEC3 right;                             /* 0x78 */
    VEC3 up;                                /* 0x84 */
    char pad_90[0xE0];
    TargetCell *cells;                      /* 0x170 */
} TargetGrid;

extern MobyRef g_gcship_moby;
extern int D_L24_00224E9C;
extern DUST_ConeEmitter D_L24_00224EA8;
extern DUST_ConeEmitter D_L24_00224EF8;
extern const float D_L24_0025C208[3];
extern const VEC3 D_L24_0025C238[2];
extern const GCSENEMY_TurretForm D_L24_0025C278[3];
extern const VEC3 D_L24_0025C4E0[6];
extern const float D_L24_0025C528[6];
extern const DUST_ConeConfig D_L24_0025C568;
extern const DUST_ConeConfig D_L24_0025C5A0;
extern StateTable D_L24_0025C608[];
extern JET_EffectConfig D_L24_0035C5D8;
extern GCSENEMY_TurretTransform D_L24_0035C778[3];
extern TargetGrid D_L24_003A3030;
extern char D_L24_003A5060[];
extern char D_L24_003A507C[];

extern float sqrtf(float x);
extern float floorf(float x);
extern float fabsf(float x);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int amount, const VEC3 *pos, float radius);
extern void GCSTRAWLER_Explode__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self);
extern void GCSTRAWLER_DestroyActor__FP16GCSTRAWLER_Actor(GCSTRAWLER_Actor *self);
extern void GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(MATRIX43 *out, GCSENEMY_Motor *motor);
extern int GCSENEMY_TurretWillFire__FP8MATRIX43PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T5PC15LWANIM_InstanceP15ApeGeomInstance(
    MATRIX43 *muzzle, const GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form,
    const GCSENEMY_TurretTransform *transform, const GCSENEMY_TurretConfig *config,
    const MATRIX43 *matrix, const MATRIX43 *modelMatrix, const void *anim, void *geom);
extern void GCSENEMY_TurretUpdate__FP15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T4PC15LWANIM_InstanceP15ApeGeomInstance(
    GCSENEMY_Turret *turret, const GCSENEMY_TurretForm *form,
    const GCSENEMY_TurretTransform *transform, const GCSENEMY_TurretConfig *config,
    const MATRIX43 *matrix, const MATRIX43 *modelMatrix, const void *anim, void *geom);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, const MATRIX43 *m, const VEC3 *v, int hint);
extern void VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, const MATRIX3 *m, const VEC3 *v, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(VEC3 *out, const MATRIX43 *m, const VEC3 *v);
extern void VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(VEC3 *out, const MATRIX43 *m, const VEC3 *v, int count);
extern void GCSENEMY_RecoilMotorImpulse__FP32GCSENEMY_RecoilMotorInstanceDataPC4VEC3T1f(GCSENEMY_RecoilMotorInstanceData *motor, const VEC3 *axis, const VEC3 *direction, float strength);
extern void GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf(MATRIX43 *out, GCSENEMY_RecoilMotorInstanceData *motor, float dt);
extern void GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData(MATRIX3 *out, GCSENEMY_KnockMotorInstanceData *motor);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX3(MATRIX43 *out, const MATRIX43 *a, const MATRIX3 *b);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *m, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(MATRIX43 *out, int op, const MATRIX43 *m, float x, float y, float z);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern float LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(void *model, int i);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int system, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern void GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *sound, const VEC3 *pos, float volume);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);
extern void LWANIM_TableUpdate__FP12LWANIM_Table(char *table);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *jet, const JET_EffectConfig *config, float thrust);
extern void FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const void *cluster, const void *config, int count, float size,
    const VEC3 *right, const VEC3 *up, const VEC3 *forward, const VEC3 *pos, unsigned int color);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

static __inline__ void AddScaled(VEC3 *out, float scale, const VEC3 *v)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float scale = 1.0f / sqrtf(Dot(v, v));

    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
}

/* Normalizes a vector unless it is too short. */
static __inline__ unsigned char NormalizeSafe(VEC3 *v)
{
    float lengthSq = Dot(v, v);
    float scale;

    if (lengthSq < 9.5367431640625e-7f) {
        return 0;
    }
    scale = 1.0f / sqrtf(lengthSq);
    v->x = scale * v->x;
    v->y = scale * v->y;
    v->z = scale * v->z;
    return 1;
}

/* Fills in the three axes of a matrix. */
static __inline__ void SetAxes(VEC3 *forward, float fx, float fy, float fz,
                               VEC3 *up, float ux, float uy, float uz,
                               VEC3 *right, float rx, float ry, float rz)
{
    forward->x = fx;
    forward->y = fy;
    forward->z = fz;
    up->x = ux;
    up->y = uy;
    up->z = uz;
    right->x = rx;
    right->y = ry;
    right->z = rz;
}

/* Emits the particles that are due after one frame. */
static __inline__ void EmitDust(const int *system, const DUST_ConeEmitter *emitter, float *start, float step)
{
    float rate = 1.0f / step;
    float old = *start;
    int id = *system;
    float time = old + step;
    float count = floorf(time);

    if (count > 0.0f) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(id, emitter, (int)count, (1.0f - old) * rate, rate);
        *start = time - count;
    } else {
        *start = time;
    }
}

/* Blows dust from the trawler's end of the tractor beam. */
static __inline__ void EmitStartDust(GCSTRAWLER_Actor *actor)
{
    DUST_ConeConfig config = D_L24_0025C568;

    D_L24_00224EA8.config = &config;
    Copy(&D_L24_00224EA8.matrix.pos, &actor->tractorStart);
    EmitDust(&D_L24_00224E9C, &D_L24_00224EA8, &actor->dustTime[0], 0.1f);
}

/* One step of a critically damped spring. */
static __inline__ void Damp(float *value, float *velocity, float target, float step, float decay)
{
    float offset = *value - target;
    float speed = (*velocity + offset * step) * decay;
    float next = speed + offset * decay;

    *value = next + target;
    *velocity = speed - next * step;
}

static __inline__ void SpringUpdate(Spring *spring, float step, float decay)
{
    Damp(&spring->value, &spring->velocity, spring->target, step, decay);
}

/* Moves a jet along with the body. */
static __inline__ void MoveJet(JET_Effect *jet, const MATRIX43 *matrix, const VEC3 *mount, const VEC3 *forward)
{
    jet->previous.pos.x = jet->current.pos.x;
    jet->previous.pos.y = jet->current.pos.y;
    jet->previous.pos.z = jet->current.pos.z;
    jet->previous.direction.x = jet->current.direction.x;
    jet->previous.direction.y = jet->current.direction.y;
    jet->previous.direction.z = jet->current.direction.z;
    VEC_MulMat4Vec3__FP4VEC3PC8MATRIX43PC4VEC3(&jet->current.pos, matrix, mount);
    Negate(&jet->current.direction, forward);
}

/* The smaller of two values, without a branch. */
static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ int IsOutside(int x, int y)
{
    return (x < 0 || x >= 16) | (y < 0) | (y >= 8);
}

static __inline__ void SetSphere(TargetSphere *sphere, const VEC3 *pos, float radius, int flags, void *owner)
{
    sphere->pos = *pos;
    sphere->radius = radius;
    sphere->flags = flags;
    sphere->owner = owner;
}

/* Adds a sphere to the cell of the target grid it falls in, if there is room. */
static __inline__ void AddTarget(const VEC3 *pos, float radius, int flags, void *owner)
{
    float right = Dot(pos, &D_L24_003A3030.right);
    float up = Dot(pos, &D_L24_003A3030.up);
    int x = (int)((right - -96.0f) * (1.0f / 12.0f));
    int y = (int)((up - -48.0f) * (1.0f / 12.0f));

    if (!IsOutside(x, y)) {
        TargetCell *cell = &D_L24_003A3030.cells[y * 16 + x];

        if (cell->count < 64) {
            SetSphere(&cell->spheres[cell->count], pos, radius, flags, owner);
            cell->count++;
        }
    }
}

/* Turns the kick of a turret that is about to fire into a turn of the body. */
static __inline__ void UpdateRecoil(GCSTRAWLER_Actor *actor, MATRIX43 *muzzle)
{
    const GCSTRAWLER_Config *config = actor->config;
    VEC3 position;
    VEC3 direction;
    VEC3 axis;
    MATRIX43 recoil;

    if (GCSENEMY_TurretWillFire__FP8MATRIX43PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T5PC15LWANIM_InstanceP15ApeGeomInstance(
            muzzle, actor->turrets, D_L24_0025C278, D_L24_0035C778, config->turrets,
            &actor->matrix, &actor->modelMatrix, actor->anim, actor->geom)) {
        VEC_MulInvertMat4x3Vec3__FP4VEC3PC8MATRIX43PC4VEC325HintUniformOrthogonalEnum(&position, &actor->matrix, &muzzle->pos, 0);
        VEC_MulInvertMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC325HintUniformOrthogonalEnum(&direction, (const MATRIX3 *)&actor->matrix, &muzzle->forward, 0);
        Cross(&axis, &position, &direction);
        if (NormalizeSafe(&axis)) {
            Normalize(&direction);
            GCSENEMY_RecoilMotorImpulse__FP32GCSENEMY_RecoilMotorInstanceDataPC4VEC3T1f(&actor->recoil, &axis, &direction, config->recoil);
        }
    }
    GCSENEMY_RecoilMotorUpdate__FP8MATRIX43P32GCSENEMY_RecoilMotorInstanceDataf(&recoil, &actor->recoil, 1.0f);
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&actor->motorMatrix, &actor->motorMatrix, &recoil);
}

/* Runs the current state. */
static __inline__ void RunUpdate(GCSTRAWLER_Actor *actor)
{
    StateTable *table = &D_L24_0025C608[actor->config->behavior];
    State *state = &table->states[actor->state];

    if (state->update != 0) {
        state->update(actor);
    }
}

/* Lets the current state adjust the pose. */
static __inline__ void RunPostAnimate(GCSTRAWLER_Actor *actor)
{
    StateTable *table = &D_L24_0025C608[actor->config->behavior];
    State *state = &table->states[actor->state];

    if (state->postAnimate != 0) {
        state->postAnimate(actor);
    }
}

void GCSTRAWLER_Update__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    int total = 0;
    ACTOR_Block *block;

    for (block = self->blocks; block != 0; block = block->next) {
        GCSTRAWLER_ActorList *list = block->list;
        int count = block->count;
        GCSTRAWLER_Actor *previous = (GCSTRAWLER_Actor *)list;
        GCSTRAWLER_Actor *actor = previous->next;

        while (actor != 0) {
            GCSTRAWLER_Actor *next = actor->next;

            actor->timer -= 1.0f;
            if (actor->health <= 0.0f) {
                if (!actor->fled) {
                    GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(8, actor->reward, &actor->matrix.pos, actor->scale * D_L24_0025C528[0]);
                    GCSTRAWLER_Explode__FP16GCSTRAWLER_Actor(actor);
                }
                count--;
                GCSTRAWLER_DestroyActor__FP16GCSTRAWLER_Actor(actor);
                previous->next = next;
                actor->next = list->free;
                list->free = actor;
            } else {
                MATRIX43 matrix;

                RunUpdate(actor);
                GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->motorMatrix, &actor->motor);
                UpdateRecoil(actor, &matrix);
                GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData((MATRIX3 *)&matrix, &actor->knock);
                MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX3(&actor->motorMatrix, &actor->motorMatrix, (const MATRIX3 *)&matrix);
                MatrixMul__FP8MATRIX43PC8MATRIX43T1(&matrix, &actor->motorMatrix, &actor->localMatrix);
                MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&actor->matrix, 0, &matrix, actor->scale, actor->scale, actor->scale);
                {
                    float scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A5060, 0);

                    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(&actor->modelMatrix, 0, &actor->matrix, D_L24_0025C208[0], D_L24_0025C208[1], D_L24_0025C208[2]);
                    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &actor->modelMatrix, scale, scale, scale);
                }

                if (actor->tractorOn) {
                    Copy(&actor->tractorEnd, (const VEC3 *)&g_gcship_moby.moby->pos);
                    AddScaled(&actor->tractorEnd, 3.5f, (const VEC3 *)&g_gcship_moby.moby->up);
                    AddScaled(&actor->tractorEnd, 5.8f, (const VEC3 *)&g_gcship_moby.moby->forward);
                    Copy(&actor->tractorStart, &actor->matrix.pos);
                    AddScaled(&actor->tractorStart, 0.5f, &actor->matrix.up);
                    AddScaled(&actor->tractorStart, 0.3f, &actor->matrix.forward);
                    SetAxes(&D_L24_00224EA8.matrix.forward, 0.0f, 0.0f, 1.0f,
                            &D_L24_00224EA8.matrix.up, 0.0f, 1.0f, 0.0f,
                            &D_L24_00224EA8.matrix.right, 1.0f, 0.0f, 0.0f);
                    EmitStartDust(actor);
                    {
                        DUST_ConeConfig config = D_L24_0025C5A0;
                        VEC3 offset;

                        D_L24_00224EF8.parent = g_gcship_moby.moby;
                        SetAxes(&D_L24_00224EF8.matrix.forward, 0.0f, 0.0f, 1.0f,
                                &D_L24_00224EF8.matrix.up, 0.0f, 1.0f, 0.0f,
                                &D_L24_00224EF8.matrix.right, 1.0f, 0.0f, 0.0f);
                        D_L24_00224EF8.config = &config;
                        offset.x = 0.0f;
                        offset.y = 3.5f;
                        offset.z = 5.8f;
                        Copy(&D_L24_00224EF8.matrix.pos, &offset);
                        EmitDust(&D_L24_00224E9C, &D_L24_00224EF8, &actor->dustTime[1], 0.1f);
                    }
                }

                if ((actor->turretFlags & 1) && !(actor->fade < 1.0f)) {
                    const GCSTRAWLER_Config *config = actor->config;
                    int i;

                    for (i = 0; i < 3; i++) {
                        GCSENEMY_TurretUpdate__FP15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T4PC15LWANIM_InstanceP15ApeGeomInstance(
                            &actor->turrets[i], &D_L24_0025C278[i], &D_L24_0035C778[i], &config->turrets[i],
                            &actor->matrix, &actor->modelMatrix, actor->anim, actor->geom);
                    }
                }

                SpringUpdate(&actor->thrust, 15.0f * (1.0f / 25.0f), 0.60653067f);
                {
                    unsigned int i;

                    for (i = 0; i < 2; i++) {
                        MoveJet(&actor->jets[i], &actor->matrix, &D_L24_0025C238[i], &matrix.forward);
                    }
                }
                {
                    VEC3 centers[6];
                    float scale = actor->scale;
                    int i;

                    VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(centers, &actor->matrix, D_L24_0025C4E0, 6);
                    for (i = 0; i < 6; i++) {
                        AddTarget(&centers[i], scale * D_L24_0025C528[i], 0x1F, actor->target);
                    }
                }

                RunPostAnimate(actor);
                GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(&actor->engineSound, &actor->matrix.pos, actor->thrust.value);
                GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&actor->engineSound, &actor->matrix.pos);
                if (actor->tractorOn) {
                    GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&actor->tractorSound, &actor->matrix.pos);
                }
                actor->fade = Min(actor->fade + 6.0f * (1.0f / 25.0f), 1.0f);
                previous = actor;
            }
            actor = next;
        }
        block->count = count;
        total += count;
    }

    LWANIM_TableUpdate__FP12LWANIM_Table(D_L24_003A507C);
    if (total > 0) {
        ACTOR_Block *drawn;

        for (drawn = self->blocks; drawn != 0; drawn = drawn->next) {
            GCSTRAWLER_Actor *actor;

            for (actor = drawn->list->first; actor != 0; actor = actor->next) {
                float thrust = actor->thrust.value;
                JET_Effect *jet;

                for (jet = actor->jets; jet != &actor->jets[2]; jet++) {
                    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(jet, &D_L24_0035C5D8, thrust);
                    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                        0, jet, D_L24_0035C5D8.flares, 2,
                        D_L24_0035C5D8.flareBase + D_L24_0035C5D8.flareRange * thrust,
                        &actor->matrix.right, &actor->matrix.up, &actor->matrix.forward,
                        &jet->current.pos, D_L24_0035C5D8.flareColor);
                }
            }
        }
    }
}
