/* Update__10BasicMeleef -- 728 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs one melee attack: starts the animation, damages the target during the
 * hit window, turns towards it, and begins the cooldown once the attack ends.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int enemyId; /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;   /* 0x00 */
    VEC4 up;      /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos;     /* 0x30 */
    MobyType *type; /* 0x40 */
} Moby;

typedef struct SpringParams SpringParams;

typedef struct MeleeData {
    float cooldown;        /* 0x00 */
    float attackTime;      /* 0x04 */
    unsigned int targetId; /* 0x08 */
} MeleeData;

typedef struct Brain {
    char pad_00[0xC];
    MeleeData *data; /* 0x0C */
    Moby *moby;      /* 0x10 */
} Brain;

typedef struct BasicMeleeConfig {
    int attackAnim;       /* 0x00 */
    int idleAnim;         /* 0x04 */
    float hitStart;       /* 0x08 */
    float hitEnd;         /* 0x0C */
    float cooldown;       /* 0x10 */
    float field_14;       /* 0x14 */
    float field_18;       /* 0x18 */
    float field_1C;       /* 0x1C */
    SpringParams *spring; /* 0x20 */
    float turnStart;      /* 0x24 */
    float turnEnd;        /* 0x28 */
    unsigned int attackId; /* 0x2C */
    unsigned char finishAttack; /* 0x30 */
    unsigned char timed;  /* 0x31 */
    char pad_32[2];
    float duration;       /* 0x34 */
} BasicMeleeConfig;

typedef struct VirtualMethod {
    short delta;
    short index;
    void (*call)(void *self);
} VirtualMethod;

typedef struct BasicMeleeVtable {
    char pad_00[0x78];
    VirtualMethod onHit;    /* 0x78 */
    VirtualMethod onDamage; /* 0x80 */
} BasicMeleeVtable;

typedef struct BasicMelee {
    int unk_00;
    Brain *brain;             /* 0x04 */
    BasicMeleeVtable *vtable; /* 0x08 */
    BasicMeleeConfig *config; /* 0x0C */
    void *next;               /* 0x10 */
    VEC2 *turn;               /* 0x14 */
} BasicMelee;

extern int G_levelId;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const Moby *moby, unsigned int target, float a, float b, float c);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);
extern void GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(Moby *moby, float *angle, float *speed, unsigned int target, const SpringParams *spring);
extern void MOBY_Moved__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);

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

static __inline__ int IsAttackDone(BasicMelee *self, Moby *moby, MeleeData *data)
{
    if (self->config->timed) {
        return data->attackTime <= 0.0f;
    }
    return MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
}

void Update__10BasicMeleef(BasicMelee *self, float dt)
{
    MeleeData *data = self->brain->data;
    Moby *moby = self->brain->moby;
    float time;

    data->cooldown -= 1.0f / 25.0f;
    if (data->cooldown > 0.0f) {
        return;
    }
    if (MOBY_GetMobyAnim__FPC4Moby(moby) != self->config->attackAnim) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->brain->moby, self->config->attackAnim, 0.125f, 0, 1, 0.0f);
        data->attackTime = self->config->duration;
    }
    data->attackTime -= 1.0f / 25.0f;
    time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    if (time >= self->config->hitStart && time <= self->config->hitEnd) {
        if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(moby, data->targetId, self->config->field_14,
                                                         self->config->field_18, self->config->field_1C)) {
            float damage;
            int type;
            int strength;
            int result;

            self->vtable->onHit.call((char *)self + self->vtable->onHit.delta);
            damage = GetAttackDamage(moby->type->enemyId, self->config->attackId);
            type = GetAttackType(moby->type->enemyId, self->config->attackId);
            strength = GetAttackStrength(moby->type->enemyId, self->config->attackId);
            result = ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(
                data->targetId, damage, type, strength, &moby->pos, &moby->forward, moby);
            if (result == 2 || result == 3) {
                self->vtable->onDamage.call((char *)self + self->vtable->onDamage.delta);
            }
        }
    }
    if (time >= self->config->turnStart && time <= self->config->turnEnd) {
        GU_RotateTowardsTarget__FP7MATRIX4PfT1UiRC12SpringParams(moby, &self->turn->x, &self->turn->y, data->targetId,
                                                                self->config->spring);
        MOBY_Moved__FP4Moby(moby);
    }
    if (IsAttackDone(self, moby, data)) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->idleAnim, 0.125f, 0, 1, 0.0f);
        data->cooldown = self->config->cooldown * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
    }
}
