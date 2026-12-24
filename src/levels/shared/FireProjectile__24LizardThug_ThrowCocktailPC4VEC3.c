/* FireProjectile__24LizardThug_ThrowCocktailPC4VEC3 -- 380 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws the molotov from above and in front of the thug at the target, no higher than
 * the thug itself, then puts the shiv back in its hand. One form of the thug throws harder.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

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
    char retreat[4];                /* 0x1E4 */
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

#define STRONG_THUG_ID 0x0E49420F

extern const float MOLOTOV_RELEASE_HEIGHT;
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf(struct Moby *manager, VEC3 *from, VEC3 *to,
    int triggerIndex, struct Trigger *trigger, struct Moby *target, int index, int strong, float speed);

static __inline__ void ShowMolotov(unsigned short *mask, int visible)
{
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, LizardThugMeshGroup_Shiv, !visible);
    MOBY_SetGroupVisibilityMask__FPUsUcb(mask, LizardThugMeshGroup_Molotov, visible);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Advance(VEC3 *v, const VEC4 *direction, float scale)
{
    v->x += direction->x * scale;
    v->y += direction->y * scale;
    v->z += direction->z * scale;
}

void FireProjectile__24LizardThug_ThrowCocktailPC4VEC3(ThrowCocktail *self, const VEC3 *position)
{
    Moby *moby = self->owner->moby;
    ThugParams *params = moby->params;
    VEC3 from;
    VEC3 to;
    int strong;

    AddScaled(&from, &moby->pos, &moby->up, MOLOTOV_RELEASE_HEIGHT);
    Advance(&from, &moby->forward, 2.0f);
    Copy(&to, ENEMYTARGET_GetTargetPos__FUi(0));
    if (to.y > moby->pos.y)
        to.y = moby->pos.y;
    strong = moby->type->forms[moby->form].id == STRONG_THUG_ID;
    ArenaMolotovCocktail_Spawn__FP4MobyP4VEC3T1iP7TriggerT0ibf(params->molotovManager, &from, &to,
        self->triggerIndex, self->trigger.trigger, 0, -1, strong, strong ? 1.75f : 1.0f);
    ShowMolotov(&moby->groupMask, 0);
}
