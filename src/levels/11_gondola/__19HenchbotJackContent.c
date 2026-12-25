/* __19HenchbotJackContent -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the behaviour data of an enemy: its state machine and the object of
 * every state it can be in. As in the retail code, the vtable of each state is written by
 * the base class and then replaced by the one of the derived class.
 *
 * Adapted from rac-sac-decomp src/levels/11_gondola/__22HenchbotGondolaContent.c.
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

typedef struct HenchbotJackContent {
    char pad_00[4];
    const void *vtbl;               /* 0x004 */
    char pad_08[0x88];
    StateMachine machine;           /* 0x090 */
    State goToTarget;               /* 0x0A4 */
    char pad_B0[0x20];
    State stuck;                    /* 0x0D0 */
    char pad_DC[0x10];
    State launch;                   /* 0x0EC */
    State getHit;                   /* 0x0F8 */
    char pad_104[0xC];
    State death;                    /* 0x110 */
    State melee;                    /* 0x11C */
    char pad_128[0xC];
    State turnToTarget;             /* 0x134 */
} HenchbotJackContent;

extern const char _vt$5State[];
extern const char _vt$19HenchbotJackContent[];
extern const char _vt$18HenchbotGoToTarget[];
extern const char _vt$13HenchbotStuck[];
extern const char _vt$14HenchbotLaunch[];
extern const char _vt$11BasicGetHit[];
extern const char _vt$17HenchbotJackDeath[];
extern const char _vt$10BasicMelee[];
extern const char _vt$17BasicTurnToTarget[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

HenchbotJackContent *__19HenchbotJackContent(HenchbotJackContent *self)
{
    self->vtbl = _vt$19HenchbotJackContent;
    __12StateMachine(&self->machine);
    InitState(&self->goToTarget, _vt$18HenchbotGoToTarget);
    InitState(&self->stuck, _vt$13HenchbotStuck);
    InitState(&self->launch, _vt$14HenchbotLaunch);
    InitState(&self->getHit, _vt$11BasicGetHit);
    InitState(&self->death, _vt$17HenchbotJackDeath);
    InitState(&self->melee, _vt$10BasicMelee);
    InitState(&self->turnToTarget, _vt$17BasicTurnToTarget);
    return self;
}
