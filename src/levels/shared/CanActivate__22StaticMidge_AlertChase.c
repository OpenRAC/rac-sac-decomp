/* CanActivate__22StaticMidge_AlertChase -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the midge chase when it is on alert, the common chase allows it and its
 * slot of the enemy controller is in use.
 */

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x00 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct Navigate {
    char pad_00[0x38];
    ControllerMoby *controller;     /* 0x38 */
} Navigate;

typedef struct StaticMidgeVars {
    char pad_00[0x53];
    unsigned char slot;             /* 0x53 */
} StaticMidgeVars;

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    Navigate *params;               /* 0x54 */
    StaticMidgeVars *state;         /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
} Moby;

typedef struct AlertBehavior {
    char pad_00[0x10];
    int mode;                       /* 0x10 */
} AlertBehavior;

typedef struct ChaseData {
    AlertBehavior *behavior;        /* 0x00 */
} ChaseData;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct StaticMidge_AlertChase {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
    char pad_08[0x10];
    ChaseData *chase;               /* 0x18 */
} StaticMidge_AlertChase;

extern int CanActivate__20BasicChaseControlled(StaticMidge_AlertChase *self);

/* Tells whether a slot of the enemy controller is taken. */
static __inline__ int IsSlotUsed(ControllerMoby *controller, unsigned int slot)
{
    AttackSlot *entry = &controller->data->slots[slot];

    return entry->flags & 1;
}

/* A boolean result, kept as the byte it is. */
typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

/* On alert, the common chase decides. */
static __inline__ Bool CanChase(StaticMidge_AlertChase *self)
{
    Bool result;

    result.value = self->chase->behavior->mode == 3 && CanActivate__20BasicChaseControlled(self);
    return result;
}

int CanActivate__22StaticMidge_AlertChase(StaticMidge_AlertChase *self)
{
    Moby *moby = self->context->moby;
    Navigate *navigate = moby->params;
    StaticMidgeVars *vars = moby->state;
    Bool result;

    result.value = 0;
    if (CanChase(self).value && vars->slot != 0xFF && IsSlotUsed(navigate->controller, vars->slot)) {
        result.value = 1;
    }
    return result.value;
}
