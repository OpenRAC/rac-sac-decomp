/* __18StaticMidgeContent -- 800 bytes.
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

typedef struct StaticMidgeContent {
    char pad_00[0x4];
    const void *vtbl;                       /* 0x004 */
    char pad_08[0x50];
    StateMachine machine;                   /* 0x058 */
    State staticMidgeStatic;                /* 0x06C */
    char pad_78[0x30];
    State alertIdleBehavior;                /* 0x0A8 */
    char pad_B4[0xC];
    State staticMidgeIdlePersonality;       /* 0x0C0 */
    char pad_CC[0x2C];
    State staticMidgeCelebrate;             /* 0x0F8 */
    char pad_104[0x8];
    State staticMidgeHack;                  /* 0x10C */
    char pad_118[0x10];
    State staticMidgeWander;                /* 0x128 */
    char pad_134[0xC];
    State staticMidgePatrol;                /* 0x140 */
    char pad_14C[0x18];
    State staticMidgeSuspicious;            /* 0x164 */
    char pad_170[0x18];
    State staticMidgeDefensive;             /* 0x188 */
    char pad_194[0x14];
    State staticMidgeStomp;                 /* 0x1A8 */
    char pad_1B4[0x34];
    State staticMidgeAlertChase;            /* 0x1E8 */
    char pad_1F4[0x10];
    State staticMidgeWhistle;               /* 0x204 */
    char pad_210[0xC];
    State staticMidgeFallIntoCombat;        /* 0x21C */
    State reallyBasicGetHit;                /* 0x228 */
    char pad_234[0x8];
    State basicKnockback;                   /* 0x23C */
    char pad_248[0x3C];
    State basicKnockback2;                  /* 0x284 */
    char pad_290[0x3C];
    State staticMidgeKnucklesKnockback;     /* 0x2CC */
    char pad_2D8[0x30];
    State staticMidgeTakeDown;              /* 0x308 */
    char pad_314[0x18];
    State staticMidgeDeath;                 /* 0x32C */
    char pad_338[0x4];
    State staticMidgeRespawn;               /* 0x33C */
    char pad_348[0x4];
    State staticMidgeReturnHome;            /* 0x34C */
    char pad_358[0x4];
    State staticMidgeTangleVineTrap;        /* 0x35C */
    char pad_368[0x8];
    State hypnotized;                       /* 0x370 */
    char pad_37C[0xC];
    State staticMidgeCapturedClank;         /* 0x388 */
    State staticMidgeIntroPath;             /* 0x394 */
    char pad_3A0[0x54];
    int f3F4;                               /* 0x3F4 */
} StaticMidgeContent;

extern const char _vt$5State[];
extern const char _vt$18StaticMidgeContent[];
extern const char _vt$18StaticMidge_Static[];
extern const char _vt$17AlertIdleBehavior[];
extern const char _vt$27StaticMidge_IdlePersonality[];
extern const char _vt$21StaticMidge_Celebrate[];
extern const char _vt$16StaticMidge_Hack[];
extern const char _vt$18StaticMidge_Wander[];
extern const char _vt$18StaticMidge_Patrol[];
extern const char _vt$22StaticMidge_Suspicious[];
extern const char _vt$21StaticMidge_Defensive[];
extern const char _vt$17StaticMidge_Stomp[];
extern const char _vt$22StaticMidge_AlertChase[];
extern const char _vt$19StaticMidge_Whistle[];
extern const char _vt$26StaticMidge_FallIntoCombat[];
extern const char _vt$17ReallyBasicGetHit[];
extern const char _vt$14BasicKnockback[];
extern const char _vt$29StaticMidge_KnucklesKnockback[];
extern const char _vt$20StaticMidge_TakeDown[];
extern const char _vt$17StaticMidge_Death[];
extern const char _vt$19StaticMidge_Respawn[];
extern const char _vt$22StaticMidge_ReturnHome[];
extern const char _vt$26StaticMidge_TangleVineTrap[];
extern const char _vt$10Hypnotized[];
extern const char _vt$25StaticMidge_CapturedClank[];
extern const char _vt$21StaticMidge_IntroPath[];
extern StateMachine *__12StateMachine(StateMachine *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->f0 = 0;
    self->f4 = 0;
    self->vtbl = vtbl;
}

StaticMidgeContent *__18StaticMidgeContent(StaticMidgeContent *self)
{
    self->vtbl = _vt$18StaticMidgeContent;
    __12StateMachine(&self->machine);
    InitState(&self->staticMidgeStatic, _vt$18StaticMidge_Static);
    InitState(&self->alertIdleBehavior, _vt$17AlertIdleBehavior);
    InitState(&self->staticMidgeIdlePersonality, _vt$27StaticMidge_IdlePersonality);
    InitState(&self->staticMidgeCelebrate, _vt$21StaticMidge_Celebrate);
    InitState(&self->staticMidgeHack, _vt$16StaticMidge_Hack);
    InitState(&self->staticMidgeWander, _vt$18StaticMidge_Wander);
    InitState(&self->staticMidgePatrol, _vt$18StaticMidge_Patrol);
    InitState(&self->staticMidgeSuspicious, _vt$22StaticMidge_Suspicious);
    InitState(&self->staticMidgeDefensive, _vt$21StaticMidge_Defensive);
    InitState(&self->staticMidgeStomp, _vt$17StaticMidge_Stomp);
    InitState(&self->staticMidgeAlertChase, _vt$22StaticMidge_AlertChase);
    InitState(&self->staticMidgeWhistle, _vt$19StaticMidge_Whistle);
    InitState(&self->staticMidgeFallIntoCombat, _vt$26StaticMidge_FallIntoCombat);
    InitState(&self->reallyBasicGetHit, _vt$17ReallyBasicGetHit);
    InitState(&self->basicKnockback, _vt$14BasicKnockback);
    InitState(&self->basicKnockback2, _vt$14BasicKnockback);
    InitState(&self->staticMidgeKnucklesKnockback, _vt$29StaticMidge_KnucklesKnockback);
    InitState(&self->staticMidgeTakeDown, _vt$20StaticMidge_TakeDown);
    InitState(&self->staticMidgeDeath, _vt$17StaticMidge_Death);
    InitState(&self->staticMidgeRespawn, _vt$19StaticMidge_Respawn);
    InitState(&self->staticMidgeReturnHome, _vt$22StaticMidge_ReturnHome);
    InitState(&self->staticMidgeTangleVineTrap, _vt$26StaticMidge_TangleVineTrap);
    InitState(&self->hypnotized, _vt$10Hypnotized);
    InitState(&self->staticMidgeCapturedClank, _vt$25StaticMidge_CapturedClank);
    InitState(&self->staticMidgeIntroPath, _vt$21StaticMidge_IntroPath);
    self->f3F4 = 0;
    return self;
}
