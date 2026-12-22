/* __18CasinoGuardContent -- 424 bytes.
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

typedef struct CasinoGuardContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0xDC];
    StateMachine machine;                   /* 0x0E4 */
    State casinoGuardIdle;                  /* 0x0F8 */
    char pad_104[0x8];
    State casinoGuardPatrol;                /* 0x10C */
    char pad_118[0x18];
    State casinoGuardGetHit;                /* 0x130 */
    char pad_13C[0x8];
    State casinoGuardGetHit2;               /* 0x144 */
    char pad_150[0x8];
    State casinoGuardDeath;                 /* 0x158 */
    char pad_164[0x4];
    State casinoGuardTakeDown;              /* 0x168 */
    char pad_174[0x18];
    State casinoGuardTangled;               /* 0x18C */
    char pad_198[0x8];
    State hypnotized;                       /* 0x1A0 */
    char pad_1AC[0xC];
    State casinoGuardSurprise;              /* 0x1B8 */
    char pad_1C4[0x8];
    State casinoGuardPointGun;              /* 0x1CC */
    State casinoGuardGoToPost;              /* 0x1D8 */
    char pad_1E4[0x4];
    State casinoGuardGetClank;              /* 0x1E8 */
    char pad_1F4[0x4];
    State casinoGuardTalk;                  /* 0x1F8 */
    char pad_204[0xC];
    int f210;                               /* 0x210 */
} CasinoGuardContent;

extern const char _vt$5State[];
extern const char _vt$18CasinoGuardContent[];
extern const char _vt$16CasinoGuard_Idle[];
extern const char _vt$18CasinoGuard_Patrol[];
extern const char _vt$18CasinoGuard_GetHit[];
extern const char _vt$17CasinoGuard_Death[];
extern const char _vt$20CasinoGuard_TakeDown[];
extern const char _vt$19CasinoGuard_Tangled[];
extern const char _vt$10Hypnotized[];
extern const char _vt$20CasinoGuard_Surprise[];
extern const char _vt$20CasinoGuard_PointGun[];
extern const char _vt$20CasinoGuard_GoToPost[];
extern const char _vt$20CasinoGuard_GetClank[];
extern const char _vt$16CasinoGuard_Talk[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

CasinoGuardContent *__18CasinoGuardContent(CasinoGuardContent *self)
{
    self->vtbl = _vt$18CasinoGuardContent;
    __12StateMachine(&self->machine);
    InitState(&self->casinoGuardIdle, _vt$16CasinoGuard_Idle);
    InitState(&self->casinoGuardPatrol, _vt$18CasinoGuard_Patrol);
    InitState(&self->casinoGuardGetHit, _vt$18CasinoGuard_GetHit);
    InitState(&self->casinoGuardGetHit2, _vt$18CasinoGuard_GetHit);
    InitState(&self->casinoGuardDeath, _vt$17CasinoGuard_Death);
    InitState(&self->casinoGuardTakeDown, _vt$20CasinoGuard_TakeDown);
    InitState(&self->casinoGuardTangled, _vt$19CasinoGuard_Tangled);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->casinoGuardSurprise, _vt$20CasinoGuard_Surprise);
    InitState(&self->casinoGuardPointGun, _vt$20CasinoGuard_PointGun);
    InitState(&self->casinoGuardGoToPost, _vt$20CasinoGuard_GoToPost);
    InitState(&self->casinoGuardGetClank, _vt$20CasinoGuard_GetClank);
    InitState(&self->casinoGuardTalk, _vt$16CasinoGuard_Talk);
    self->f210 = 0;
    return self;
}
