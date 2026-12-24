/* ArenaAmoeboid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 756 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Flashes the amoeboid, counts the environment kills of the shower level for
 * its skill point, then takes the damage off its health and starts the death,
 * knockback or flinch reaction. Returns the kind of hit that was applied.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;
typedef struct MobyFlashParams MobyFlashParams;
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

typedef struct ArenaGetHit {
    State base;                     /* 0x00 */
    char pad_0C[0xC];
} ArenaGetHit;

typedef struct ArenaAmoeboidData {
    float health;                   /* 0x000 */
    char pad_004[0x9C];
    int mode;                       /* 0x0A0 */
    StateMachine machine;           /* 0x0A4 */
    char pad_0AC[0x1E8];
    ArenaGetHit death;              /* 0x294 */
    ArenaGetHit flinch;             /* 0x2AC */
    ArenaGetHit knockback;          /* 0x2C4 */
} ArenaAmoeboidData;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int hash;              /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    Navigate *navigate;             /* 0x54 */
    ArenaAmoeboidData *data;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char showerKills;      /* 0x0C */
} SkillPointTempData;

extern int G_levelId;
extern SkillPointTempData g_skillPointTempData;
extern MobyFlashParams G_MobyFlash_DefaultParams;
extern float D_L03_002D4538;
extern float D_L03_002D453C;
extern float D_L03_002D4540;

extern void MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(Moby *moby, unsigned int color, const MobyFlashParams *params, int force);
extern int HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(StateMachine *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern int CanActivate__11ArenaGetHit(const ArenaGetHit *self);
extern void MarkFrameAsHit__11ArenaGetHit(ArenaGetHit *self);
extern void StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(ArenaGetHit *self, Navigate *navigate, float health, float speed, float time, const VEC4 *position, const VEC4 *direction, int type, Moby *source, const LaunchAnims *anims);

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

/* A C++ bool result. */
typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool CanKnockback(const ArenaAmoeboidData *data, int strength)
{
    Bool result = { 0 };

    if (IsHeavyHit(strength))
        result.value = CanActivate__11ArenaGetHit(&data->knockback) != 0;
    return result;
}

static __inline__ Bool CanFlinch(const Moby *self, const ArenaAmoeboidData *data, int strength)
{
    Bool result = { 0 };

    if (strength != 0 && !(self->flags & 0x1000000))
        result.value = CanActivate__11ArenaGetHit(&data->flinch) != 0;
    return result;
}

int ArenaAmoeboid_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    ArenaAmoeboidData *data = self->data;
    Navigate *navigate = self->navigate;
    int result;

    MobyColor_Flash__FP4MobyUiPC15MobyFlashParamsb(self, 0xFF0000FF, &G_MobyFlash_DefaultParams, 0);
    if (G_levelId == 21 && source != 0 && data->mode == 2) {
        SkillPointTempData *skill = &g_skillPointTempData;

        if (skill->showerKills > 0 && skill->showerKills < 64) {
            unsigned int hash = source->type->hash;

            if (hash != 0x9707D8E6 && hash != 0x3795CB33 && hash != 0x3FDD057B
                && hash != 0x36919224 && hash != 0xEA0FA0A2) {
                skill->showerKills = 0x80;
            }
        }
    }

    result = HandleDamage__17ArenaStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&data->machine, damage, type, strength, position, direction, source);
    if (WasHandled(result)) {
        return result;
    }

    data->health -= damage;
    if (IsActive(&data->machine, &data->death.base)) {
        return 2;
    }
    if (data->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(&data->machine, &data->death.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(&data->death, navigate, 0.0f, D_L03_002D4540, 0.1f, position, direction, type, source, 0);
        return 3;
    }
    if (CanKnockback(data, strength).value) {
        SetActiveState__12StateMachineP5State(&data->machine, &data->knockback.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(&data->knockback, navigate, 0.0f, D_L03_002D453C, 0.1f, position, direction, type, source, 0);
        MarkFrameAsHit__11ArenaGetHit(&data->flinch);
        return 2;
    }
    if (CanFlinch(self, data, strength).value) {
        SetActiveState__12StateMachineP5State(&data->machine, &data->flinch.base);
        StartKnockback__11ArenaGetHitP8NavigatefffPC4VEC4T514MobyDamageTypeP4MobyPC11LaunchAnims(&data->knockback, navigate, 0.0f, D_L03_002D4538, 0.1f, position, direction, type, source, 0);
        MarkFrameAsHit__11ArenaGetHit(&data->knockback);
    }
    return 2;
}
