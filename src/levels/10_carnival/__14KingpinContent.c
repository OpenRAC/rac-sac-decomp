/* __14KingpinContent -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of the kingpin's content: builds its state machine and the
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

typedef struct KingpinContent {
    int unk_00;                             /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    char pad_08[0xE0];
    StateMachine machine;                   /* 0x0E8 */
    int unk_FC;                             /* 0x0FC */
    State idle;                             /* 0x100 */
    State walkPath;                         /* 0x10C */
    State suspicious;                       /* 0x118 */
    State hearNoise;                        /* 0x124 */
    char pad_130[0x4];
    State followJack;                       /* 0x134 */
    State capturedClank;                    /* 0x140 */
} KingpinContent;

extern const char _vt$5State[];
extern const char _vt$14KingpinContent[];
extern const char _vt$17KingpinState_Idle[];
extern const char _vt$21KingpinState_WalkPath[];
extern const char _vt$23KingpinState_Suspicious[];
extern const char _vt$22KingpinState_HearNoise[];
extern const char _vt$23KingpinState_FollowJack[];
extern const char _vt$26KingpinState_CapturedClank[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

KingpinContent *__14KingpinContent(KingpinContent *self)
{
    self->vtbl = _vt$14KingpinContent;
    __12StateMachine(&self->machine);
    self->unk_FC = 0;
    InitState(&self->idle, _vt$17KingpinState_Idle);
    InitState(&self->walkPath, _vt$21KingpinState_WalkPath);
    InitState(&self->suspicious, _vt$23KingpinState_Suspicious);
    InitState(&self->hearNoise, _vt$22KingpinState_HearNoise);
    InitState(&self->followJack, _vt$23KingpinState_FollowJack);
    InitState(&self->capturedClank, _vt$26KingpinState_CapturedClank);
    return self;
}
