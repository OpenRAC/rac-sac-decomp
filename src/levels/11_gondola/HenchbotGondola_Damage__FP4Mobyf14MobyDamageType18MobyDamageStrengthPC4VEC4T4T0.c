/* HenchbotGondola_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage off a gondola henchbot and knocks it back with the big or the
 * small hit reaction, depending on the strength of the hit.
 */

typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct GetHit {
    State base;                         /* 0x00 */
    char pad_0C[0xC];
} GetHit;

typedef struct StateMachine {
    State *first;                       /* 0x00 */
    State *current;                     /* 0x04 */
    char pad_08[0x28];
} StateMachine;

typedef struct Navigate {
    char pad_00[0x140];
} Navigate;

typedef struct HenchbotGondolaContent {
    float health;                       /* 0x000 */
    char pad_004[0x28];
    StateMachine machine;               /* 0x02C */
    Navigate navigate;                  /* 0x05C */
    GetHit getHit;                      /* 0x19C */
    GetHit getHitBig;                   /* 0x1B4 */
    char pad_1CC[0x58];
    State gondolaJump;                  /* 0x224 */
} HenchbotGondolaContent;

struct Moby {
    char pad_00[0x58];
    HenchbotGondolaContent *content;    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                 /* 0x64 */
};

extern const char D_L11_002C5688[];
extern float D_L11_002C5690[4];
extern float D_L11_002C56A0[4];

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source);
extern int CanActivate__11BasicGetHit(GetHit *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    GetHit *self, Navigate *navigate, float a, float b, float c,
    const VEC4 *direction, const VEC4 *impact, Moby *source, const void *anims);

static __inline__ int IsActive(const StateMachine *machine, const State *state)
{
    return machine->current == state;
}

/* Whether the state machine answered the hit itself; -1 means it did not. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

/* Whether a hit is strong enough for the big reaction. */
static __inline__ int IsStrong(int strength)
{
    return strength >= 2;
}

/* Tests a condition handed over as a bool. */
static __inline__ int IsTrue(unsigned char condition)
{
    return condition;
}

int HenchbotGondola_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    HenchbotGondolaContent *content = self->content;

    if (!IsActive(&content->machine, &content->gondolaJump)) {
        int result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
            &content->machine, damage, type, strength, direction, impact, source);

        if (IsHandled(result))
            return result;
        content->health -= damage;
        if (IsTrue(IsStrong(strength) && !(self->flags & 0x1000000)
                   && CanActivate__11BasicGetHit(&content->getHitBig))) {
            SetActiveState__12StateMachineP5State(&content->machine, &content->getHitBig.base);
            StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
                &content->getHitBig, &content->navigate, 10.0f, D_L11_002C5690[strength],
                D_L11_002C56A0[strength], direction, impact, self, D_L11_002C5688);
        } else if (strength == 1 && !(self->flags & 0x1000000)
                   && CanActivate__11BasicGetHit(&content->getHit)) {
            SetActiveState__12StateMachineP5State(&content->machine, &content->getHit.base);
            StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
                &content->getHit, &content->navigate, 10.0f, D_L11_002C5690[strength],
                D_L11_002C56A0[strength], direction, impact, self, D_L11_002C5688);
        }
    }
    return 0;
}
