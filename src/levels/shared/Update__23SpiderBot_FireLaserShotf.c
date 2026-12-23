/* Update__23SpiderBot_FireLaserShotf -- 2068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sweeps the spider bot's laser from one side to the other: fades the beam,
 * traces it, damages the moby it hits, emits its particles and turns the gun
 * towards the point it reaches. Without a beam the common attack is updated.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC4 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct QUAT {
    float x, y, z, w;
} QUAT;

typedef struct Moby Moby;

typedef int (*DamageHandler)(Moby *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source);

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int enemyId;       /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;            /* 0x04 */
    char pad_08[0x18];
    DamageHandler damage;       /* 0x20 */
} MobyType;

typedef struct SpiderBotState {
    char pad_00[0x108];
    QUAT gunRotation;           /* 0x108 */
} SpiderBotState;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[0x13];
    SpiderBotState *state;      /* 0x58 */
};

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct LaserData {
    char pad_00[0x20];
    Line_Group beam[3];         /* 0x020 */
    float angle;                /* 0x140 */
    float turnSpeed;            /* 0x144 */
    unsigned char firing;       /* 0x148 */
    MATRIX4 gunMatrix;          /* 0x14C */
    VEC4 start;                 /* 0x18C */
    VEC4 end;                   /* 0x19C */
    float emitEnd;              /* 0x1AC */
    float emitStart;            /* 0x1B0 */
} LaserData;

typedef struct BehaviorContext {
    char pad_00[0xC];
    LaserData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} BehaviorContext;

typedef struct FireParams {
    char pad_00[0xC];
    float maxRange;             /* 0x0C */
} FireParams;

typedef struct LaserParams {
    int unk_00;
    float maxAngle;             /* 0x04 */
    float startAcceleration;    /* 0x08 */
    float endAcceleration;      /* 0x0C */
} LaserParams;

typedef struct SpiderBot_FireLaserShot {
    void *owner;                /* 0x00 */
    BehaviorContext *context;   /* 0x04 */
    char pad_08[0xC];
    const FireParams *params;   /* 0x14 */
    char pad_18[8];
    const LaserParams *laser;   /* 0x20 */
} SpiderBot_FireLaserShot;

typedef struct CollSurfaceInfo {
    VEC4 unk_00;                /* 0x00 */
    Moby *moby;                 /* 0x10 */
    int kind;                   /* 0x14 */
    int unk_18[2];              /* 0x18 */
} CollSurfaceInfo;

typedef struct DUST_ConeEmitter {
    char pad_00[0x24];
    VEC3 pos;                   /* 0x24 */
} DUST_ConeEmitter;

typedef struct STREAK_SphereEmitter {
    VEC3 pos;                   /* 0x00 */
} STREAK_SphereEmitter;

extern const VEC3 G_AtVector;
extern const VEC3 G_UpVector;
extern int G_levelId;
extern unsigned int D_L03_002D5BBC;
extern unsigned int D_L03_002D5BD4;
extern unsigned int D_L03_002D5BEC;
extern int D_L03_00295118;
extern STREAK_SphereEmitter D_L03_00295198;
extern int D_L03_002951B0;
extern DUST_ConeEmitter D_L03_003D7E40;
extern DUST_ConeEmitter D_L03_003D7E90;

extern float sqrtf(float x);
extern float floorf(float x);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void Line_SetColor__FP10Line_GroupUi(Line_Group *lines, unsigned int color);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern void VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *v, float angle);
extern void VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const void *m);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(void *out, const MATRIX3 *m, const VEC3 *v);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const void *b);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);
extern int MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(float *hit, CollSurfaceInfo *info, const void *from, const VEC3 *dir, float length, int a, int b, const Moby *ignore, unsigned int c, unsigned int d);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int a, unsigned int b, unsigned int level, int replay);
extern void EmitParticles__FiPC16DUST_ConeEmitteriff(int bank, const DUST_ConeEmitter *emitter, int count, float first, float step);
extern void EmitParticles__FiPC20STREAK_SphereEmitteriff(int bank, const STREAK_SphereEmitter *emitter, int count, float first, float step);
extern void MobyUtil_GetDesiredAimQuatUp__FP4QUATPC7MATRIX4PC4VEC3T2(QUAT *q, const MATRIX4 *m, const VEC3 *direction, const VEC3 *up);
extern void Update__19ArenaFireProjectilef(SpiderBot_FireLaserShot *self, float dt);

#define LASER_ATTACK_ID 0xF1DBD551

/* How far an angle is on the way from -limit to limit. */
static __inline__ float SweepFraction(float angle, float limit)
{
    return (angle + limit) / (limit + limit);
}

static __inline__ float Lerp(float from, float to, float t)
{
    return (to - from) * t + from;
}

static __inline__ unsigned int WithAlpha(unsigned int color, unsigned int alpha)
{
    return (color & 0xFFFFFF) | (alpha << 24);
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(LengthSq(v));
}

static __inline__ void Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubtractFrom(VEC3 *v, const VEC4 *amount)
{
    v->x -= amount->x;
    v->y -= amount->y;
    v->z -= amount->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddTo(VEC4 *v, const VEC4 *amount)
{
    v->x += amount->x;
    v->y += amount->y;
    v->z += amount->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void Normalize(VEC3 *v)
{
    float length = Length(v);
    float scale = 1.0f / length;

    Scale(v, v, scale);
}

static __inline__ void NormalizeSafe(VEC3 *v)
{
    float lengthSq = LengthSq(v);

    if (!(lengthSq < 9.53674316e-07f)) {
        float length = sqrtf(lengthSq);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

/* Emits the whole particles that have built up, when there are more than the
 * least number, and keeps the fraction. */
static __inline__ void EmitAtRate(const int *bankId, const DUST_ConeEmitter *emitter, float *carry, float rate, float least)
{
    float step = 1.0f / rate;
    float start = *carry;
    int bank = *bankId;
    float total = start + rate;
    float count = floorf(total);

    if (count > least) {
        EmitParticles__FiPC16DUST_ConeEmitteriff(bank, emitter, (int)count, (1.0f - start) * step, step);
        *carry = total - count;
    } else {
        *carry = total;
    }
}

static __inline__ unsigned int GetEnemyId(const Moby *moby)
{
    return moby->type->forms[moby->form].enemyId;
}

void Update__23SpiderBot_FireLaserShotf(SpiderBot_FireLaserShot *self, float dt)
{
    Moby *moby = self->context->moby;
    LaserData *data = self->context->data;
    SpiderBotState *state = moby->state;

    if (data->firing) {
        if (data->angle > self->laser->maxAngle) {
            data->firing = 0;
            Line_Stop__FP10Line_Group(&data->beam[0]);
            Line_Stop__FP10Line_Group(&data->beam[1]);
            Line_Stop__FP10Line_Group(&data->beam[2]);
        } else {
            VEC3 target;
            VEC3 direction;
            MATRIX3 rotation;
            CollSurfaceInfo surface;
            VEC3 offset;
            MATRIX4 gun;
            VEC3 aim;
            float distance;
            float range;
            float t;
            unsigned int alpha;
            int hit;

            t = SweepFraction(data->angle, self->laser->maxAngle);
            alpha = 255;
            if (t > 0.65f)
                alpha *= (unsigned int)(1.0f - t);
            Line_SetColor__FP10Line_GroupUi(&data->beam[0], WithAlpha(D_L03_002D5BBC, alpha));
            Line_SetColor__FP10Line_GroupUi(&data->beam[1], WithAlpha(D_L03_002D5BD4, alpha));
            Line_SetColor__FP10Line_GroupUi(&data->beam[2], WithAlpha(D_L03_002D5BEC, alpha));

            data->turnSpeed += Lerp(self->laser->startAcceleration, self->laser->endAcceleration, t);
            data->angle += data->turnSpeed;

            range = self->params->maxRange;
            ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
            SubtractFrom(&target, &moby->pos);
            if (LengthSq(&target) < range * range - 4.0f)
                range = Length(&target) + 1.0f;

            Scale(&direction, &G_AtVector, range);
            direction.y -= data->start.y - moby->pos.y;
            Normalize(&direction);
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&direction, &direction, data->angle);
            VEC_CopyMat4Mat3__FP7MATRIX3PC7MATRIX4(&rotation, moby);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&direction, &rotation, &direction);

            hit = 0;
            distance = self->params->maxRange;
            if (MOBYCOLL_RayBulletCollisionFilterMoby__FPfP15CollSurfaceInfoPC4VEC3T2fiiPC4MobyUiUi(&distance, &surface, &data->start, &direction, self->params->maxRange, 0x28, 0, moby, 0, 0))
                hit = 1;
            else
                distance = self->params->maxRange;

            Scale(&direction, &G_AtVector, range);
            direction.y -= data->start.y - moby->pos.y;
            Normalize(&direction);
            Scale(&offset, &direction, distance);
            VEC_RotateVec3AroundY__FP4VEC3PC4VEC3f(&offset, &offset, data->angle);
            VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&data->end, &rotation, &offset);
            AddTo(&data->end, &data->start);

            if (hit && surface.kind == 2) {
                MobyType *type = surface.moby->type;

                if (type->damage != 0) {
                    float damage = ENEMYSTATS_GetAttackDamage__FUiUiUib(GetEnemyId(moby), LASER_ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    int damageType = ENEMYSTATS_GetAttackType__FUiUiUib(GetEnemyId(moby), LASER_ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
                    int strength = ENEMYSTATS_GetAttackStrength__FUiUiUib(GetEnemyId(moby), LASER_ATTACK_ID, G_levelId, GLOBALVARS_IsInReplayMode__Fv());

                    type->damage(surface.moby, damage, damageType, strength, &data->end, &moby->forward, moby);
                }
            }

            Copy(&D_L03_003D7E40.pos, &data->end);
            EmitAtRate(&D_L03_002951B0, &D_L03_003D7E40, &data->emitEnd, 1.0f, 0.0f);
            Copy(&D_L03_00295198.pos, &data->end);
            EmitParticles__FiPC20STREAK_SphereEmitteriff(D_L03_00295118, &D_L03_00295198, 5, 0.0f, 0.0f);
            Copy(&D_L03_003D7E90.pos, &data->start);
            EmitAtRate(&D_L03_002951B0, &D_L03_003D7E90, &data->emitStart, 1.0f, 0.0f);

            VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&gun, &data->gunMatrix, moby);
            MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &gun, 2.0f / 3.0f, 2.0f / 3.0f, 2.0f / 3.0f);
            Subtract(&aim, &data->end, &gun.row[3]);
            NormalizeSafe(&aim);
            MobyUtil_GetDesiredAimQuatUp__FP4QUATPC7MATRIX4PC4VEC3T2(&state->gunRotation, &gun, &aim, &G_UpVector);
        }
    } else {
        Update__19ArenaFireProjectilef(self, dt);
    }
}
