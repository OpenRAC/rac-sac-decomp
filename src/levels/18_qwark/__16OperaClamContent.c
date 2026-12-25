/* __16OperaClamContent -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a clam: its state machine, its empty effect list
 * and the object of every state it can be in. The method table of each state is
 * written twice: first the one of the base class, then its own.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of an enemy; every kind of state has its own vtable. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct ClamContent {
    char pad_00[0x4];
    const void *vtbl;               /* 0x04 */
    char pad_08[0x30];
    StateMachine machine;           /* 0x38 */
    void *effects;                  /* 0x4C */
    State enter;                    /* 0x50 */
    char pad_5C[0x4];
    State chase;                    /* 0x60 */
    char pad_6C[0x14];
    State melee;                    /* 0x80 */
    char pad_8C[0x8];
    State getHit;                   /* 0x94 */
    char pad_A0[0x8];
    State death;                    /* 0xA8 */
} ClamContent;

extern const char _vt$12EnemyContent[];
extern const char _vt$5State[];
extern const char _vt$10OperaEnter[];
extern const char _vt$10OperaChase[];
extern const char _vt$12TurnAndMelee[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$10OperaDeath[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

ClamContent *__16OperaClamContent(ClamContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    self->effects = 0;
    InitState(&self->enter, _vt$10OperaEnter);
    InitState(&self->chase, _vt$10OperaChase);
    InitState(&self->melee, _vt$12TurnAndMelee);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->death, _vt$10OperaDeath);
    return self;
}
