/* __5CLANK -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the player object of Clank: the base player, its state machine and the
 * object of every state it can be in.
 */

typedef struct StateMachine {
    char data[0x14];
} StateMachine;

/* One behaviour of the player; every kind of state has its own vtable. */
typedef struct State {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    const void *vtable;                     /* 0x08 */
} State;

typedef struct StealthTakeDown {
    State base;                             /* 0x00 */
    char pad_0C[0x10];
} StealthTakeDown;

typedef struct ScaledValue {
    int unk_00;                             /* 0x0 */
    int unk_04;                             /* 0x4 */
    int unk_08;                             /* 0x8 */
    float scale;                            /* 0xC */
} ScaledValue;

typedef struct CLANK {
    char player[0xAB4];                     /* 0x000 */
    StateMachine states;                    /* 0xAB4 */
    State jump;                             /* 0xAC8 */
    char pad_AD4[0x4];
    State doubleJump;                       /* 0xAD8 */
    char pad_AE4[0x4];
    State postJump;                         /* 0xAE8 */
    State glide;                            /* 0xAF4 */
    char pad_B00[0x4];
    State punch;                            /* 0xB04 */
    char pad_B10[0x10];
    State comboPunch;                       /* 0xB20 */
    char pad_B2C[0x10];
    State comboPunch2;                      /* 0xB3C */
    char pad_B48[0x10];
    State superKick;                        /* 0xB58 */
    char pad_B64[0x10];
    State superKickBlast;                   /* 0xB74 */
    State superKickFall;                    /* 0xB80 */
    State idle;                             /* 0xB8C */
    State fall;                             /* 0xB98 */
    char pad_BA4[0x4];
    State fallToDeath;                      /* 0xBA8 */
    State ledgeGrab;                        /* 0xBB4 */
    char pad_BC0[0x38];
    State movingOnGround;                   /* 0xBF8 */
    State firstPerson;                      /* 0xC04 */
    State strafeBack;                       /* 0xC10 */
    char pad_C1C[0x8];
    State getHit;                           /* 0xC24 */
    State getHitAir;                        /* 0xC30 */
    State death;                            /* 0xC3C */
    State missionFail;                      /* 0xC48 */
    State missionFailFall;                  /* 0xC54 */
    char pad_C60[0x4];
    StealthTakeDown stealth[3];             /* 0xC64 */
    State remoteControlled;                 /* 0xCB8 */
    State knucklePunch;                     /* 0xCC4 */
    State aerialAttack;                     /* 0xCD0 */
    State disguise;                         /* 0xCDC */
    State activateDisguise;                 /* 0xCE8 */
    State launch;                           /* 0xCF4 */
    State drown;                            /* 0xD00 */
    char pad_D0C[0x4];
    State bounce;                           /* 0xD10 */
    State port;                             /* 0xD1C */
    State noWalkFall;                       /* 0xD28 */
    char pad_D34[0xC];
    char unk_D40[0x3EC];                    /* 0xD40 */
    ScaledValue unk_112C;                   /* 0x112C */
} CLANK;

extern const char _vt$5State[];
extern const char _vt$9ClankJump[];
extern const char _vt$10DoubleJump[];
extern const char _vt$8PostJump[];
extern const char _vt$5Glide[];
extern const char _vt$10ClankPunch[];
extern const char _vt$15ClankComboPunch[];
extern const char _vt$14ClankSuperKick[];
extern const char _vt$19ClankSuperKickBlast[];
extern const char _vt$18ClankSuperKickFall[];
extern const char _vt$4Idle[];
extern const char _vt$4Fall[];
extern const char _vt$11FallToDeath[];
extern const char _vt$9LedgeGrab[];
extern const char _vt$14MovingOnGround[];
extern const char _vt$11FirstPerson[];
extern const char _vt$15ClankStrafeBack[];
extern const char _vt$6GetHit[];
extern const char _vt$9GetHitAir[];
extern const char _vt$5Death[];
extern const char _vt$11MissionFail[];
extern const char _vt$15MissionFailFall[];
extern const char _vt$15StealthTakeDown[];
extern const char _vt$16RemoteControlled[];
extern const char _vt$23KnucklePunchBodyControl[];
extern const char _vt$17ClankAerialAttack[];
extern const char _vt$8Disguise[];
extern const char _vt$20ActivateHoloDisguise[];
extern const char _vt$11ClankLaunch[];
extern const char _vt$10ClankDrown[];
extern const char _vt$11ClankBounce[];
extern const char _vt$9ClankPort[];
extern const char _vt$10NoWalkFall[];

extern void *__6PLAYER(void *self);
extern StateMachine *__12StateMachine(StateMachine *self);
extern void *func_L01_0C8C90(void *self);

static __inline__ void InitState(State *self, const void *vtable)
{
    self->vtable = _vt$5State;
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->vtable = vtable;
}

static __inline__ void InitStealthTakeDowns(StealthTakeDown *state, int count)
{
    int left = count - 1;

    while (left != -1) {
        InitState(&state->base, _vt$15StealthTakeDown);
        state++;
        left--;
    }
}

static __inline__ void InitScaledValue(ScaledValue *self)
{
    self->unk_00 = 0;
    self->unk_04 = 0;
    self->unk_08 = 0;
    self->scale = 1.0f;
}

CLANK *__5CLANK(CLANK *self)
{
    __6PLAYER(self);
    __12StateMachine(&self->states);
    InitState(&self->jump, _vt$9ClankJump);
    InitState(&self->doubleJump, _vt$10DoubleJump);
    InitState(&self->postJump, _vt$8PostJump);
    InitState(&self->glide, _vt$5Glide);
    InitState(&self->punch, _vt$10ClankPunch);
    InitState(&self->comboPunch, _vt$15ClankComboPunch);
    InitState(&self->comboPunch2, _vt$15ClankComboPunch);
    InitState(&self->superKick, _vt$14ClankSuperKick);
    InitState(&self->superKickBlast, _vt$19ClankSuperKickBlast);
    InitState(&self->superKickFall, _vt$18ClankSuperKickFall);
    InitState(&self->idle, _vt$4Idle);
    InitState(&self->fall, _vt$4Fall);
    InitState(&self->fallToDeath, _vt$11FallToDeath);
    InitState(&self->ledgeGrab, _vt$9LedgeGrab);
    InitState(&self->movingOnGround, _vt$14MovingOnGround);
    InitState(&self->firstPerson, _vt$11FirstPerson);
    InitState(&self->strafeBack, _vt$15ClankStrafeBack);
    InitState(&self->getHit, _vt$6GetHit);
    InitState(&self->getHitAir, _vt$9GetHitAir);
    InitState(&self->death, _vt$5Death);
    InitState(&self->missionFail, _vt$11MissionFail);
    InitState(&self->missionFailFall, _vt$15MissionFailFall);
    InitStealthTakeDowns(self->stealth, 3);
    InitState(&self->remoteControlled, _vt$16RemoteControlled);
    InitState(&self->knucklePunch, _vt$23KnucklePunchBodyControl);
    InitState(&self->aerialAttack, _vt$17ClankAerialAttack);
    InitState(&self->disguise, _vt$8Disguise);
    InitState(&self->activateDisguise, _vt$20ActivateHoloDisguise);
    InitState(&self->launch, _vt$11ClankLaunch);
    InitState(&self->drown, _vt$10ClankDrown);
    InitState(&self->bounce, _vt$11ClankBounce);
    InitState(&self->port, _vt$9ClankPort);
    InitState(&self->noWalkFall, _vt$10NoWalkFall);
    func_L01_0C8C90(self->unk_D40);
    InitScaledValue(&self->unk_112C);
    return self;
}
