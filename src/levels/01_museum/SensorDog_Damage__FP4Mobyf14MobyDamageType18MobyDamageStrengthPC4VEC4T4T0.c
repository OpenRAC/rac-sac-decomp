/* SensorDog_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages the sensor dog. The state machine of the dog may answer the hit itself;
 * otherwise the dog loses health and is hit or dies, and the first deaths can show
 * a help text. Notes for a skill point when certain mobies did the damage.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct State {
    char pad_00[0x18];
} State;

typedef struct StateMachine {
    void *unk_00;
    State *current;                     /* 0x04 */
    char pad_08[0x54];
} StateMachine;

typedef struct SensorDogContent {
    float health;                       /* 0x000 */
    char pad_004[0x80];
    StateMachine machine;               /* 0x084 */
    char pad_0E0[0xEC];
    State death;                        /* 0x1CC */
    State getHit;                       /* 0x1E4 */
} SensorDogContent;

typedef struct MobyType {
    char pad_00[0x4B];
    unsigned char category;             /* 0x4B */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                     /* 0x40 */
    char pad_44[0x14];
    SensorDogContent *state;            /* 0x58 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xC];
    unsigned char field_0C;             /* 0x0C */
    unsigned char field_0D;             /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern const char D_L01_002A95E0[];

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength, const VEC4 *from, const VEC4 *dir, Moby *attacker);

extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_ShouldShowOneLiner__Fv(void);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int rand(void);

static __inline__ State *GetActiveState(const StateMachine *machine)
{
    return machine->current;
}

typedef struct Bool {
    unsigned char value;
} Bool;

/* This state can always be entered. */
static __inline__ unsigned char CanActivate(void)
{
    return 1;
}

static __inline__ Bool CanGetHit(int strength)
{
    Bool can;

    can.value = strength != 0 && CanActivate();
    return can;
}

static __inline__ float RandomFloat(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

int SensorDog_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *from, const VEC4 *dir, Moby *attacker)
{
    SensorDogContent *content;
    int result;

    if (g_skillPointTempData.field_0C > 0 && g_skillPointTempData.field_0C < 0x40 && attacker != 0
        && (attacker->type->category == 11 || attacker->type->category == 13))
        g_skillPointTempData.field_0C = 0x80;
    content = self->state;
    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        &content->machine, damage, type, strength, from, dir, attacker);
    if (result != -1)
        return result;
    content->health -= damage;
    if (GetActiveState(&content->machine) == &content->getHit || GetActiveState(&content->machine) == &content->death)
        return 2;
    if (content->health <= 0.0f) {
        if (!HUDHELP_WasShown__Fi(-0x157) && HUDHELP_ShouldShowOneLiner__Fv() && RandomFloat() < 0.1f)
            HUDHELP_showHelp__FPCciUibT3(D_L01_002A95E0, -0x157, 0xFFFFFFFF, 0, 0);
        SetActiveState__12StateMachineP5State(&content->machine, &content->death);
        return 3;
    } else {
        if (CanGetHit(strength).value)
            SetActiveState__12StateMachineP5State(&content->machine, &content->getHit);
        return 2;
    }
}
