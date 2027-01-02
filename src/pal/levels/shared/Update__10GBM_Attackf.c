/* Update__10GBM_Attackf -- 1240 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the attack: turns to the target, charges up while emitting particles,
 * fires six electric arcs in a ring and damages the target while they last.
 */

typedef struct SpringParams SpringParams;

typedef struct BotParams {
    char pad_00[0x08];
    float turnSpeed;            /* 0x08 */
    float turnAngle;            /* 0x0C */
} BotParams;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Controller Controller;
typedef struct Moby Moby;

struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 up;                    /* 0x10 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x45 - 0x44];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    BotParams *params;          /* 0x54 */
    Controller *controller;     /* 0x58 */
};

struct Controller {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
};

typedef struct MATRIX4 {
    VEC4 right, up, forward, pos;
} MATRIX4;

typedef struct PAR_Group {
    char pad_00[0x14];
} PAR_Group;

typedef struct Electric_Data {
    char pad_00[0x30];
    signed char state;          /* 0x30 */
} Electric_Data;

typedef struct AttackData {
    unsigned int phase;         /* 0x00 */
    float time;                 /* 0x04 */
    PAR_Group group;            /* 0x08 */
    MATRIX4 matrix;             /* 0x1C */
    Electric_Data *arcs[6];     /* 0x5C */
    VEC3 directions[6];         /* 0x74 */
    VEC3 center;                /* 0xBC */
} AttackData;

typedef struct StateMachine {
    char pad_00[0x0C];
    AttackData *data;                /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Attack {
    char pad_00[0x04];
    StateMachine *machine;      /* 0x04 */
} GBM_Attack;

typedef struct Electric_Config Electric_Config;
typedef struct EnergyEffectParticleEmitter EnergyEffectParticleEmitter;

extern const SpringParams D_L20_0023E208;
extern const Electric_Config D_L20_00206AF8;
extern const EnergyEffectParticleEmitter D_L20_0023E280;
extern unsigned int G_levelId;
extern float cosf(float x);
extern float sqrtf(float x);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
    void *matrix, float *speed, float *angle, const VEC4 *target, const SpringParams *spring);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);
extern Electric_Data *Electric_GetPooledData__Fv(void);
extern void Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
    Electric_Data *data, const Electric_Config *config, const void *from, const VEC3 *to,
    const VEC3 *direction);
extern void Electric_Update__FP13Electric_Data(Electric_Data *data);
extern void Electric_Stop__FP13Electric_Data(Electric_Data *data);
extern void Electric_FreePooledData__FP13Electric_Data(Electric_Data *data);
extern void PAR_DestroyGroup__FP9PAR_Group(PAR_Group *group);
extern void EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i(
    PAR_Group *group, const EnergyEffectParticleEmitter *emitter, const MATRIX4 *matrix, int count);
extern unsigned int GadgetBot_GetTargetId__FP4Moby(Moby *moby);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(
    const Moby *moby, unsigned int index, float a, float b, float c);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
    unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ void SetOffset(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void SetScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->y = scale * v->y;
    out->z = scale * v->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void CosSin(float angle, float *cosOut, float *sinOut)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    *cosOut = c;
    *sinOut = s;
}

static __inline__ int IsFinished(const Electric_Data *arc)
{
    return arc->state == 3;
}

static __inline__ float GetAttackDamage(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackType(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackStrength(unsigned int enemy, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(enemy, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void Update__10GBM_Attackf(GBM_Attack *self, float dt)
{
    Moby *moby = self->machine->moby;
    AttackData *data = self->machine->data;
    Controller *controller = moby->controller;
    BotParams *params = moby->params;
    if (controller->target == 0 || controller->target->type->id != 0xA75103E8) {
        return;
    }
    if (data->phase == 0) {
        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
                moby, &params->turnSpeed, &params->turnAngle, &controller->target->pos,
                &D_L20_0023E208) >= 0.95f) {
            data->phase = 1;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1, 0.0f);
        }
    } else if (data->phase == 1) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->phase = 2;
            data->time = 0.0f;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 4, 0.125f, 0, 1, data->time);
        }
    } else if (data->phase == 2) {
        data->time += 1.0f / 25.0f;
        if (data->time >= 0.6f) {
            float cosStep, sinStep, width, height;
            float c = 1.0f;
            float s = 0.0f;
            unsigned int i;

            CosSin(3.14159265f / 3.0f, &cosStep, &sinStep);
            SetOffset(&data->center, &moby->pos, &moby->forward, 1.0f);
            width = 0.5f;
            height = 0.25f;
            for (i = 0; i < 6; i++) {
                float nextSin = cosStep * s - sinStep * c;
                float nextCos = cosStep * c + sinStep * s;
                VEC3 *direction;

                s = nextSin;
                c = nextCos;
                direction = &data->directions[i];
                SetScaled(direction, &moby->right, nextSin * width);
                AddScaled(direction, &moby->up, nextCos * height);
                data->arcs[i] = Electric_GetPooledData__Fv();
                if (data->arcs[i] != 0) {
                    Electric_Start__FP13Electric_DataPC15Electric_ConfigPC4VEC3N22(
                        data->arcs[i], &D_L20_00206AF8, &data->matrix.pos, &data->center, direction);
                }
            }
            data->phase = 3;
            PAR_DestroyGroup__FP9PAR_Group(&data->group);
        } else {
            EnergyEffect_EmitParticles__FP9PAR_GroupPC27EnergyEffectParticleEmitterPC7MATRIX4i(
                &data->group, &D_L20_0023E280, &data->matrix, 3);
        }
    } else if (data->phase == 3) {
        unsigned int i;
        unsigned int target;

        for (i = 0; i < 6; i++) {
            if (data->arcs[i] != 0) {
                Electric_Update__FP13Electric_Data(data->arcs[i]);
            }
        }
        if (data->arcs[0] == 0 || IsFinished(data->arcs[0])) {
            unsigned int j;

            for (j = 0; j < 6; j++) {
                if (data->arcs[j] != 0) {
                    Electric_Stop__FP13Electric_Data(data->arcs[j]);
                    Electric_FreePooledData__FP13Electric_Data(data->arcs[j]);
                    data->arcs[j] = 0;
                }
            }
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 5, 0.125f, 0, 1, 0.0f);
            data->phase = 4;
        }
        target = GadgetBot_GetTargetId__FP4Moby(controller->target);
        if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, target, 1.0f, 1.0f, 0.9f)) {
            float damage = GetAttackDamage(moby->type->id, 0xDC4E08A3);
            int type = GetAttackType(moby->type->id, 0xDC4E08A3);
            int strength = GetAttackStrength(moby->type->id, 0xDC4E08A3);

            ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
                target, damage, type, strength, &moby->pos, &moby->forward, moby);
        }
    }
}
