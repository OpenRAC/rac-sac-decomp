/* Update__16GadgetBotOnStackf -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the bots of a complete stack above each other and refreshes the
 * bot's collision attributes.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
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

typedef struct GadgetBotState {
    char pad_000[0x10];
    unsigned short attributes;      /* 0x010 */
    char pad_012[0x1F2];
    int request;                    /* 0x204 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    GadgetBotState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct GadgetBotContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

typedef struct GadgetBotOnStack {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
} GadgetBotOnStack;

/* The gadget bots standing on each other and where they stand. */
typedef struct GadgetBotStackData {
    Moby *moby[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char phase;            /* 0x21 */
} GadgetBotStackData;

extern GadgetBotStackData D_L04_003D26B0;

extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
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

/* Puts a bot of the stack at the stack's position or above it. */
static __inline__ void Place(Moby *moby, const VEC3 *pos)
{
    Copy(&moby->pos, pos);
    MOBY_Moved__FP4Moby(moby);
}

static __inline__ void PlaceAbove(Moby *moby, const VEC3 *pos, float height)
{
    Copy(&moby->pos, pos);
    moby->pos.y += height;
    MOBY_Moved__FP4Moby(moby);
}

void Update__16GadgetBotOnStackf(GadgetBotOnStack *self, float dt)
{
    GadgetBotState *state = self->context->moby->state;

    if (D_L04_003D26B0.phase == 2) {
        state->request = 0;

        Place(D_L04_003D26B0.moby[0], &D_L04_003D26B0.pos);
        PlaceAbove(D_L04_003D26B0.moby[1], &D_L04_003D26B0.pos, 0.55f);
        if (D_L04_003D26B0.count > 2)
            PlaceAbove(D_L04_003D26B0.moby[2], &D_L04_003D26B0.pos, 1.1f);
        state->attributes = GetCollisionAttributes(self->context->moby) | 0x1018;
    }
}
