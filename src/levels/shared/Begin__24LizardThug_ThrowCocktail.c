/* Begin__24LizardThug_ThrowCocktail -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the throw when a landing trigger is free: swaps the shiv for the molotov and
 * reserves the trigger. Without one the thug goes to another state instead.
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

extern const unsigned char LizardThugMeshGroup_Shiv;
extern const unsigned char LizardThugMeshGroup_Molotov;
extern void MOBY_SetGroupVisibilityMask__FPUsUcb(unsigned short *mask, unsigned char group, int visible);

extern int ArenaMolotovManager_IsTriggerAvailable__FP4Moby(struct Moby *manager);
extern void ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink(struct Moby *manager, int *index, TriggerLink *trigger);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, struct State *state);
extern void Begin__19ArenaFireProjectile(ThrowCocktail *self);

static __inline__ void ShowMolotov(unsigned short *mask, int visible)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, LizardThugMeshGroup_Shiv, !visible);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, LizardThugMeshGroup_Molotov, visible);
}

void Begin__24LizardThug_ThrowCocktail(ThrowCocktail *self)
{
    Moby *moby = self->owner->moby;
    ThugParams *params = moby->params;

    if (!ArenaMolotovManager_IsTriggerAvailable__FP4Moby(params->molotovManager)) {
        SetActiveState__12StateMachineP5State(&moby->state->machine, (struct State *)moby->state->field_1E4);
        return;
    }
    ShowMolotov(&moby->groupMask, 1);
    ArenaMolotovManager_FindAvailableTrigger__FP4MobyPiP11TriggerLink(params->molotovManager, &self->triggerIndex, &self->trigger);
    Begin__19ArenaFireProjectile(self);
}
