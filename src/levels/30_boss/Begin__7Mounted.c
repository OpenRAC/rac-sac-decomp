/* Begin__7Mounted -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts riding: activates the current suit, plays the mounted animation, flags the
 * rider and takes it out of the list it was linked in.
 */

struct Moby;

typedef struct TransientLink {
    struct TransientLink *next;     /* 0x00 */
    char pad_04[0x10];
    struct TransientLink *previous; /* 0x14 */
} TransientLink;

typedef struct RiderParams {
    char pad_00[0x38];
    struct Moby *controller;        /* 0x38 */
} RiderParams;

typedef struct RiderContent {
    char pad_00[0x7C];
    int animation;                  /* 0x7C */
    char pad_80[8];
    TransientLink link;             /* 0x88 */
} RiderContent;

typedef struct Moby {
    char pad_00[0x54];
    RiderParams *params;            /* 0x54 */
    RiderContent *content;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct MountedData {
    Moby *suit;                     /* 0x00 */
} MountedData;

typedef struct StateMachine {
    char pad_00[0xC];
    MountedData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Mounted {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} Mounted;

extern Moby *FinalBossFightController_GetCurrentSuit__FP4Moby(Moby *controller);
extern void FinalBossFightController_ActivateCurrentSuit__FP4Moby(Moby *controller);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

static __inline__ void Unlink(TransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void Begin__7Mounted(Mounted *self)
{
    Moby *moby = self->machine->moby;
    MountedData *data = self->machine->data;
    RiderParams *params = moby->params;

    data->suit = FinalBossFightController_GetCurrentSuit__FP4Moby(params->controller);
    FinalBossFightController_ActivateCurrentSuit__FP4Moby(params->controller);
    moby->content->animation = 0x79;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x79, 0.125f, 0, 1, 0.0f);
    moby->flags |= 0x400;
    Unlink(&moby->content->link);
}
