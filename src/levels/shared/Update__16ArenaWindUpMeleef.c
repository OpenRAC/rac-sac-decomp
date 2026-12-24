/* Update__16ArenaWindUpMeleef -- 1020 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the phases of the wind-up attack: start, wind-up, strike and recovery. During
 * the strike, breakables and a target within reach are damaged; at the end the delay
 * before the next attack is set.
 *
 * The slow motion is a member of the machine, yet its address is tested against
 * null, and the y and w of the hit position are stored but never read; the retail
 * code does the same.
 */

typedef struct AnimData AnimData;

typedef struct VEC2 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
    float w;                    /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0x20];          /* 0x00 */
    unsigned int enemyId;       /* 0x20 */
    char pad_24[0x10];          /* 0x24 */
} MobyForm;

typedef struct MobyType {
    char pad_00[0x04];          /* 0x00 */
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];          /* 0x00 */
    VEC4 forward;               /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
} Moby;

typedef struct WindUpData {
    float time;                 /* 0x00 */
    unsigned char phase;        /* 0x04 */
} WindUpData;

typedef struct WindUpConfig {
    const AnimData *startAnim;  /* 0x00 */
    const AnimData *windUpAnim; /* 0x04 */
    unsigned char timedWindUp;  /* 0x08 */
    float windUpTime;           /* 0x0C */
    const AnimData *attackAnim; /* 0x10 */
    const AnimData *endAnim;    /* 0x14 */
    float hitStart;             /* 0x18 */
    float hitEnd;               /* 0x1C */
    float delay;                /* 0x20 */
    float reach;                /* 0x24 */
    float radius;               /* 0x28 */
    float height;               /* 0x2C */
    char pad_30[0x0C];          /* 0x30 */
    unsigned int attack;        /* 0x3C */
} WindUpConfig;

typedef struct SlowMo {
    char pad_00[0x04];          /* 0x00 */
    float rate;                 /* 0x04 */
} SlowMo;

typedef struct StateMachine {
    char pad_00[0x0C];          /* 0x00 */
    WindUpData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
    SlowMo slowMo;              /* 0x14 */
} StateMachine;

typedef struct ArenaWindUpMelee {
    char pad_00[0x04];          /* 0x00 */
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x08];          /* 0x08 */
    const WindUpConfig *config; /* 0x10 */
    char pad_14[0x04];          /* 0x14 */
    float delay;                /* 0x18 */
} ArenaWindUpMelee;

extern int G_levelId;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaWindUpMelee *self, const AnimData *anim, int restart, int loop, float time);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetAttackDamage__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackType__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern int ENEMYSTATS_GetAttackStrength__FUiUiUib(unsigned int enemy, unsigned int attack, unsigned int level, int replay);
extern void ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(unsigned int target, float damage, int type, int strength, VEC4 *pos, VEC4 *dir, Moby *source);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern void Update__13ArenaBehaviorf(ArenaWindUpMelee *self, float elapsed);

static __inline__ const SlowMo *GetSlowMo(ArenaWindUpMelee *self)
{
    return &self->machine->slowMo;
}

static __inline__ float ScaleTime(const SlowMo *slowMo, float elapsed)
{
    return slowMo != 0 ? elapsed * slowMo->rate : elapsed;
}

static __inline__ unsigned int GetEnemyId(const Moby *moby)
{
    return moby->type->forms[moby->form].enemyId;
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

static __inline__ void MoveFlat(VEC4 *out, const VEC4 *from, const VEC4 *dir, float distance)
{
    out->x = from->x + dir->x * distance;
    out->z = from->z + dir->z * distance;
}

void Update__16ArenaWindUpMeleef(ArenaWindUpMelee *self, float elapsed)
{
    WindUpData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    const SlowMo *slowMo = GetSlowMo(self);

    switch (data->phase) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (self->config->windUpAnim != 0) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->windUpAnim, 0, 1, 0.0f);
                data->phase = 1;
            } else {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->attackAnim, 0, 1, 0.0f);
                data->phase = 2;
            }
        }
        break;
    case 1:
        if (self->config->timedWindUp) {
            data->time += ScaleTime(slowMo, elapsed);
            if (data->time > self->config->windUpTime) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->attackAnim, 0, 1, 0.0f);
                data->time = 0.0f;
                data->phase = 2;
            }
        } else if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->attackAnim, 0, 1, 0.0f);
            data->phase = 2;
        }
        break;
    case 2: {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (time >= self->config->hitStart && time <= self->config->hitEnd) {
            VEC3 target;
            VEC4 hit;
            VEC2 delta;
            float reach;

            GU_DamageBreakables__FPC7MATRIX4ffUi(moby, self->config->height, self->config->reach, 0);
            ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &target);
            reach = self->config->reach;
            MoveFlat(&hit, &moby->pos, &moby->forward, reach);
            hit.y = moby->pos.y + self->config->height;
            hit.w = 1.0f;
            delta.x = hit.x - target.x;
            delta.y = hit.z - target.z;
            if (delta.x * delta.x + delta.y * delta.y <= self->config->radius * self->config->radius
                && target.y <= moby->pos.y + self->config->height) {
                float damage = GetAttackDamage(GetEnemyId(moby), self->config->attack);
                int type = GetAttackType(GetEnemyId(moby), self->config->attack);
                int strength = GetAttackStrength(GetEnemyId(moby), self->config->attack);

                ENEMYTARGET_DamageTarget__FUif14MobyDamageType18MobyDamageStrengthP4VEC4T4P4Moby(0, damage, type, strength, &moby->pos, &moby->forward, moby);
            }
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (self->config->endAnim != 0) {
                BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, self->config->endAnim, 0, 1, 0.0f);
                data->phase = 3;
            } else {
                self->delay = self->config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
                data->phase = 4;
            }
        }
        break;
    }
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            self->delay = self->config->delay * MobyUtil_GetEnemyAttackDelayCoefficient__Fv();
            data->phase = 4;
        }
        break;
    }
    Update__13ArenaBehaviorf(self, elapsed);
}
