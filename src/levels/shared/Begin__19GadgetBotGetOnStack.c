/* Begin__19GadgetBotGetOnStack -- 816 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a gadgebot stack: calls up to two other bots to it, sets up the jump of
 * this bot onto them and finds the ceiling above.
 *
 * As in the original code, the last statement keeps only bit 3 of the flags of
 * this bot's grid entry and clears all the others.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct GadgetBotGetOnStack GadgetBotGetOnStack;

/* The entry of a moving object in the world grid. */
typedef struct WorldGridTransientLink {
    char pad_00[0xC];
    short flags;                    /* 0x0C, bit 3: skipped by collision tests */
} WorldGridTransientLink;

typedef struct StateMachine StateMachine;

typedef struct GadgetBotInStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} GadgetBotInStack;

struct StateMachine {
    char pad_00[0xC];
    struct StackJump *transient;    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
};

typedef struct GadgetBotData {
    char pad_00[4];
    WorldGridTransientLink link;    /* 0x04 */
    char pad_12[0x12];
    StateMachine states;            /* 0x24 */
    char pad_38[0x40];
    GadgetBotInStack inStack;       /* 0x78 */
    char pad_80[0x188];
    int padIndex;                   /* 0x208 */
} GadgetBotData;

typedef struct StackPad {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} StackPad;

typedef struct PadOwner {
    char pad_00[0x58];
    StackPad *pads;                 /* 0x58 */
} PadOwner;

typedef struct GadgetBotParams {
    char pad_00[0x34];
    PadOwner *padOwner;             /* 0x34 */
} GadgetBotParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    char pad_44[0x10];
    GadgetBotParams *params;        /* 0x54 */
    GadgetBotData *state;           /* 0x58 */
    char pad_5C[8];
    unsigned char flags;            /* 0x64, bit 0: in use */
    char pad_65[0x1B];
} Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                    /* 0x0C */
    char pad_10[0x2C];
    int numMobys;                   /* 0x3C */
} MobyType;

/* Data of the state while it is active. */
typedef struct StackJump {
    float gravity;                  /* 0x00 */
    float time;                     /* 0x04 */
    float ceiling;                  /* 0x08 */
} StackJump;

struct GadgetBotGetOnStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

typedef struct GadgetBotStack {
    Moby *bots[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char phase;            /* 0x21 */
} GadgetBotStack;

typedef struct CollSurfaceInfo {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
    int kind;                       /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern GadgetBotStack D_L04_003D26B0;
extern const VEC3 G_UpVector;
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);
extern int CanActivate__16GadgetBotInStack(GadgetBotInStack *self);
extern int BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi(GadgetBotGetOnStack *self, Moby *bot, unsigned int spot);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, GadgetBotInStack *state);
extern int MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
    float *outDistance, CollSurfaceInfo *outInfo, const VEC3 *origin, const VEC3 *dir,
    float length, int flags, int arg7, int arg8, unsigned int arg9);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void DisableCollision(WorldGridTransientLink *link)
{
    link->flags |= 8;
}

static __inline__ void EnableCollision(WorldGridTransientLink *link)
{
    link->flags &= ~8;
}

static __inline__ void KeepCollisionFlag(WorldGridTransientLink *link)
{
    link->flags &= 8;
}

static __inline__ StackPad *PadAt(StackPad *pads, int index)
{
    return &pads[index];
}

void Begin__19GadgetBotGetOnStack(GadgetBotGetOnStack *self)
{
    Moby *moby = self->machine->moby;
    StackJump *jump = self->machine->transient;
    GadgetBotParams *params = moby->params;
    GadgetBotData *data = moby->state;
    unsigned int count = 0;
    Moby *bot;
    Moby *end;
    VEC3 origin;
    CollSurfaceInfo info;
    float distance;
    float climb;

    jump->time = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0x14, 0.125f, 0, 1, jump->time);
    Copy(&D_L04_003D26B0.pos, &moby->pos);
    D_L04_003D26B0.phase = 1;

    bot = moby->type->mobys;
    end = bot + moby->type->numMobys;
    for (; bot != end; bot++)
        DisableCollision(&bot->state->link);
    for (bot = moby->type->mobys; bot != end && count < 2; bot++) {
        GadgetBotData *botData = bot->state;

        if ((bot->flags & 1) && CanActivate__16GadgetBotInStack(&botData->inStack)
            && BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi(self, bot, count)) {
            GadgetBotData *joined = bot->state;

            D_L04_003D26B0.bots[count++] = bot;
            SetActiveState__12StateMachineP5State(&joined->states, &joined->inStack);
        }
    }
    for (bot = moby->type->mobys; bot != end; bot++)
        EnableCollision(&bot->state->link);
    D_L04_003D26B0.bots[count] = moby;
    D_L04_003D26B0.count = count + 1;

    climb = count * 0.55f - 2.25f;
    jump->gravity = 2.0f * climb / 0.5625f;
    PadAt(params->padOwner->pads, data->padIndex)->flags |= 4;

    DisableCollision(&data->link);
    distance = 0.0f;
    Copy(&origin, &moby->pos);
    origin.y += 0.55f;
    if (MOBYCOLL_CollideRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3T2fiiiUi(
            &distance, &info, &origin, &G_UpVector, 10.0f, 0x28, 0, 0, 0))
        jump->ceiling = origin.y + distance - 0.55f;
    else
        jump->ceiling = moby->pos.y + 1000.0f;
    KeepCollisionFlag(&data->link);
}
