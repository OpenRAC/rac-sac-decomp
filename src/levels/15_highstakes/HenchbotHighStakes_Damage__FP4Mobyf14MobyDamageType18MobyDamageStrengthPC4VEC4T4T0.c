/* HenchbotHighStakes_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 620 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage off a high stakes henchbot: launches it into its death when the
 * health runs out, otherwise starts the big or the small hit reaction.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Moby Moby;
typedef struct Navigate Navigate;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct GetHit {
    State base;
    char pad_0C[0xC];
} GetHit;

typedef struct StateMachine {
    State *first;
    State *current;                   /* +0x04 */
    State *previous;
    void *owner;
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct HenchbotHighStakesContent {
    float health;                     /* +0x000 */
    char pad_004[0x64];
    StateMachine machine;             /* +0x068 */
    char pad_07C[0x74];
    State death;                      /* +0x0F0 */
    char pad_0FC[0x9C];
    GetHit getHit;                    /* +0x198 */
    GetHit getHitBig;                 /* +0x1B0 */
} HenchbotHighStakesContent;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                         /* +0x30 */
    char pad_3C[0x18];
    Navigate *navigate;               /* +0x54 */
    HenchbotHighStakesContent *content; /* +0x58 */
    char pad_5C[8];
    unsigned int flags;               /* +0x64 */
};

typedef struct AudioEventConfig {
    float unk_00;
    float unk_04;
    float unk_08;
    float unk_0C;
    unsigned int unk_10;
    unsigned char unk_14;
} AudioEventConfig;

extern AudioEventConfig D_L15_00298360;
extern float D_L15_002982C0[4];
extern float D_L15_002982D0[4];
extern const char D_L15_002982E0[];

extern int HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    StateMachine *machine, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d,
    const VEC3 *pos, unsigned int flags, int g);
extern int CanActivate__11BasicGetHit(GetHit *self);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
    GetHit *self, Navigate *navigate, float a, float b, float c,
    const VEC4 *direction, const VEC4 *impact, Moby *source, const void *anims);
extern void StartLaunch__24HenchbotHighStakes_DeathPC4VEC4T1P4Moby18MobyDamageStrength(
    State *self, const VEC4 *direction, const VEC4 *impact, Moby *source, int strength);

/* Plays the hit sound and knocks the henchbot back with the given reaction. */
static __inline__ void StartGetHit(Moby *self, HenchbotHighStakesContent *content, Navigate *navigate,
                                   GetHit *getHit, int strength, const VEC4 *direction,
                                   const VEC4 *impact)
{
    AudioEvent_Create__FffffPC4VEC3Uib(D_L15_00298360.unk_00, D_L15_00298360.unk_04,
        D_L15_00298360.unk_08, D_L15_00298360.unk_0C, &self->pos,
        D_L15_00298360.unk_10, D_L15_00298360.unk_14);
    SetActiveState__12StateMachineP5State(&content->machine, &getHit->base);
    StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
        getHit, navigate, 10.0f, D_L15_002982C0[strength], D_L15_002982D0[strength],
        direction, impact, self, D_L15_002982E0);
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

int HenchbotHighStakes_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    HenchbotHighStakesContent *content = self->content;
    Navigate *navigate = self->navigate;
    StateMachine *machine = &content->machine;
    int result;

    result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        machine, damage, type, strength, direction, impact, source);
    if (IsHandled(result))
        return result;

    content->health -= damage;
    if (machine->current == &content->death)
        return 2;

    if (content->health <= 0.0f) {
        SetActiveState__12StateMachineP5State(machine, &content->death);
        StartLaunch__24HenchbotHighStakes_DeathPC4VEC4T1P4Moby18MobyDamageStrength(
            &content->death, direction, impact, source, strength);
        return 3;
    }

    if (IsTrue(IsStrong(strength) && !(self->flags & 0x1000000)
               && CanActivate__11BasicGetHit(&content->getHitBig))) {
        StartGetHit(self, content, navigate, &content->getHitBig, strength, direction, impact);
    } else if (!(self->flags & 0x1000000) && CanActivate__11BasicGetHit(&content->getHit)) {
        StartGetHit(self, content, navigate, &content->getHit, strength, direction, impact);
    }
    return 2;
}
