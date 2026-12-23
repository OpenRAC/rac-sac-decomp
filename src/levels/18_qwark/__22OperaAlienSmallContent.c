/* __22OperaAlienSmallContent -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the small opera alien's content: builds its state machine and the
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

typedef struct OperaAlienSmallContent {
    int unk_00;                             /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x30];
    StateMachine machine;                   /* 0x038 */
    int unk_4C;                             /* 0x04C */
    State operaEnter;                       /* 0x050 */
    char pad_5C[0x4];
    State operaChase;                       /* 0x060 */
    char pad_6C[0x14];
    State turnAndMelee;                     /* 0x080 */
    char pad_8C[0x8];
    State reallyBasicGetHit;                /* 0x094 */
    char pad_A0[0x8];
    State operaAlienDeath;                  /* 0x0A8 */
    char pad_B4[0x4];
    State operaAlienSmallLaunch;            /* 0x0B8 */
} OperaAlienSmallContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$10OperaEnter[];
extern const char _vt$10OperaChase[];
extern const char _vt$12TurnAndMelee[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$15OperaAlienDeath[];
extern const char _vt$21OperaAlienSmallLaunch[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

OperaAlienSmallContent *__22OperaAlienSmallContent(OperaAlienSmallContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    self->unk_4C = 0;
    InitState(&self->operaEnter, _vt$10OperaEnter);
    InitState(&self->operaChase, _vt$10OperaChase);
    InitState(&self->turnAndMelee, _vt$12TurnAndMelee);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->operaAlienDeath, _vt$15OperaAlienDeath);
    InitState(&self->operaAlienSmallLaunch, _vt$21OperaAlienSmallLaunch);
    return self;
}
