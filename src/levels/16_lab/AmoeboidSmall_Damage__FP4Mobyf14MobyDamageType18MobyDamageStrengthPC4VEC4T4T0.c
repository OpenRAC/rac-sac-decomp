/* AmoeboidSmall_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 764 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spoils the running skill point when a small amoeboid is hit by anything but the
 * allowed weapons, then takes the damage off its health and starts the death,
 * knockback or flinch reaction. Returns the kind of hit that was applied.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Navigate Navigate;
typedef struct LaunchAnims LaunchAnims;
typedef struct Moby Moby;

typedef struct State {
    int unk_00;
    int unk_04;
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    int unk_00;
    State *active;                  /* 0x04 */
} StateMachine;

typedef struct BasicGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} BasicGetHit;

typedef struct AmoeboidData {
    float health;                   /* 0x000 */
    char pad_04[0x98];
    StateMachine machine;           /* 0x09C */
    char pad_0A4[0x1C];
    State idle;                     /* 0x0C0 */
    char pad_0CC[0xAC];
    BasicGetHit death;              /* 0x178 */
    BasicGetHit flinch;             /* 0x190 */
    BasicGetHit knockback;          /* 0x1A8 */
} AmoeboidData;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int hash;              /* 0x30 */
    char pad_34[0x17];
    unsigned char category;         /* 0x4B */
} MobyType;

struct Moby {
    char pad_00[0x20];
    VEC4 up;                        /* 0x20 */
    char pad_30[0x10];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;             /* 0x54 */
    AmoeboidData *data;             /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char amoeboidKills;    /* 0x0C */
} SkillPointTempData;

extern PLAYER *g_pActivePlayer;
extern SkillPointTempData g_skillPointTempData;
extern float D_L16_002B73B8;    /* flinch speed */
extern float D_L16_002B73BC;    /* knockback speed */
extern float D_L16_002B73C0;    /* death speed */

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern int CanActivate__11BasicGetHit(const BasicGetHit *self);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    BasicGetHit *self, Navigate *navigate, float health, float speed, float time, const VEC4 *position,
    const VEC4 *direction, Moby *source, const LaunchAnims *anims);

static __inline__ void Negate(VEC4 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ int WasHandled(int result)
{
    return result != -1;
}

static __inline__ int IsActive(const StateMachine *machine, const State *state)
{
    return machine->active == state;
}

static __inline__ int IsHeavyHit(int strength)
{
    return strength >= 3;
}

typedef struct Reaction {
    unsigned char allowed;
} Reaction;

int AmoeboidSmall_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    AmoeboidData *data = self->data;
    Navigate *navigate = self->navigate;
    int result;
    Reaction canKnockback;
    Reaction canFlinch;

    if (IsActive(&data->machine, &data->idle))
        return 1;

    if (g_skillPointTempData.amoeboidKills > 0 && g_skillPointTempData.amoeboidKills < 64) {
        if (source != 0 && source->type != 0
            && (source->type->category == 11 || source->type->category == 13 || source->type->category == 14
                || source->type->hash == 0x1BC76FC1)
            && source->type->hash != 0xDDE92617 && source->type->hash != 0x73C8E5A9
            && source->type->hash != 0x3795CB33 && source != g_pActivePlayer->moby) {
            g_skillPointTempData.amoeboidKills = 0x80;
        }
    }

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &data->machine, damage, type, strength, position, direction, source);
    if (WasHandled(result))
        return result;

    data->health -= damage;
    if (IsActive(&data->machine, &data->death.base))
        return 2;

    if (data->health <= 0.0f) {
        Negate(&self->up);
        SetActiveState__12StateMachineP5State(&data->machine, &data->death.base);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &data->death, navigate, 0.0f, D_L16_002B73C0, 0.1f, position, direction, source, 0);
        return 3;
    }

    canKnockback.allowed = 0;
    if (IsHeavyHit(strength))
        canKnockback.allowed = CanActivate__11BasicGetHit(&data->knockback) != 0;
    if (canKnockback.allowed) {
        SetActiveState__12StateMachineP5State(&data->machine, &data->knockback.base);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &data->knockback, navigate, 0.0f, D_L16_002B73BC, 0.1f, position, direction, source, 0);
        return 2;
    }

    canFlinch.allowed = 0;
    if (strength != 0 && !(self->flags & 0x1000000))
        canFlinch.allowed = CanActivate__11BasicGetHit(&data->flinch) != 0;
    if (canFlinch.allowed) {
        SetActiveState__12StateMachineP5State(&data->machine, &data->flinch.base);
        StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
            &data->flinch, navigate, 0.0f, D_L16_002B73B8, 0.1f, position, direction, source, 0);
    }
    return 2;
}
