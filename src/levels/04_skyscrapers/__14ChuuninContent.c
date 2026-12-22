/* __14ChuuninContent -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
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

typedef struct ChuuninContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x18];
    StateMachine machine;                   /* 0x020 */
    State chuuninIdle;                      /* 0x034 */
    char pad_40[0x8];
    State chuuninReposition;                /* 0x048 */
    char pad_54[0x14];
    State basicPlayAnim;                    /* 0x068 */
    char pad_74[0x8];
    State chuuninShoot;                     /* 0x07C */
    char pad_88[0x8];
    State basicTurnToTarget;                /* 0x090 */
    char pad_9C[0x8];
    State chuuninClone;                     /* 0x0A4 */
    char pad_B0[0x10];
    State basicPlayAnim2;                   /* 0x0C0 */
    char pad_CC[0x8];
    State basicGetHit;                      /* 0x0D4 */
    char pad_E0[0xC];
    State chuuninDeath;                     /* 0x0EC */
    char pad_F8[0xC];
    State chuuninFireBreath;                /* 0x104 */
    State chuuninEnter;                     /* 0x110 */
    State chuuninReset;                     /* 0x11C */
    State chuuninStealthAppear;             /* 0x128 */
    char pad_134[0x8];
    State tangleVineTrap;                   /* 0x13C */
    char pad_148[0x8];
    State basicPlayAnim3;                   /* 0x150 */
    char pad_15C[0x8];
    State basicKnockback;                   /* 0x164 */
    char pad_170[0x64];
    int f1D4;                               /* 0x1D4 */
} ChuuninContent;

extern const char _vt$5State[];
extern const char _vt$14ChuuninContent[];
extern const char _vt$11ChuuninIdle[];
extern const char _vt$17ChuuninReposition[];
extern const char _vt$13BasicPlayAnim[];
extern const char _vt$12ChuuninShoot[];
extern const char _vt$17BasicTurnToTarget[];
extern const char _vt$12ChuuninClone[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$12ChuuninDeath[];
extern const char _vt$17ChuuninFireBreath[];
extern const char _vt$12ChuuninEnter[];
extern const char _vt$12ChuuninReset[];
extern const char _vt$20ChuuninStealthAppear[];
extern const char _vt$14TangleVineTrap[];
extern const char _vt$14BasicKnockback[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

ChuuninContent *__14ChuuninContent(ChuuninContent *self)
{
    self->vtbl = _vt$14ChuuninContent;
    __12StateMachine(&self->machine);
    InitState(&self->chuuninIdle, _vt$11ChuuninIdle);
    InitState(&self->chuuninReposition, _vt$17ChuuninReposition);
    InitState(&self->basicPlayAnim, _vt$13BasicPlayAnim);
    InitState(&self->chuuninShoot, _vt$12ChuuninShoot);
    InitState(&self->basicTurnToTarget, _vt$17BasicTurnToTarget);
    InitState(&self->chuuninClone, _vt$12ChuuninClone);
    InitState(&self->basicPlayAnim2, _vt$13BasicPlayAnim);
    InitState(&self->basicGetHit, _vt$11BasicGetHit);
    InitState(&self->chuuninDeath, _vt$12ChuuninDeath);
    InitState(&self->chuuninFireBreath, _vt$17ChuuninFireBreath);
    InitState(&self->chuuninEnter, _vt$12ChuuninEnter);
    InitState(&self->chuuninReset, _vt$12ChuuninReset);
    InitState(&self->chuuninStealthAppear, _vt$20ChuuninStealthAppear);
    InitState(&self->tangleVineTrap, _vt$14TangleVineTrap);
    InitState(&self->basicPlayAnim3, _vt$13BasicPlayAnim);
    InitState(&self->basicKnockback, _vt$14BasicKnockback);
    self->f1D4 = 0;
    return self;
}
