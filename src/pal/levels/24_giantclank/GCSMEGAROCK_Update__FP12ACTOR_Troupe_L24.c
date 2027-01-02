/* GCSMEGAROCK_Update__FP12ACTOR_Troupe -- 2376 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Per-frame update of every megarock: removes the ones that ran out of time or health,
 * and for the others runs the state, spin, motors, turrets, jets, launchers, target
 * registration and sounds. The boss health bar and the jet flares come at the end.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 right, up, forward;
} MATRIX3;

typedef struct MATRIX43 {
    VEC3 right, up, forward, pos;
} MATRIX43;

typedef struct GCSSOUND_Handle {
    int id[4];
} GCSSOUND_Handle;

typedef struct GCSENEMY_Motor {
    char pad_000[0x110];
    float *spin;                            /* 0x110 */
    char pad_114[0x20];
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

typedef struct GCSMEGAROCK_Config {
    int behavior;                           /* 0x000 */
    float health;                           /* 0x004 */
    char pad_008[4];
    float spinSpeed;                        /* 0x00C */
    char pad_010[0xD8];
    GCSENEMY_TurretConfig turrets[4];       /* 0x0E8 */
    char pad_118[0x94];
    float recoil;                           /* 0x1AC */
} GCSMEGAROCK_Config;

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

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct GCSWORLD_Collider {
    int unk_00;
    struct GCSMEGAROCK_Actor *actor;        /* 0x04 */
} GCSWORLD_Collider;

typedef struct GCSMEGAROCK_Actor {
    struct GCSMEGAROCK_Actor *next;         /* 0x000 */
    int state;                              /* 0x004 */
    unsigned char fled;                     /* 0x008 */
    char pad_009;
    unsigned char turretFlags;              /* 0x00A */
    char pad_00B[0x19D];
    MATRIX43 localMatrix;                   /* 0x1A8 */
    MATRIX43 motorMatrix;                   /* 0x1D8 */
    MATRIX43 matrix;                        /* 0x208 */
    MATRIX43 modelMatrix;                   /* 0x238 */
    GCSENEMY_Motor motor;                   /* 0x268 */
    char pad_39C[4];
    float scale;                            /* 0x3A0 */
    float timer;                            /* 0x3A4 */
    float health;                           /* 0x3A8 */
    char pad_3AC[4];
    float fade;                             /* 0x3B0 */
    GCSENEMY_Turret turrets[4];             /* 0x3B4 */
    char pad_474[0xE4];
    QUAT counterSpin;                       /* 0x558 */
    char pad_568[0x3C];
    const GCSMEGAROCK_Config *config;       /* 0x5A4 */
    GCSWORLD_Collider colliders[5];         /* 0x5A8 */
    void *anim;                             /* 0x5D0 */
    char pad_5D4[0x50];
    JET_Effect jets[8];                     /* 0x624 */
    Spring thrust;                          /* 0x964 */
    int reward;                             /* 0x970 */
    GCSENEMY_RecoilMotorInstanceData recoil; /* 0x974 */
    GCSENEMY_KnockMotorInstanceData knock;  /* 0x998 */
    GCSSOUND_Handle engineSound;            /* 0x9B4 */
    void *geom;                             /* 0x9C4 */
} GCSMEGAROCK_Actor;

typedef struct GCSMEGAROCK_ActorList {
    GCSMEGAROCK_Actor *first;                /* 0x00 */
    GCSMEGAROCK_Actor *free;                 /* 0x04 */
} GCSMEGAROCK_ActorList;

typedef struct ACTOR_Block {
    struct ACTOR_Block *next;               /* 0x00 */
    char pad_04[8];
    GCSMEGAROCK_ActorList *list;             /* 0x0C */
    int count;                              /* 0x10 */
} ACTOR_Block;

typedef struct ACTOR_Troupe {
    char pad_00[8];
    ACTOR_Block *blocks;                    /* 0x08 */
} ACTOR_Troupe;

typedef struct State {
    int pad_00[2];
    void (*enter)(GCSMEGAROCK_Actor *self);  /* 0x08 */
    void (*exit)(GCSMEGAROCK_Actor *self);   /* 0x0C */
    void (*update)(GCSMEGAROCK_Actor *self); /* 0x10 */
    int pad_14;
    void (*postAnimate)(GCSMEGAROCK_Actor *self); /* 0x18 */
} State;

typedef struct StateTable {
    State *states;                          /* 0x00 */
    int pad_04;
} StateTable;

/* One sphere the player's weapons can lock on to. */
typedef struct TargetSphere {
    VEC3 pos;                               /* 0x00 */
    float radius;                           /* 0x0C */
    int flags;                              /* 0x10 */
    void *owner;                            /* 0x14 */
} TargetSphere;

typedef struct TargetWorld {
    char pad_000[0x174];
    TargetSphere *spheres;                  /* 0x174 */
    int count;                              /* 0x178 */
} TargetWorld;

extern TargetWorld g_gcs_world;
typedef struct SkillPointTempData {
    char pad_00[9];
    unsigned char megarocks;                /* 0x09 */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern const VEC3 D_L24_002594A0;
extern const VEC3 D_L24_0025BBA0;
extern const VEC3 D_L24_0025BBE0[8];
extern const GCSENEMY_TurretForm D_L24_0025BC68[4];
extern const VEC3 D_L24_0025BFB8[5];
extern const float D_L24_0025BFF8[5];
extern StateTable D_L24_0025C040[];
extern JET_EffectConfig D_L24_0035B7B8;
extern GCSENEMY_TurretTransform D_L24_0035B958[4];
extern char D_L24_003A4A98[];
extern char D_L24_003A4AB4[];

extern float sqrtf(float x);
extern float fabsf(float x);
extern void GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(int id, int amount, const VEC3 *pos, float radius);
extern void GCSMEGAROCK_Explode__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *self);
extern void GCSMEGAROCK_DestroyActor__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *self);
extern void GCSMEGAROCK_UpdateLaunchers__FP17GCSMEGAROCK_Actor(GCSMEGAROCK_Actor *self);
extern void VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(VEC3 *out, const VEC3 *v, VEC3 *axis, float angle);
extern void Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(QUAT *q, float angle, const VEC3 *axis);
extern void HUDBOSSBAR_Refresh__FUiffUc(unsigned int name, float max, float value, unsigned char time);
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
extern void GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(GCSSOUND_Handle *sound, const VEC3 *pos, float volume);
extern void GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(GCSSOUND_Handle *sound, const VEC3 *pos);
extern void LWANIM_TableUpdate__FP12LWANIM_Table(char *table);
extern void JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(JET_Effect *jet, const JET_EffectConfig *config, float thrust);
extern void FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
    void *vertices, const void *cluster, const void *config, int count, float size,
    const VEC3 *right, const VEC3 *up, const VEC3 *forward, const VEC3 *pos, unsigned int color);

static __inline__ void Negate(VEC3 *out, const VEC3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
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

/* One step of a critically damped spring; decay is still e to the power of -0.5, the
 * rate at 30 frames a second. */
static __inline__ void Damp(float *value, float *velocity, float target, float rate, float decay)
{
    float offset = *value - target;
    float speed = (*velocity + offset * rate) * decay;
    float next = speed + offset * decay;

    *value = next + target;
    *velocity = speed - next * rate;
}

static __inline__ void SpringUpdate(Spring *spring, float rate, float decay)
{
    Damp(&spring->value, &spring->velocity, spring->target, rate, decay);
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

static __inline__ void SetSphere(TargetSphere *sphere, const VEC3 *pos, float radius, int flags, void *owner)
{
    sphere->pos = *pos;
    sphere->radius = radius;
    sphere->flags = flags;
    sphere->owner = owner;
}

/* Adds a sphere to the target list of the world, if there is room. */
static __inline__ void AddTarget(void *owner, const VEC3 *pos, float radius, int flags)
{
    if (g_gcs_world.count < 256) {
        SetSphere(&g_gcs_world.spheres[g_gcs_world.count], pos, radius, flags, owner);
        g_gcs_world.count++;
    }
}

/* Brings a value that left a cyclic range by less than its length back into it. */
static __inline__ void Wrap(float *value, float low, float high)
{
    if (*value < low) {
        *value = high - (low - *value);
    } else if (*value > high) {
        *value = *value - high + low;
    }
}

/* Moves a matrix along its own axes. */
static __inline__ void Translate(MATRIX43 *out, const MATRIX43 *m, const VEC3 *offset)
{
    MatrixMul__FP8MATRIX4321MatrixOpTranslateEnumPC8MATRIX43fff(out, 0, m, offset->x, offset->y, offset->z);
}

/* Adds the health of an actor to the totals of the boss bar. */
static __inline__ void AddHealth(const GCSMEGAROCK_Actor *actor, float *maxHealth, float *health)
{
    if (actor->config->health < 100000.0f) {
        *maxHealth += actor->config->health;
        *health += actor->health;
    }
}

/* Counts a destroyed megarock for the skill point. */
static __inline__ void CountMegarock(SkillPointTempData *data)
{
    data->megarocks++;
}

/* Turns the kick of a turret that is about to fire into a turn of the body. */
static __inline__ void UpdateRecoil(GCSMEGAROCK_Actor *actor, MATRIX43 *muzzle)
{
    const GCSMEGAROCK_Config *config = actor->config;
    VEC3 position;
    VEC3 direction;
    VEC3 axis;
    MATRIX43 recoil;

    if (GCSENEMY_TurretWillFire__FP8MATRIX43PC15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T5PC15LWANIM_InstanceP15ApeGeomInstance(
            muzzle, &actor->turrets[2], &D_L24_0025BC68[2], &D_L24_0035B958[2], &config->turrets[2],
            &actor->matrix, &actor->modelMatrix, actor->anim, 0)) {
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
static __inline__ void RunUpdate(GCSMEGAROCK_Actor *actor)
{
    StateTable *table = &D_L24_0025C040[actor->config->behavior];
    State *state = &table->states[actor->state];

    if (state->update != 0) {
        state->update(actor);
    }
}

/* Lets the current state adjust the pose. */
static __inline__ void RunPostAnimate(GCSMEGAROCK_Actor *actor)
{
    StateTable *table = &D_L24_0025C040[actor->config->behavior];
    State *state = &table->states[actor->state];

    if (state->postAnimate != 0) {
        state->postAnimate(actor);
    }
}

void GCSMEGAROCK_Update__FP12ACTOR_Troupe(ACTOR_Troupe *self)
{
    int total = 0;
    float health = 0.0f;
    float maxHealth = 0.0f;
    ACTOR_Block *block;

    for (block = self->blocks; block != 0; block = block->next) {
        GCSMEGAROCK_ActorList *list = block->list;
        int count = block->count;
        GCSMEGAROCK_Actor *previous = (GCSMEGAROCK_Actor *)list;
        GCSMEGAROCK_Actor *actor = previous->next;

        while (actor != 0) {
            GCSMEGAROCK_Actor *next = actor->next;

            actor->timer -= 1.0f;
            if (actor->health <= 0.0f) {
                if (!actor->fled) {
                    GCS_GrantReward__F12GCS_RewardIDiPC4VEC3f(9, actor->reward, &actor->matrix.pos, actor->scale * D_L24_0025BFF8[0]);
                    GCSMEGAROCK_Explode__FP17GCSMEGAROCK_Actor(actor);
                    CountMegarock(&g_skillPointTempData);
                }
                count--;
                GCSMEGAROCK_DestroyActor__FP17GCSMEGAROCK_Actor(actor);
                previous->next = next;
                actor->next = list->free;
                list->free = actor;
            } else {
                VEC3 axis;
                MATRIX43 matrix;

                RunUpdate(actor);
                *actor->motor.spin += actor->config->spinSpeed;
                Wrap(actor->motor.spin, -3.14159274f, 3.14159274f);
                GCSENEMY_MotorUpdate__FP8MATRIX43P14GCSENEMY_Motor(&actor->motorMatrix, &actor->motor);
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&actor->localMatrix.right, &actor->localMatrix.right, &actor->localMatrix.forward, *actor->motor.spin);
                VEC_RotateVec3AroundAxis__FP4VEC3PC4VEC3T0f(&actor->localMatrix.up, &actor->localMatrix.up, &actor->localMatrix.forward, *actor->motor.spin);
                axis = D_L24_002594A0;
                Quat_ConvertFromAngleAxis__FP4QUATfPC4VEC3(&actor->counterSpin, -*actor->motor.spin, &axis);
                UpdateRecoil(actor, &matrix);
                GCSENEMY_KnockMotorUpdate__FP7MATRIX3P31GCSENEMY_KnockMotorInstanceData((MATRIX3 *)&matrix, &actor->knock);
                MatrixMul__FP8MATRIX43PC8MATRIX43PC7MATRIX3(&actor->motorMatrix, &actor->motorMatrix, (const MATRIX3 *)&matrix);
                MatrixMul__FP8MATRIX43PC8MATRIX43T1(&matrix, &actor->motorMatrix, &actor->localMatrix);
                MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC8MATRIX43fff(&actor->matrix, 0, &matrix, actor->scale, actor->scale, actor->scale);
                {
                    float scale = LWMODEL_GetBaseScale__FPC12LWMODEL_Filei(D_L24_003A4A98, 0);

                    Translate(&actor->modelMatrix, &actor->matrix, &D_L24_0025BBA0);
                    MatrixMulAssign__F17MatrixOpScaleEnumP8MATRIX43fff(0, &actor->modelMatrix, scale, scale, scale);
                }

                if (actor->turretFlags & 1) {
                    const GCSMEGAROCK_Config *config = actor->config;
                    int i;

                    for (i = 0; i < 4; i++) {
                        GCSENEMY_TurretUpdate__FP15GCSENEMY_TurretPC19GCSENEMY_TurretFormPC24GCSENEMY_TurretTransformPC21GCSENEMY_TurretConfigPC8MATRIX43T4PC15LWANIM_InstanceP15ApeGeomInstance(
                            &actor->turrets[i], &D_L24_0025BC68[i], &D_L24_0035B958[i], &config->turrets[i],
                            &actor->matrix, &actor->modelMatrix, actor->anim, actor->geom);
                    }
                }

                SpringUpdate(&actor->thrust, 15.0f * (1.0f / 25.0f), 0.60653067f);
                {
                    unsigned int i;

                    for (i = 0; i < 8; i++) {
                        MoveJet(&actor->jets[i], &actor->matrix, &D_L24_0025BBE0[i], &matrix.forward);
                    }
                }
                GCSMEGAROCK_UpdateLaunchers__FP17GCSMEGAROCK_Actor(actor);
                {
                    VEC3 centers[5];
                    float scale = actor->scale;
                    int i;

                    VEC_MulMat4Vec3Array__FP4VEC3PC8MATRIX43PC4VEC3i(centers, &actor->matrix, D_L24_0025BFB8, 5);
                    for (i = 0; i < 5; i++) {
                        AddTarget(&actor->colliders[i], &centers[i], scale * D_L24_0025BFF8[i], 0x1F);
                    }
                }

                AddHealth(actor, &maxHealth, &health);
                RunPostAnimate(actor);
                GCSSOUND_LoopUpdate__FP15GCSSOUND_HandlePC4VEC3f(&actor->engineSound, &actor->matrix.pos, actor->thrust.value);
                GCSSOUND_Move__FP15GCSSOUND_HandlePC4VEC3(&actor->engineSound, &actor->matrix.pos);
                actor->fade = Min(actor->fade + 6.0f * (1.0f / 25.0f), 1.0f);
                previous = actor;
            }
            actor = next;
        }
        block->count = count;
        total += count;
    }

    LWANIM_TableUpdate__FP12LWANIM_Table(D_L24_003A4AB4);
    if (maxHealth > 0.0f) {
        HUDBOSSBAR_Refresh__FUiffUc(0x1772, maxHealth, health, 75);
    }
    if (total > 0) {
        ACTOR_Block *drawn;

        for (drawn = self->blocks; drawn != 0; drawn = drawn->next) {
            GCSMEGAROCK_Actor *actor;

            for (actor = drawn->list->first; actor != 0; actor = actor->next) {
                float thrust = actor->thrust.value;
                JET_Effect *jet;

                for (jet = actor->jets; jet != &actor->jets[8]; jet++) {
                    JET_EffectUpdate__FP10JET_EffectPC16JET_EffectConfigf(jet, &D_L24_0035B7B8, thrust);
                    FLARE_Draw__FP22DRAW_VertexUVColorPosFPC13FLARE_ClusterPC19FLARE_ClusterConfigifPC4VEC3N35Ui(
                        0, jet, D_L24_0035B7B8.flares, 2,
                        D_L24_0035B7B8.flareBase + D_L24_0035B7B8.flareRange * thrust,
                        &actor->matrix.right, &actor->matrix.up, &actor->matrix.forward,
                        &jet->current.pos, D_L24_0035B7B8.flareColor);
                }
            }
        }
    }
}
