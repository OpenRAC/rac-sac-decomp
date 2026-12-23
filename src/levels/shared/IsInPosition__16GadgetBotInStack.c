/* IsInPosition__16GadgetBotInStack -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the bot stands at its place in the stack.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct GadgetBotInStack GadgetBotInStack;

typedef struct GadgetBotState {
    char pad_00[0x28];
    GadgetBotInStack *inStack;      /* 0x28 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    GadgetBotState *state;          /* 0x58 */
} Moby;

typedef struct InStackData {
    int unk_00;                     /* 0x00 */
    unsigned int level;             /* 0x04 */
} InStackData;

typedef struct GadgetBotContext {
    char pad_00[0xC];
    InStackData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} GadgetBotContext;

struct GadgetBotInStack {
    int unk_00;                     /* 0x00 */
    GadgetBotContext *context;      /* 0x04 */
};

/* The gadget bots standing on each other and where they stand. */
typedef struct GadgetBotStackData {
    Moby *moby[3];                  /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    char pad_18[8];
    unsigned char count;            /* 0x20 */
    unsigned char phase;            /* 0x21 */
} GadgetBotStackData;

extern Moby *D_L04_00289A14;
extern GadgetBotStackData D_L04_003D26B0;

static __inline__ int IsWithin(const VEC3 *a, const VEC3 *b, float radius)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz <= radius * radius;
}

int IsInPosition__16GadgetBotInStack(GadgetBotInStack *self)
{
    Moby *moby = self->context->moby;
    InStackData *data = self->context->data;
    GadgetBotState *state = moby->state;
    VEC3 pos;

    if (moby == D_L04_00289A14)
        return 0;
    if (state->inStack != self)
        return 0;
    if (D_L04_003D26B0.phase == 0)
        return 0;
    if (D_L04_003D26B0.phase == 2)
        return 1;
    pos.x = D_L04_003D26B0.pos.x;
    pos.z = D_L04_003D26B0.pos.z;
    pos.y = D_L04_003D26B0.pos.y + data->level * 0.55f;
    return IsWithin(&moby->pos, &pos, 0.1f);
}
