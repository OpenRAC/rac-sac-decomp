/* End__16GadgetBotInStack -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the bot solid again and, when a stack of two is left, ends the chase that the
 * enemy controller has marked for it.
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct MobyForm {
    char pad_00[0xC];
    void *solidMesh;                /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

/* One enemy known to the controller. */
typedef struct ControllerSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} ControllerSlot;

/* The moby of the enemy controller. */
typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerSlot *slots;          /* 0x58 */
} ControllerMoby;

typedef struct GadgetBotParams {
    char pad_00[0x34];
    ControllerMoby *controller;     /* 0x34 */
} GadgetBotParams;

typedef struct GadgetBotState {
    char pad_000[0x10];
    unsigned short attributes;      /* 0x10 */
    char pad_012[0x1F6];
    unsigned int enemyId;           /* 0x208 */
} GadgetBotState;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 fwd;                       /* 0x20 */
    VEC4 pos;                       /* 0x30 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    GadgetBotParams *params;        /* 0x54 */
    GadgetBotState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct BotStack {
    struct Moby *bots[3];           /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char playerOnStack;    /* 0x21 */
} BotStack;

extern BotStack D_L04_003D26B0;
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, unsigned int enemyId);

static __inline__ ControllerSlot *GetSlot(ControllerMoby *controller, unsigned int enemyId)
{
    return &controller->slots[enemyId];
}

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0)
        attributes |= 0x100;
    if (form->blocksCamera != 0)
        attributes |= 0x200;
    if (moby->type->category == 1)
        attributes |= 0x800;
    if (seeThrough)
        attributes |= 0x400;
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

void End__16GadgetBotInStack(State *self)
{
    Moby *moby = self->machine->moby;
    GadgetBotParams *params = moby->params;
    GadgetBotState *state = moby->state;

    state->attributes = GetCollisionAttributes(moby) | 0x1010;
    if (D_L04_003D26B0.count == 2 && D_L04_003D26B0.bots[0] != 0) {
        if (GetSlot(params->controller, state->enemyId)->flags & 1)
            EnemyController_StopChase__FP4MobyUi(params->controller, state->enemyId);
    }
}
