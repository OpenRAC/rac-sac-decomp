/* Activate__14GadgetBotSwingP4Moby -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the swing state the active one, sends the bot towards the swing and
 * remembers the squared distance to it, with a margin of two units.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Navigate Navigate;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct SwingData {
    char pad_00[0x68];
    int unk_68;                     /* 0x68 */
    Moby *swing;                    /* 0x6C */
    char pad_70[0x20];
    float maxDistanceSq;            /* 0x90 */
} SwingData;

typedef struct StateMachine {
    char pad_00[0xC];
    SwingData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotSwing GadgetBotSwing;

typedef struct GadgetBotSwingVtbl {
    char pad_00[0x10];
    short canActivateDelta;         /* 0x10 */
    short canActivateIndex;         /* 0x12 */
    int (*canActivate)(void *self); /* 0x14 */
} GadgetBotSwingVtbl;

struct GadgetBotSwing {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const GadgetBotSwingVtbl *vtbl; /* 0x08 */
};

extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, GadgetBotSwing *state);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);

#define SQUARE(x) ((x) * (x))

static __inline__ float DistanceXZ(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return sqrtf(dx * dx + dz * dz);
}

int Activate__14GadgetBotSwingP4Moby(GadgetBotSwing *self, Moby *swing)
{
    Moby *moby = self->machine->moby;
    Navigate *navigate = moby->navigate;
    SwingData *data;

    if (!self->vtbl->canActivate((char *)self + self->vtbl->canActivateDelta))
        return 0;

    SetActiveState__12StateMachineP5State(self->machine, self);
    data = self->machine->data;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &swing->pos, 0);
    data->swing = swing;
    data->unk_68 = 0;
    data->maxDistanceSq = SQUARE(DistanceXZ(&swing->pos, &moby->pos) + 2.0f);
    return 1;
}
