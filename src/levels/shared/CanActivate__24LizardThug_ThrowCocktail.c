/* CanActivate__24LizardThug_ThrowCocktail -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the throw when the attack itself is ready and a landing trigger is free, except
 * while the thug's homing beacon is in mode 3.
 * As in the original code, the answer is set to 0 first and then overwritten by the test.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Trigger;
struct State;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct StateMachine {
    struct State *first;            /* 0x00 */
} StateMachine;

typedef struct ThugState {
    float health;                   /* 0x00 */
    char pad_04[0xA0];
    struct Moby *beacon;            /* 0xA4 */
    StateMachine machine;           /* 0xA8 */
    char pad_AC[0x138];
    char field_1E4[4];              /* 0x1E4 */
} ThugState;

typedef struct ThugParams {
    char pad_00[0x78];
    struct Moby *molotovManager;    /* 0x78 */
} ThugParams;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    ThugParams *params;             /* 0x54 */
    ThugState *state;               /* 0x58 */
    char pad_5C[0x18];
    unsigned short groupMask;       /* 0x74 */
} Moby;

typedef struct BehaviorOwner {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} BehaviorOwner;

typedef struct ThrowCocktail {
    char pad_00[4];
    BehaviorOwner *owner;           /* 0x04 */
    char pad_08[0x18];
    int triggerIndex;               /* 0x20 */
    TriggerLink trigger;            /* 0x24 */
} ThrowCocktail;

/* The answer to a yes or no question, one byte wide like the C++ bool. */
typedef struct Answer {
    unsigned char value;            /* 0x00 */
} Answer;

extern int CanActivate__19ArenaFireProjectile(ThrowCocktail *self);
extern int ArenaMolotovManager_IsTriggerAvailable__FP4Moby(struct Moby *manager);

static __inline__ int IsInMode(const Moby *moby, int mode)
{
    return moby->mode == mode;
}

static __inline__ int IsTriggerAvailable(struct Moby *manager)
{
    return ArenaMolotovManager_IsTriggerAvailable__FP4Moby(manager) != 0;
}

int CanActivate__24LizardThug_ThrowCocktail(ThrowCocktail *self)
{
    Moby *moby = self->owner->moby;
    ThugState *state = moby->state;
    ThugParams *params = moby->params;
    Answer ready;

    if (state->beacon != 0 && IsInMode(state->beacon, 3))
        return 0;
    ready.value = 0;
    if (CanActivate__19ArenaFireProjectile(self) && params->molotovManager != 0)
        ready.value = IsTriggerAvailable(params->molotovManager);
    return ready.value;
}
