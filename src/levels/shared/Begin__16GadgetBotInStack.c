/* Begin__16GadgetBotInStack -- 628 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the bot into the stack: finds its slot, marks it for the enemy controller, and
 * records its direction, its position and its distance from the place it has to take.
 * Adapted from rac-sac-decomp src/levels/03_prison/Arena1CellBridge_Init__FP4Moby.c.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[4];
    State *active;                  /* 0x04 */
    char pad_08[4];
    struct InStackData *data;       /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

struct State {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

/* What the state keeps while it is active. */
typedef struct InStackData {
    float time;                     /* 0x00 */
    unsigned int slot;              /* 0x04 */
    VEC2 direction;                 /* 0x08 */
    float distance;                 /* 0x10 */
    VEC2 start;                     /* 0x14 */
    int field_1C;                   /* 0x1C */
} InStackData;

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
    char pad_00[8];
    int field_08;                   /* 0x08 */
    int field_0C;                   /* 0x0C */
    char pad_10[0xC];
    int field_1C;                   /* 0x1C */
    int field_20;                   /* 0x20 */
    int field_24;                   /* 0x24 */
    char pad_28[0xC];
    ControllerMoby *controller;     /* 0x34 */
} GadgetBotParams;

typedef struct GadgetBotState {
    char pad_000[0x10];
    unsigned short attributes;      /* 0x10 */
    char pad_012[0x1F6];
    unsigned int enemyId;           /* 0x208 */
    char pad_20C[0x18];
    int field_224;                  /* 0x224 */
    int field_228;                  /* 0x228 */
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
extern float sqrtf(float x);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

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

static __inline__ float Distance(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dy * dy + dz * dz);
}

static __inline__ void SetXZ(VEC3 *out, const VEC3 *v)
{
    out->x = v->x;
    out->z = v->z;
}

static __inline__ void CopyXZ(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

void Begin__16GadgetBotInStack(State *self)
{
    Moby *moby = self->machine->moby;
    InStackData *data = self->machine->data;
    GadgetBotParams *params = moby->params;
    GadgetBotState *state = moby->state;
    VEC3 place;
    unsigned int i;

    state->attributes = GetCollisionAttributes(moby) | 0x1018;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0x14, 0.125f, 0, 1, 0.0f);
    data->time = 0.0f;
    data->slot = 3;
    for (i = 0; i < 3; i++) {
        if (D_L04_003D26B0.bots[i] == moby) {
            data->slot = i;
            break;
        }
    }
    GetSlot(params->controller, state->enemyId)->flags |= 4;
    SetXZ(&place, &D_L04_003D26B0.pos);
    place.y = D_L04_003D26B0.pos.y + data->slot * 0.55f;
    CopyXZ(&data->direction, (VEC3 *)&moby->fwd);
    data->distance = Distance((VEC3 *)&moby->pos, &place);
    state->field_228 = 0;
    state->field_224 = 0;
    CopyXZ(&data->start, (VEC3 *)&moby->pos);
    data->field_1C = 0;
    params->field_1C = 0;
    params->field_24 = 0;
    params->field_20 = 0;
    params->field_08 = 0;
    params->field_0C = 0;
}
