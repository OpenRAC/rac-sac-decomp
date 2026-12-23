/* __30Level05CasinoControllerContent -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of the casino controller: its state machine and the object
 * of every state it can be in.
 *
 * Adapted from rac-sac-decomp src/levels/13_casino/__18CasinoGuardContent.c.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour; every kind of state has its own vtable. */
typedef struct State {
    int f0;                                 /* 0x00 */
    int f4;                                 /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct Level05CasinoControllerContent {
    char pad_00[0x70];
    StateMachine machine;                   /* 0x070 */
    State idle;                             /* 0x084 */
    char pad_90[0x8];
    State patrol;                           /* 0x098 */
    char pad_A4[0x34];
    State getHit;                           /* 0x0D8 */
    char pad_E4[0x8];
    State getHit2;                          /* 0x0EC */
    char pad_F8[0x8];
    State surprise;                         /* 0x100 */
    char pad_10C[0x8];
    State pointGun;                         /* 0x114 */
    int f120;                               /* 0x120 */
    const void *vtbl;                       /* 0x124 */
} Level05CasinoControllerContent;

extern const char _vt$5State[];
extern const char _vt$30Level05CasinoControllerContent[];
extern const char _vt$18BasicActivatedIdle[];
extern const char _vt$15GemGuard_Patrol[];
extern const char _vt$15GemGuard_GetHit[];
extern const char _vt$17GemGuard_Surprise[];
extern const char _vt$17GemGuard_PointGun[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

Level05CasinoControllerContent *__30Level05CasinoControllerContent(Level05CasinoControllerContent *self)
{
    self->vtbl = _vt$30Level05CasinoControllerContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$18BasicActivatedIdle);
    InitState(&self->patrol, _vt$15GemGuard_Patrol);
    InitState(&self->getHit, _vt$15GemGuard_GetHit);
    InitState(&self->getHit2, _vt$15GemGuard_GetHit);
    InitState(&self->surprise, _vt$17GemGuard_Surprise);
    InitState(&self->pointGun, _vt$17GemGuard_PointGun);
    self->f120 = 0;
    return self;
}
