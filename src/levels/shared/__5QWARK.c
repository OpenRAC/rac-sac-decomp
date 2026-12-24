/* __5QWARK -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs Qwark: the common player, his state machine and all of his states.
 * The vtable of each state is first set to that of the base State and then replaced, as
 * the original code does.
 */

typedef struct StateMachine { char pad_00[0x14]; } StateMachine;

/* One behaviour of the player; every kind of state has its own vtable. */
typedef struct State {
    int field_00;                           /* 0x00 */
    int field_04;                           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct WeaponStates { int field_00; } WeaponStates;

typedef struct QWARK {
    char pad_000[0xAB8];                    /* the common player */
    StateMachine states;                    /* 0xAB8 */
    State idle;                             /* 0xACC */
    State moving;                           /* 0xAD8 */
    State fall;                             /* 0xAE4 */
    State fallToDeath;                      /* 0xAF0 */
    State jump;                             /* 0xAFC */
    State postJump;                         /* 0xB08 */
    State getHit;                           /* 0xB14 */
    State death;                            /* 0xB20 */
    State punch;                            /* 0xB2C */
    char pad_B38[0x10];
    State comboPunch1;                      /* 0xB48 */
    char pad_B54[0x10];
    State comboPunch2;                      /* 0xB64 */
    char pad_B70[0x10];
    State strafeBack;                       /* 0xB80 */
    char pad_B8C[0x8];
    State remoteControlled;                 /* 0xB94 */
    State launch;                           /* 0xBA0 */
    int unk_BAC;                            /* 0xBAC */
    unsigned int unk_BB0;                   /* 0xBB0 */
    char pad_BB4[0x10];
    WeaponStates weapon;                    /* 0xBC4 */
} QWARK;

extern const char _vt$5State[];
extern const char _vt$9QwarkIdle[];
extern const char _vt$19QwarkMovingOnGround[];
extern const char _vt$9QwarkFall[];
extern const char _vt$16QwarkFallToDeath[];
extern const char _vt$9QwarkJump[];
extern const char _vt$13QwarkPostJump[];
extern const char _vt$11QwarkGetHit[];
extern const char _vt$10QwarkDeath[];
extern const char _vt$10QwarkPunch[];
extern const char _vt$10ComboPunch[];
extern const char _vt$15QwarkStrafeBack[];
extern const char _vt$21QwarkRemoteControlled[];
extern const char _vt$11QwarkLaunch[];

extern QWARK *__6PLAYER(QWARK *self);
extern StateMachine *__12StateMachine(StateMachine *self);
extern WeaponStates *func_L11_112E78(WeaponStates *self);

static __inline__ void InitState(State *self, const void *vtbl)
{
    self->vtbl = _vt$5State;
    self->field_00 = 0;
    self->field_04 = 0;
    self->vtbl = vtbl;
}

QWARK *__5QWARK(QWARK *self)
{
    __6PLAYER(self);
    __12StateMachine(&self->states);
    InitState(&self->idle, _vt$9QwarkIdle);
    InitState(&self->moving, _vt$19QwarkMovingOnGround);
    InitState(&self->fall, _vt$9QwarkFall);
    InitState(&self->fallToDeath, _vt$16QwarkFallToDeath);
    InitState(&self->jump, _vt$9QwarkJump);
    InitState(&self->postJump, _vt$13QwarkPostJump);
    InitState(&self->getHit, _vt$11QwarkGetHit);
    InitState(&self->death, _vt$10QwarkDeath);
    InitState(&self->punch, _vt$10QwarkPunch);
    InitState(&self->comboPunch1, _vt$10ComboPunch);
    InitState(&self->comboPunch2, _vt$10ComboPunch);
    InitState(&self->strafeBack, _vt$15QwarkStrafeBack);
    InitState(&self->remoteControlled, _vt$21QwarkRemoteControlled);
    InitState(&self->launch, _vt$11QwarkLaunch);
    self->unk_BAC = 0;
    self->unk_BB0 = 0xFFFFFFFF;
    func_L11_112E78(&self->weapon);
    return self;
}
