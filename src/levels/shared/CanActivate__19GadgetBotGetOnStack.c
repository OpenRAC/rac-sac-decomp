/* CanActivate__19GadgetBotGetOnStack -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether at least one other gadgebot can take part in a new stack. The
 * bots do not block each other while the paths to the stack are checked.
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

typedef struct GadgetBotData {
    char pad_00[4];
    WorldGridTransientLink link;    /* 0x04 */
    char pad_12[0x66];
    GadgetBotInStack inStack;       /* 0x78 */
} GadgetBotData;

typedef struct Moby {
    char pad_00[0x40];
    struct MobyType *type;          /* 0x40 */
    char pad_44[0x14];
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

struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
};

struct GadgetBotGetOnStack {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
};

extern unsigned char D_L04_003D26D1;
extern int G_levelId;
extern int CanActivate__16GadgetBotInStack(GadgetBotInStack *self);
extern int BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi(GadgetBotGetOnStack *self, Moby *bot, unsigned int spot);

static __inline__ void DisableCollision(WorldGridTransientLink *link)
{
    link->flags |= 8;
}

static __inline__ void EnableCollision(WorldGridTransientLink *link)
{
    link->flags &= ~8;
}

int CanActivate__19GadgetBotGetOnStack(GadgetBotGetOnStack *self)
{
    Moby *moby = self->machine->moby;
    Moby *bot;
    Moby *end;
    unsigned int count;

    if (D_L04_003D26D1 != 0 || G_levelId == 15)
        return 0;

    bot = moby->type->mobys;
    end = bot + moby->type->numMobys;
    count = 0;
    for (; bot != end; bot++)
        DisableCollision(&bot->state->link);
    for (bot = moby->type->mobys; bot != end && count < 2; bot++) {
        GadgetBotData *data = bot->state;

        if ((bot->flags & 1) && CanActivate__16GadgetBotInStack(&data->inStack)
            && BotCanGetToSpot__19GadgetBotGetOnStackP4MobyUi(self, bot, count))
            count++;
    }
    for (bot = moby->type->mobys; bot != end; bot++)
        EnableCollision(&bot->state->link);
    if (count != 0)
        return 1;
    return 0;
}
