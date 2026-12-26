/* HenchbotCarnival_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes damage off a carnival henchbot and, unless it is dying or its state
 * handled the hit, starts the small or the big hit reaction.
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

typedef struct HenchbotCarnivalContent {
    float health;                     /* +0x000 */
    char pad_004[0x54];
    StateMachine machine;             /* +0x058 */
    char pad_06C[0x94];
    GetHit getHit;                    /* +0x100 */
    GetHit getHitBig;                 /* +0x118 */
    char pad_130[0x58];
    State death;                      /* +0x188 */
} HenchbotCarnivalContent;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                         /* +0x30 */
    char pad_3C[0x18];
    Navigate *navigate;               /* +0x54 */
    HenchbotCarnivalContent *content; /* +0x58 */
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

extern AudioEventConfig D_L10_002AE5C8;
extern float D_L10_002AE568[4];
extern float D_L10_002AE578[4];
extern const char D_L10_002AE590[];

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

/* Plays the hit sound and knocks the henchbot back with the given reaction. */
static __inline__ void StartGetHit(Moby *self, HenchbotCarnivalContent *content, Navigate *navigate,
                                   GetHit *getHit, int strength, const VEC4 *direction,
                                   const VEC4 *impact)
{
    AudioEvent_Create__FffffPC4VEC3Uib(D_L10_002AE5C8.unk_00, D_L10_002AE5C8.unk_04,
        D_L10_002AE5C8.unk_08, D_L10_002AE5C8.unk_0C, &self->pos,
        D_L10_002AE5C8.unk_10, D_L10_002AE5C8.unk_14);
    SetActiveState__12StateMachineP5State(&content->machine, &getHit->base);
    StartKnockback__11BasicGetHitP8NavigatefffPC4VEC4T5P4MobyPC11LaunchAnims(
        getHit, navigate, 10.0f, D_L10_002AE568[strength], D_L10_002AE578[strength],
        direction, impact, self, D_L10_002AE590);
}

static __inline__ State *GetCurrent(StateMachine *self)
{
    return self->current;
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

int HenchbotCarnival_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength,
    const VEC4 *direction, const VEC4 *impact, Moby *source)
{
    HenchbotCarnivalContent *content = self->content;
    Navigate *navigate = self->navigate;
    int result;

    if (GetCurrent(&content->machine) != &content->death) {
        result = HandleDamage__17EnemyStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
            &content->machine, damage, type, strength, direction, impact, source);
        if (IsHandled(result))
            return result;

        content->health -= damage;
        if (IsTrue(IsStrong(strength) && !(self->flags & 0x1000000)
                   && CanActivate__11BasicGetHit(&content->getHitBig))) {
            StartGetHit(self, content, navigate, &content->getHitBig, strength, direction, impact);
        } else if (strength == 1 && !(self->flags & 0x1000000)
                   && CanActivate__11BasicGetHit(&content->getHit)) {
            StartGetHit(self, content, navigate, &content->getHit, strength, direction, impact);
        }
    }
    return 0;
}
