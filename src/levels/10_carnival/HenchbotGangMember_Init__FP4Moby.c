/* HenchbotGangMember_Init__FP4Moby -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a gang member up: its two states, its drawing distances and its animation
 * callback, and lets it jump in.
 */

typedef struct State {
    struct State *next;             /* 0x00 */
    struct State *previous;         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    void *owner;                    /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct GangMemberContent {
    char pad_00[4];
    const void *vtbl;               /* 0x04 */
    StateMachine machine;           /* 0x08 */
    State jumpIn;                   /* 0x1C */
    State idle;                     /* 0x28 */
    void *effects;                  /* 0x34 */
    char transient[4];              /* 0x38 */
} GangMemberContent;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);    /* 0xB0 */
} Sub;

typedef struct Moby {
    char pad_00[0x48];
    Sub *sub;                       /* 0x48 */
    char pad_4C[0xC];
    GangMemberContent *content;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;                       /* 0x00 */
} TransientSize;

extern const char _vt$5State[];
extern const char _vt$25HenchbotGangMemberContent[];
extern const char _vt$25HenchbotGangMember_JumpIn[];
extern const char _vt$23HenchbotGangMember_Idle[];
extern TransientSize D_L10_0026DAB4;
extern StateMachine *__12StateMachine(StateMachine *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern void HenchBotShared_SetupBangles__FPUs(unsigned short *bangles);
extern void HenchbotGangMember_PostAnimCallback__FP4Moby(Moby *self);

static __inline__ void ConstructState(State *state)
{
    state->vtbl = _vt$5State;
    state->next = 0;
    state->previous = 0;
}

static __inline__ void ConstructJumpIn(State *state)
{
    ConstructState(state);
    state->vtbl = _vt$25HenchbotGangMember_JumpIn;
}

static __inline__ void ConstructIdle(State *state)
{
    ConstructState(state);
    state->vtbl = _vt$23HenchbotGangMember_Idle;
}

static __inline__ GangMemberContent *ConstructContent(GangMemberContent *content)
{
    if (content != 0) {
        content->vtbl = _vt$25HenchbotGangMemberContent;
        __12StateMachine(&content->machine);
        ConstructJumpIn(&content->jumpIn);
        ConstructIdle(&content->idle);
        content->effects = 0;
    }
    return content;
}

int HenchbotGangMember_Init__FP4Moby(Moby *self)
{
    GangMemberContent *content = self->content;
    StateMachine *machine;

    ConstructContent(content);
    self->unk_78_16 = 2;
    self->flags |= 0x1000;
    self->drawDistance = 30;
    self->updateDistance = 30;
    HenchBotShared_SetupBangles__FPUs(&self->drawFlags);
    self->sub->postAnim = HenchbotGangMember_PostAnimCallback__FP4Moby;

    machine = &content->machine;
    Add__12StateMachineP5State(machine, &content->jumpIn);
    Add__12StateMachineP5State(machine, &content->idle);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L10_0026DAB4.size);
    SetActiveState__12StateMachineP5State(machine, &content->jumpIn);
    content->effects = 0;
    return 1;
}
