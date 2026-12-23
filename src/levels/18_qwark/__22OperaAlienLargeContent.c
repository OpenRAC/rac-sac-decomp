/* __22OperaAlienLargeContent -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the large opera alien's content: builds its state machine and the
 * object of every state it can be in.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/func_L16_0BA6C0.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct OperaAlienLargeContent {
    int unk_00;                             /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x30];
    StateMachine machine;                   /* 0x038 */
    int unk_4C;                             /* 0x04C */
    State operaEnter;                       /* 0x050 */
    char pad_5C[0x4];
    State reallyBasicGetHit;                /* 0x060 */
    char pad_6C[0x8];
    State operaAlienDeath;                  /* 0x074 */
    char pad_80[0x4];
    State turnAndMelee;                     /* 0x084 */
    char pad_90[0x8];
    State operaSpew;                        /* 0x098 */
    char pad_A4[0xC];
    State operaReposition;                  /* 0x0B0 */
    char pad_BC[0x18];
    State operaAlienLargeBud;               /* 0x0D4 */
} OperaAlienLargeContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$10OperaEnter[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$15OperaAlienDeath[];
extern const char _vt$12TurnAndMelee[];
extern const char _vt$9OperaSpew[];
extern const char _vt$15OperaReposition[];
extern const char _vt$18OperaAlienLargeBud[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

OperaAlienLargeContent *__22OperaAlienLargeContent(OperaAlienLargeContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    self->unk_4C = 0;
    InitState(&self->operaEnter, _vt$10OperaEnter);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->operaAlienDeath, _vt$15OperaAlienDeath);
    InitState(&self->turnAndMelee, _vt$12TurnAndMelee);
    InitState(&self->operaSpew, _vt$9OperaSpew);
    InitState(&self->operaReposition, _vt$15OperaReposition);
    InitState(&self->operaAlienLargeBud, _vt$18OperaAlienLargeBud);
    return self;
}
