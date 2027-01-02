/* Update__12TurnAndMeleef -- 632 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns an enemy towards its target, plays the melee animation, damages the
 * target during the hit window, then waits out the delay before the behavior
 * ends. The result of GU_RotateTowardsTarget is used only before the attack; the
 * later calls drop it.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct SpringParams SpringParams;

typedef struct TurnAndMeleeConfig {
    unsigned int attackAnim;        /* 0x00 */
    unsigned int idleAnim;          /* 0x04 */
    char pad_08[4];
    float hitStart;                 /* 0x0C */
    float hitEnd;                   /* 0x10 */
    float delay;                    /* 0x14 */
    float unk_18;                   /* 0x18 */
    float unk_1C;                   /* 0x1C */
    float unk_20;                   /* 0x20 */
    float maxAngle;                 /* 0x24 */
    const SpringParams *spring;     /* 0x28 */
    float turnStart;                /* 0x2C */
    float turnEnd;                  /* 0x30 */
    unsigned int damageType;        /* 0x34 */
} TurnAndMeleeConfig;

typedef struct MeleeData {
    float delay;                    /* 0x00 */
    char pad_04[4];
    float angle;                    /* 0x08 */
    float angleSpeed;               /* 0x0C */
    unsigned char phase;            /* 0x10 */
} MeleeData;

typedef struct StateMachine {
    char pad_00[0xC];
    MeleeData *transient;           /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

struct TurnAndMelee;

typedef struct VirtualMethod {
    short offset;                   /* 0x00 */
    short index;                    /* 0x02 */
    void (*call)(void *self);       /* 0x04 */
} VirtualMethod;

typedef struct TurnAndMeleeTable {
    char pad_00[0x20];
    VirtualMethod finish;           /* 0x20 */
    char pad_28[0x50];
    VirtualMethod onHit;            /* 0x78 */
    VirtualMethod onDamage;         /* 0x80 */
} TurnAndMeleeTable;

typedef struct TurnAndMelee {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    const TurnAndMeleeTable *methods; /* 0x08 */
    const TurnAndMeleeConfig *config; /* 0x0C */
    const unsigned int *target;     /* 0x10 */
} TurnAndMelee;

#define CALL_METHOD(self, method) \
    ((self)->methods->method.call((char *)(self) + (self)->methods->method.offset))

extern float GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
    MATRIX4 *mtx, float *angle, float *speed, unsigned int target, const SpringParams *spring);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int flag_a,
                                               int flag_b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const MATRIX4 *mtx, unsigned int target,
                                                          float a, float b, float c);
extern int ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(unsigned int target, unsigned int enemy,
                                                          unsigned int damageType, VEC4 *pos,
                                                          VEC4 *direction, Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void MOBY_Moved__FP4Moby(Moby *moby);

void Update__12TurnAndMeleef(TurnAndMelee *self, float elapsed)
{
    Moby *moby = self->machine->moby;
    MeleeData *data = self->machine->transient;

    if (data->phase == 0) {
        if (GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
                &moby->matrix, &data->angle, &data->angleSpeed, *self->target,
                self->config->spring) <= self->config->maxAngle) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->attackAnim, 0.125f, 0, 1, 0.0f);
            data->phase = 1;
        }
    } else if (data->phase == 1) {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time >= self->config->hitStart && time <= self->config->hitEnd) {
            if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(
                    &moby->matrix, *self->target, self->config->unk_18, self->config->unk_1C,
                    self->config->unk_20)) {
                int result;

                CALL_METHOD(self, onHit);
                result = ENEMYSTATS_DamageTarget__FUiUiUiP4VEC4T3P4Moby(
                    *self->target, moby->type->id, self->config->damageType, &moby->matrix.row[3],
                    &moby->matrix.row[2], moby);
                if (result == 2 || result == 3)
                    CALL_METHOD(self, onDamage);
            }
        }
        if (time >= self->config->turnStart && time <= self->config->turnEnd)
            GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
                &moby->matrix, &data->angle, &data->angleSpeed, *self->target,
                self->config->spring);
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            data->delay = self->config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->idleAnim, 0.125f, 0, 1, 0.0f);
            data->phase = 2;
        }
    } else if (data->phase == 2) {
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(
            &moby->matrix, &data->angle, &data->angleSpeed, *self->target, self->config->spring);
        data->delay = data->delay - 1.0f / 25.0f;
        if (data->delay <= 0.0f)
            CALL_METHOD(self, finish);
    }
    MOBY_Moved__FP4Moby(moby);
}
