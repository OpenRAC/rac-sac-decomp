/* CLANK_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 1992 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages the player as Clank: asks the damage callback and the current state
 * first, throws sparks, shocks the attacker of a type 2 hit when gadget 0x10 is
 * selected and its level is at least 3, lowers the health, and then either
 * kills him or stores the direction of the hit and starts the matching reaction.
 * Returns 0 for no effect, 1 when he is dying, 2 for a hit and 3 for the deadly
 * one.
 * The health is written twice when the damage takes it below zero, first the
 * difference and then zero. The result of the damage callback is complemented
 * and compared with zero, a test for -1 that the retail code makes this way.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                             /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;                     /* 0x64 */
} Moby;

typedef struct StateVtbl {
    char pad_00[0x50];
    short getTypeDelta;                     /* 0x50 */
    short getTypeIndex;
    int (*getType)(void *self);             /* 0x54 */
} StateVtbl;

typedef struct State {
    int field_0;
    int field_4;
    const StateVtbl *vtbl;                  /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;
    State *current;                         /* 0x04 */
} StateMachine;

struct PLAYER;
typedef int (*DamageCallback)(struct PLAYER *self, float *damage, int *type, int *strength,
                              const VEC4 *pos, const VEC4 *dir, Moby *source);

typedef struct PLAYER {
    MATRIX4 matrix;                         /* 0x000 */
    char pad_040[0x1D8 - 0x40];
    float height;                           /* 0x1D8 */
    char pad_1DC[0x260 - 0x1DC];
    Moby *moby;                             /* 0x260 */
    unsigned int flags;                     /* 0x264 */
    char pad_268[0x274 - 0x268];
    float health;                           /* 0x274 */
    char pad_278[0x27C - 0x278];
    VEC3 hitDir;                            /* 0x27C */
    char pad_288[0x28C - 0x288];
    int hitTimer;                           /* 0x28C */
    char pad_290[0x294 - 0x290];
    float knockback;                        /* 0x294 */
    unsigned char fullHitDir;               /* 0x298 */
    char pad_299[0x344 - 0x299];
    int gadget;                             /* 0x344 */
    char pad_348[0xAAC - 0x348];
    DamageCallback damageCallback;          /* 0xAAC */
    char pad_AB0[0xAB4 - 0xAB0];
    StateMachine machine;                   /* 0xAB4 */
    char pad_ABC[0xAC8 - 0xABC];
    State state_AC8;
    char pad_AD4[0xAF4 - 0xAD4];
    State state_AF4;
    char pad_B00[0xB98 - 0xB00];
    State state_B98;
    char pad_BA4[0xBA8 - 0xBA4];
    State state_BA8;
    char pad_BB4[0xC04 - 0xBB4];
    State firstPerson;                      /* 0xC04 */
    char pad_C10[0xC24 - 0xC10];
    State hit;                              /* 0xC24 */
    State hitHard;                          /* 0xC30 */
    State dying;                            /* 0xC3C */
    State state_C48;
    State state_C54;
    char pad_C60[0xCB8 - 0xC60];
    State state_CB8;
    char pad_CC4[0xCF4 - 0xCC4];
    State state_CF4;
    State state_D00;
    char pad_D0C[0x1154 - 0xD0C];
    char translator[0x11E0 - 0x1154];       /* 0x1154 */
    int firstPersonLock;                    /* 0x11E0 */
    char pad_11E4[0x11F2 - 0x11E4];
    unsigned char hitCount;                 /* 0x11F2 */
    char pad_11F3[0x11F8 - 0x11F3];
    int sparkTimer;                         /* 0x11F8 */
    int laserTimer;                         /* 0x11FC */
} PLAYER;

typedef struct SPARK_Config SPARK_Config;

typedef struct SPARK_ConeEmitter {
    VEC3 right;                             /* 0x00 */
    VEC3 up;                                /* 0x0C */
    VEC3 forward;                           /* 0x18 */
    VEC3 center;                            /* 0x24 */
    float radius0;                          /* 0x30 */
    float radius1;                          /* 0x34 */
    float angle;                            /* 0x38 */
    float height;                           /* 0x3C */
    const SPARK_Config *config;             /* 0x40 */
} SPARK_ConeEmitter;

typedef struct GADGET_Data {
    char pad_00[0x5C];
    unsigned int level;                     /* 0x5C */
} GADGET_Data;

typedef struct DamageInfo {
    int type;                               /* 0x00 */
    float damage;                           /* 0x04 */
    int field_8;
    int strength;                           /* 0x0C */
} DamageInfo;

typedef struct WeaponDamage {
    DamageInfo info;                        /* 0x00 */
    char pad_10[0x118 - 0x10];
} WeaponDamage;

typedef struct SkillPointTempData {
    char pad_0[0xF];
    unsigned char hitsLeft;                 /* 0xF */
} SkillPointTempData;

typedef struct MobyShockedConfig MobyShockedConfig;

extern const VEC3 G_UpVector;
extern const VEC3 D_L01_002AAC70;
extern const SPARK_Config D_L01_002AB2A8;
extern const MobyShockedConfig D_L01_002AB438;
extern int D_L01_0026B3D0;
extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern const WeaponDamage g_weaponstats_damageInfo[];

extern float sqrtf(float x);
extern int rand(void);
extern void GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(VEC3 *out, const MATRIX4 *matrix,
                                                              const VEC4 *pos, const VEC4 *dir,
                                                              Moby *source);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *matrix, const VEC3 *v);
extern void EmitParticles__FiPC17SPARK_ConeEmitteriff(int system, const SPARK_ConeEmitter *emitter,
                                                      int count, float age, float step);
extern GADGET_Data *GADGET_GetData__FUi(unsigned int gadget);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
    Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, PLAYER *player,
    int strength, Moby *source, int reuse);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void Level01MuseumHelpManager_DeathByLasers__Fv(void);
extern void AnimTranslator_Stop__FP14AnimTranslator(void *translator);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void FIRSTPERSON_GetHit__FP6PLAYER(PLAYER *self);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Sub(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ int RandomInt(int low, int count)
{
    return low + rand() % count;
}

static __inline__ State *GetState(StateMachine *machine)
{
    return machine->current;
}

static __inline__ int IsDying(PLAYER *self)
{
    State *state = GetState(&self->machine);
    int dying = 0;

    if (state == &self->dying || state == &self->state_BA8 || state == &self->state_C48
        || state == &self->state_C54 || state == &self->state_D00)
        dying = 1;
    return dying;
}

static __inline__ void Normalize(VEC3 *v, float square)
{
    float length = Sqrt(square);
    float inverse = 1.0f / length;

    v->x *= inverse;
    v->y *= inverse;
    v->z *= inverse;
}

static __inline__ void NormalizeFlat(VEC3 *v, const VEC4 *fallback)
{
    float square = v->x * v->x + v->z * v->z;

    if (square < 9.5367431640625e-7f) {
        v->x = fallback->x;
        v->z = fallback->z;
    } else {
        float length = Sqrt(square);
        float inverse = 1.0f / length;

        v->x = inverse * v->x;
        v->z = inverse * v->z;
    }
}

static __inline__ const DamageInfo *GetDamageInfo(int gadget)
{
    return &g_weaponstats_damageInfo[gadget].info;
}

static __inline__ void Shock(PLAYER *self, Moby *target, Moby *source)
{
    const DamageInfo *info = GetDamageInfo(0x10);

    MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
        target, &D_L01_002AB438, info->damage, 0x10, self, info->strength, source, 1);
}

static __inline__ void EnterHit(PLAYER *self, unsigned char allowed)
{
    if (allowed) {
        AnimTranslator_Stop__FP14AnimTranslator(self->translator);
        SetActiveState__12StateMachineP5State(&self->machine, &self->hit);
    }
}

static __inline__ void EnterHitHard(PLAYER *self, unsigned char allowed)
{
    if (allowed) {
        AnimTranslator_Stop__FP14AnimTranslator(self->translator);
        SetActiveState__12StateMachineP5State(&self->machine, &self->hitHard);
    }
}

int CLANK_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    PLAYER *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *source)
{
    State *state;
    unsigned char dying;

    if (!(self->flags & 0x8000))
        return 0;
    if (self->damageCallback != 0) {
        int result = self->damageCallback(self, &damage, &type, &strength, pos, dir, source);

        if (~result != 0)
            return result;
    }

    state = GetState(&self->machine);
    if (state != 0) {
        if (state->vtbl->getType((char *)state + state->vtbl->getTypeDelta) == 0x259FB3
            || state == &self->state_CF4)
            return 0;
    }

    if (self->sparkTimer <= 0) {
        SPARK_ConeEmitter emitter;
        int count;

        GU_GetDamageDir__FP4VEC3PC7MATRIX4PC4VEC4T2P4Moby(&emitter.forward, &self->matrix, pos, dir,
                                                          source);
        Set(&emitter.forward, -emitter.forward.x, -emitter.forward.y, -emitter.forward.z);
        Set(&emitter.up, G_UpVector.x, G_UpVector.y, G_UpVector.z);
        Set(&emitter.right, emitter.forward.z, 0.0f, -emitter.forward.x);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&emitter.center, &self->matrix, &D_L01_002AAC70);
        emitter.config = &D_L01_002AB2A8;
        emitter.radius0 = 0.1f;
        emitter.radius1 = 0.25f;
        emitter.height = self->height;
        emitter.angle = 0.52359879f;
        count = RandomInt(5, 5);
        EmitParticles__FiPC17SPARK_ConeEmitteriff(D_L01_0026B3D0, &emitter, count, 0.0f, 0.0f);
        self->sparkTimer = 5;
    }

    if (type == 2 && self->gadget == 0x10 && GADGET_GetData__FUi(0x10)->level >= 3)
        Shock(self, source, self->moby);

    if (type == 0x12) {
        if (self->laserTimer > 0)
            return 0;
    } else if (self->hitTimer != 0) {
        return 0;
    }
    dying = IsDying(self);
    if (dying)
        return 1;

    GLOBALVARS_ResetBoltMultiplier__Fv();
    self->hitCount++;
    if (G_levelId == 4) {
        if (g_skillPointTempData.hitsLeft != 0 && g_skillPointTempData.hitsLeft < 0x40)
            g_skillPointTempData.hitsLeft = 0x80;
    }

    if (strength == 0)
        self->knockback = 0.0f;
    else
        self->knockback = 0.05f;

    self->health -= damage;
    if (self->health < 0.0f)
        self->health = 0.0f;
    if (self->hitTimer != 0 && self->health > 0.0f) {
        self->laserTimer = 8;
        return 2;
    }
    if (self->health == 0.0f) {
        if (G_levelId == 1 && type == 0x12)
            Level01MuseumHelpManager_DeathByLasers__Fv();
        AnimTranslator_Stop__FP14AnimTranslator(self->translator);
        SetActiveState__12StateMachineP5State(&self->machine, &self->dying);
        GLOBALVARS_CountPlayerDeath__Fv();
        if (self->moby != 0)
            self->moby->flags |= 8;
        return 3;
    }

    self->hitTimer = 75;
    if (type == 1 || type == 0x12) {
        VEC3 *hitDir = &self->hitDir;
        float square;

        hitDir->x = -dir->x;
        hitDir->y = -dir->y;
        hitDir->z = -dir->z;
        square = hitDir->x * hitDir->x + hitDir->y * hitDir->y + hitDir->z * hitDir->z;
        if (!(square < 9.5367431640625e-7f))
            Normalize(hitDir, square);
        self->fullHitDir = 0;
        if (type == 0x12)
            self->laserTimer = 8;
    } else if (type == 0 || type == 0xC || type == 0x11 || type == 5) {
        VEC3 *hitDir = &self->hitDir;

        hitDir->x = pos->x - self->matrix.pos.x;
        hitDir->z = pos->z - self->matrix.pos.z;
        NormalizeFlat(hitDir, &self->matrix.forward);
        self->hitDir.y = 0.0f;
        self->fullHitDir = 0;
    } else if (type == 2) {
        VEC3 *hitDir = &self->hitDir;
        float square;

        Sub(hitDir, pos, &self->matrix.pos);
        square = hitDir->x * hitDir->x + hitDir->y * hitDir->y + hitDir->z * hitDir->z;
        if (!(square < 9.5367431640625e-7f))
            Normalize(hitDir, square);
        self->fullHitDir = 1;
        if (self->gadget == 0x10 && GADGET_GetData__FUi(0x10)->level >= 3)
            Shock(self, source, 0);
    }

    if (state == &self->state_B98 || state == &self->state_AC8 || state == &self->state_AF4
        || state == &self->hitHard) {
        EnterHitHard(self, strength != 0 && state != &self->hitHard);
    } else if (state == &self->firstPerson && self->firstPersonLock == 0) {
        FIRSTPERSON_GetHit__FP6PLAYER(self);
    } else {
        EnterHit(self, state != &self->state_CB8 && strength != 0 && state != &self->hit);
    }
    return 2;
}
