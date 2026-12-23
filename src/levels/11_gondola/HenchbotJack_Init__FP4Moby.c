/* HenchbotJack_Init__FP4Moby -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a henchbot that comes out of a jack-in-the-box: its content, its
 * navigation data and every state of its state machine.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                    /* +0x0C */
    int blocksPlayer;                 /* +0x10 */
    int blocksCamera;                 /* +0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                  /* +0x04 */
    char pad_08[0x43];
    unsigned char category;           /* +0x4B */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                   /* +0x40 */
    unsigned char form;               /* +0x44 */
    char pad_45[0x13];
    struct HenchbotJackContent *content; /* +0x58 */
    char pad_5C[8];
    unsigned int flags;               /* +0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;         /* +0x74 */
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;      /* +0x00 */
    char pad_04[0xA];
    unsigned char kind;                       /* +0x0E */
    unsigned char grid;                       /* +0x0F */
    const Moby *owner;                        /* +0x10 */
    struct WorldGridTransientLink **previous; /* +0x14 */
} WorldGridTransientLink;

typedef struct Navigate {
    char pad_00[8];
    VEC2 target;                      /* +0x08 */
    void *trigger;                    /* +0x10 */
    char pad_14[4];
    Moby *unk_18;                     /* +0x18 */
    char pad_1C[0x18];
} Navigate;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    int unk_08;
} AlertData;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct HenchbotJackContent {
    float health;                     /* +0x000 */
    const void *vtbl;                 /* +0x004 */
    WorldGridTransientLink link;      /* +0x008 */
    Navigate navigate;                /* +0x020 */
    int enemyIndex;                   /* +0x054 */
    Moby *controller;                 /* +0x058 */
    AlertData alertData;              /* +0x05C */
    char pad_068[0x1C];
    float delay;                      /* +0x084 */
    float unk_088;                    /* +0x088 */
    unsigned char unk_08C;            /* +0x08C */
    StateMachine machine;             /* +0x090 */
    State goToTarget;                 /* +0x0A4 */
    char pad_0B0[0x20];
    State stuck;                      /* +0x0D0 */
    char pad_0DC[0x10];
    State launch;                     /* +0x0EC */
    State getHit;                     /* +0x0F8 */
    char pad_104[0xC];
    State death;                      /* +0x110 */
    State melee;                      /* +0x11C */
    char pad_128[0xC];
    State turn;                       /* +0x134 */
    char pad_140[8];
    char transient[4];                /* +0x148 */
} HenchbotJackContent;

typedef struct GoToConfig {
    int unk_00;
    const void *params;               /* +0x04 */
} GoToConfig;

extern int D_L11_0028494C;
extern const char D_L11_002C5798[];
extern void *memset(void *dst, int value, unsigned int size);
extern HenchbotJackContent *__19HenchbotJackContent(HenchbotJackContent *self);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern const GoToConfig *HenchbotShared_GetNavToConfigWalk__Fv(void);
extern const void *HenchbotShared_GetGetHitConfig__Fv(void);
extern const void *HenchbotShared_GetTurnConfig__Fv(void);
extern void Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(State *self, State *next,
    Navigate *navigate, const void *params, unsigned int flags);
extern void Init__11BasicGetHitPC17BasicGetHitConfigP5State(State *self, const void *config,
    State *next);
extern void Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(State *self, const void *config,
    State *next, VEC2 *range);
extern void Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(State *self,
    const void *config, State *next);
extern void HenchBotShared_SetupBangles__FPUs(unsigned short *bangles);

static __inline__ HenchbotJackContent *Construct(HenchbotJackContent *content)
{
    if (content != 0)
        __19HenchbotJackContent(content);
    return content;
}

static __inline__ void InitAlertData(AlertData *data)
{
    data->unk_00 = 0;
    data->unk_04 = 0;
    data->unk_08 = 0;
}

int HenchbotJack_Init__FP4Moby(Moby *self)
{
    HenchbotJackContent *content = Construct(self->content);
    StateMachine *machine = &content->machine;

    content->controller = 0;
    content->enemyIndex = 0xFF;
    InitAlertData(&content->alertData);
    content->unk_08C = 0;
    content->unk_088 = 1.0f;
    memset(&content->navigate, 0, sizeof(content->navigate));
    machine->moby = self;
    content->health = 0.5f;

    Add__12StateMachineP5State(machine, &content->goToTarget);
    Add__12StateMachineP5State(machine, &content->stuck);
    Init__13HenchbotStuckP5StateP8NavigatePC14NavigateParamsUi(&content->stuck,
        &content->goToTarget, &content->navigate,
        HenchbotShared_GetNavToConfigWalk__Fv()->params, 0);
    Add__12StateMachineP5State(machine, &content->getHit);
    Init__11BasicGetHitPC17BasicGetHitConfigP5State(&content->getHit,
        HenchbotShared_GetGetHitConfig__Fv(), &content->turn);
    Add__12StateMachineP5State(machine, &content->death);
    Add__12StateMachineP5State(machine, &content->melee);
    Init__10BasicMeleePC16BasicMeleeConfigP5StateP4VEC2(&content->melee, D_L11_002C5798,
        &content->goToTarget, &content->navigate.target);
    Add__12StateMachineP5State(machine, &content->turn);
    Init__17BasicTurnToTargetPC23BasicTurnToTargetConfigP5State(&content->turn,
        HenchbotShared_GetTurnConfig__Fv(), &content->melee);
    Add__12StateMachineP5State(machine, &content->launch);
    Setup__12StateMachinePvi(machine, content->transient, D_L11_0028494C);

    self->flags |= 0x801000;
    HenchBotShared_SetupBangles__FPUs(&self->drawFlags);
    return 1;
}
