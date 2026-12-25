/* Update__16ConditionalMeleef -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the target and the breakables in reach during the hitting part of the attack
 * animation.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 MATRIX4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ConditionalMeleeConfig {
    unsigned int anim;              /* 0x00 */
    float hitStart;                 /* 0x04 */
    float hitEnd;                   /* 0x08 */
    float delay;                    /* 0x0C */
    float hitForward;               /* 0x10 */
    float hitUp;                    /* 0x14 */
    float hitRadius;                /* 0x18 */
    float range;                    /* 0x1C */
    float minCos;                   /* 0x20 */
    unsigned int attack;            /* 0x24 */
} ConditionalMeleeConfig;

typedef struct ConditionalMelee {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[8];
    ConditionalMeleeConfig *config; /* 0x10 */
} ConditionalMelee;

extern unsigned int G_levelId;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff(const MATRIX4 *matrix, unsigned int flags, float a, float b, float c);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int type, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int type, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int type, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int index, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);

static __inline__ float GetAttackDamage(unsigned int type, unsigned int attack)
{
    return ENEMYSTATS_GetAttackDamage__FUiUiUib(type, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackType(unsigned int type, unsigned int attack)
{
    return ENEMYSTATS_GetAttackType__FUiUiUib(type, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

static __inline__ int GetAttackStrength(unsigned int type, unsigned int attack)
{
    return ENEMYSTATS_GetAttackStrength__FUiUiUib(type, attack, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}

void Update__16ConditionalMeleef(ConditionalMelee *self, float dt)
{
    Moby *moby = self->machine->moby;
    float t = MOBY_GetMobyAnimTime__FPC4Moby(moby);

    if (t >= self->config->hitStart && t <= self->config->hitEnd) {
        if (GU_DamageTargetAndBreakables__FPC7MATRIX4Uifff((const MATRIX4 *)moby, 0, self->config->hitForward, self->config->hitUp, self->config->hitRadius)) {
            float damage = GetAttackDamage(moby->type->id, self->config->attack);
            int type = GetAttackType(moby->type->id, self->config->attack);
            int strength = GetAttackStrength(moby->type->id, self->config->attack);

            ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &moby->pos, &moby->forward, moby);
        }
    }
}
