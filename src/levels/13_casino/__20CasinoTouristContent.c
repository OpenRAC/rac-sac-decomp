/* __20CasinoTouristContent -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a casino tourist: the state machine and the
 * object of every state the tourist can be in.
 * The vtable of each state is written twice, first the one of the base class.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

typedef struct State {
    int unk_00;                             /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

/* A state that plays an animation. */
typedef struct PlayAnim {
    State base;                             /* 0x00 */
    const void *config;                     /* 0x0C */
    State *next;                            /* 0x10 */
    State *fallback;                        /* 0x14 */
} PlayAnim;

typedef struct PlayAnimProb {
    PlayAnim anim;                          /* 0x00 */
    float probability;                      /* 0x18 */
} PlayAnimProb;

typedef struct CasinoTouristContent {
    int unk_00;                             /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x58];
    StateMachine machine;                   /* 0x060 */
    PlayAnim playAnim;                      /* 0x074 */
    PlayAnimProb playAnimProb;              /* 0x08C */
    PlayAnim playAnim2;                     /* 0x0A8 */
    PlayAnimProb playAnimProb2;             /* 0x0C0 */
    PlayAnim playCards;                     /* 0x0DC */
    PlayAnim surprise;                      /* 0x0F4 */
    State hysteric;                         /* 0x10C */
    char pad_118[0x18];
    State walkBack;                         /* 0x130 */
    char pad_13C[0x14];
    PlayAnim turn;                          /* 0x150 */
    char pad_168[0x30];
    void *effectMan;                        /* 0x198 */
} CasinoTouristContent;

extern const char _vt$5State[];
extern const char _vt$20CasinoTouristContent[];
extern const char _vt$21CasinoTouristPlayAnim[];
extern const char _vt$25CasinoTouristPlayAnimProb[];
extern const char _vt$22CasinoTouristPlayCards[];
extern const char _vt$21CasinoTouristSurprise[];
extern const char _vt$21CasinoTouristHysteric[];
extern const char _vt$21CasinoTouristWalkBack[];
extern const char _vt$17CasinoTouristTurn[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitBase(State *self)
{
    self->vtbl = _vt$5State;
    self->unk_00 = 0;
}

static __inline__ void InitState(State *self, const void *vtbl)
{
    InitBase(self);
    self->vtbl = vtbl;
    self->machine = 0;
}

static __inline__ void InitPlayAnim(PlayAnim *self)
{
    InitState(&self->base, _vt$21CasinoTouristPlayAnim);
    self->next = 0;
    self->fallback = 0;
}

static __inline__ void InitPlayAnimKind(PlayAnim *self, const void *vtbl)
{
    InitBase(&self->base);
    self->base.vtbl = vtbl;
    self->next = 0;
    self->fallback = 0;
    self->base.machine = 0;
}

static __inline__ void InitPlayAnimProb(PlayAnimProb *self, const void *vtbl)
{
    InitBase(&self->anim.base);
    self->probability = 1.0f;
    self->anim.base.vtbl = vtbl;
    self->anim.next = 0;
    self->anim.fallback = 0;
    self->anim.base.machine = 0;
}

CasinoTouristContent *__20CasinoTouristContent(CasinoTouristContent *self)
{
    self->vtbl = _vt$20CasinoTouristContent;
    __12StateMachine(&self->machine);
    InitPlayAnim(&self->playAnim);
    InitPlayAnimProb(&self->playAnimProb, _vt$25CasinoTouristPlayAnimProb);
    InitPlayAnim(&self->playAnim2);
    InitPlayAnimProb(&self->playAnimProb2, _vt$25CasinoTouristPlayAnimProb);
    InitPlayAnimKind(&self->playCards, _vt$22CasinoTouristPlayCards);
    InitPlayAnimKind(&self->surprise, _vt$21CasinoTouristSurprise);
    InitState(&self->hysteric, _vt$21CasinoTouristHysteric);
    InitState(&self->walkBack, _vt$21CasinoTouristWalkBack);
    InitPlayAnimKind(&self->turn, _vt$17CasinoTouristTurn);
    self->effectMan = 0;
    return self;
}
