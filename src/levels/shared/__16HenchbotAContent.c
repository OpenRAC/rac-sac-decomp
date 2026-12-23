/* __16HenchbotAContent -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in.
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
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

typedef struct HenchbotAContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x18];
    StateMachine machine;                   /* 0x020 */
    State idle;                             /* 0x034 */
    char pad_40[0x4];
    State goToTarget;                       /* 0x044 */
    char pad_50[0x20];
    State attack;                           /* 0x070 */
    char pad_7C[0xC];
    State getHit;                           /* 0x088 */
    char pad_94[0x8];
    State death;                            /* 0x09C */
    char pad_A8[0x4];
    State goToInitPos;                      /* 0x0AC */
    char pad_B8[0x20];
    State reinit;                           /* 0x0D8 */
    State enterJump;                        /* 0x0E4 */
    State enterForward;                     /* 0x0F0 */
    char pad_FC[0x30];
    int field_12C;                          /* 0x12C */
} HenchbotAContent;

extern const char _vt$5State[];
extern const char _vt$12EnemyContent[];
extern const char _vt$9BasicIdle[];
extern const char _vt$14HBA_GoToTarget[];
extern const char _vt$10HBA_Attack[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$16ReallyBasicDeath[];
extern const char _vt$15HBA_GoToInitPos[];
extern const char _vt$10HBA_Reinit[];
extern const char _vt$13HBA_EnterJump[];
extern const char _vt$16HBA_EnterForward[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

HenchbotAContent *__16HenchbotAContent(HenchbotAContent *self)
{
    self->vtbl = _vt$12EnemyContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$9BasicIdle);
    InitState(&self->goToTarget, _vt$14HBA_GoToTarget);
    InitState(&self->attack, _vt$10HBA_Attack);
    InitState(&self->getHit, _vt$17ReallyBasicGetHit);
    InitState(&self->death, _vt$16ReallyBasicDeath);
    InitState(&self->goToInitPos, _vt$15HBA_GoToInitPos);
    InitState(&self->reinit, _vt$10HBA_Reinit);
    InitState(&self->enterJump, _vt$13HBA_EnterJump);
    InitState(&self->enterForward, _vt$16HBA_EnterForward);
    self->field_12C = 0;
    return self;
}
