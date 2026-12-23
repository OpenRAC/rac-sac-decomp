/* __15WaitressContent -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of a waitress: its state machine and the object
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

typedef struct WaitressContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x70];
    StateMachine machine;                   /* 0x078 */
    State idle;                             /* 0x08C */
    char pad_98[0x8];
    State patrol;                           /* 0x0A0 */
    char pad_AC[0x24];
    State refillTray;                       /* 0x0D0 */
    char pad_DC[0x8];
    State surprise;                         /* 0x0E4 */
    char pad_F0[0x8];
    State hysterical;                       /* 0x0F8 */
    char pad_104[0x1C];
    int f120;                               /* 0x120 */
} WaitressContent;

extern const char _vt$5State[];
extern const char _vt$15WaitressContent[];
extern const char _vt$12WaitressIdle[];
extern const char _vt$14WaitressPatrol[];
extern const char _vt$18WaitressRefillTray[];
extern const char _vt$16WaitressSurprise[];
extern const char _vt$18WaitressHysterical[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

WaitressContent *__15WaitressContent(WaitressContent *self)
{
    self->vtbl = _vt$15WaitressContent;
    __12StateMachine(&self->machine);
    InitState(&self->idle, _vt$12WaitressIdle);
    InitState(&self->patrol, _vt$14WaitressPatrol);
    InitState(&self->refillTray, _vt$18WaitressRefillTray);
    InitState(&self->surprise, _vt$16WaitressSurprise);
    InitState(&self->hysterical, _vt$18WaitressHysterical);
    self->f120 = 0;
    return self;
}
