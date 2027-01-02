/* CLANK_FirstInit__FP6PLAYER -- 1972 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Sets up the state machines of the Clank player once: adds every body and weapon state to
 * its machine, hands the states their configuration, chains the punches, and works out the
 * cosine and sine of the angle by which the phase of the hand's glow turns.
 */

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    struct PLAYER *owner;             /* 0x10 */
} StateMachine;

typedef struct ConfigState {
    State base;
    const void *config;               /* 0x0C */
} ConfigState;

typedef struct ConfigNextState {
    State base;
    const void *config;               /* 0x0C */
    State *next;                      /* 0x10 */
} ConfigNextState;

typedef struct JumpConfig {
    char pad_00[0x3C];
} JumpConfig;

typedef struct JumpState {
    State base;
    const JumpConfig *config;         /* 0x0C */
    char pad_10[0xC];
} JumpState;

typedef struct GetHit {
    State base;
    char pad_0C[0x2C];
    const void *config;               /* 0x38 */
    State *next;                      /* 0x3C */
} GetHit;

typedef struct Punch {
    State base;
    char pad_0C[0x10];
} Punch;

typedef struct WeaponPunch {
    State base;
    char pad_0C[0x14];
    State *end;                       /* 0x20 */
} WeaponPunch;

typedef struct PLAYER {
    char pad_000[0xAB4];
    StateMachine states;              /* 0xAB4 */
    State state_AC8;                  /* 0xAC8 */
    char pad_AD4[0x4];
    State state_AD8;                  /* 0xAD8 */
    char pad_AE4[0x4];
    State state_AE8;                  /* 0xAE8 */
    State state_AF4;                  /* 0xAF4 */
    char pad_B00[0x4];
    Punch punch1;                     /* 0xB04 */
    Punch punch2;                     /* 0xB20 */
    Punch punch3;                     /* 0xB3C */
    Punch punch4;                     /* 0xB58 */
    State punchLand;                  /* 0xB74 */
    State state_B80;                  /* 0xB80 */
    State idle;                       /* 0xB8C */
    State state_B98;                  /* 0xB98 */
    char pad_BA4[0x4];
    State state_BA8;                  /* 0xBA8 */
    GetHit state_BB4;                 /* 0xBB4 */
    char pad_BF4[0x4];
    State state_BF8;                  /* 0xBF8 */
    State state_C04;                  /* 0xC04 */
    ConfigNextState state_C10;        /* 0xC10 */
    State state_C24;                  /* 0xC24 */
    State state_C30;                  /* 0xC30 */
    State state_C3C;                  /* 0xC3C */
    State state_C48;                  /* 0xC48 */
    State state_C54;                  /* 0xC54 */
    char pad_C60[0x4];
    JumpState jumps[3];               /* 0xC64 */
    State hidden;                     /* 0xCB8 */
    State knucklePunchBody;           /* 0xCC4 */
    State state_CD0;                  /* 0xCD0 */
    State state_CDC;                  /* 0xCDC */
    State state_CE8;                  /* 0xCE8 */
    State state_CF4;                  /* 0xCF4 */
    State state_D00;                  /* 0xD00 */
    char pad_D0C[0x4];
    State state_D10;                  /* 0xD10 */
    State waitForAnim;                /* 0xD1C */
    State state_D28;                  /* 0xD28 */
    char pad_D34[0xC];
    StateMachine weaponStates;        /* 0xD40 */
    State noWeapon;                   /* 0xD54 */
    State state_D60;                  /* 0xD60 */
    ConfigState state_D6C;            /* 0xD6C */
    ConfigState state_D7C;            /* 0xD7C */
    ConfigState state_D8C;            /* 0xD8C */
    ConfigState state_D9C;            /* 0xD9C */
    ConfigState state_DAC;            /* 0xDAC */
    ConfigState state_DBC;            /* 0xDBC */
    ConfigState state_DCC;            /* 0xDCC */
    ConfigState state_DDC;            /* 0xDDC */
    ConfigState state_DEC;            /* 0xDEC */
    ConfigState state_DFC;            /* 0xDFC */
    ConfigState state_E0C;            /* 0xE0C */
    ConfigState state_E1C;            /* 0xE1C */
    ConfigState state_E2C;            /* 0xE2C */
    ConfigState state_E3C;            /* 0xE3C */
    ConfigState state_E4C;            /* 0xE4C */
    ConfigState state_E5C;            /* 0xE5C */
    ConfigState state_E6C;            /* 0xE6C */
    ConfigState state_E7C;            /* 0xE7C */
    ConfigState weaponIdle;           /* 0xE8C */
    WeaponPunch weaponPunch1;         /* 0xE9C */
    WeaponPunch weaponPunch2;         /* 0xEC0 */
    State punchEnd;                   /* 0xEE4 */
    char pad_EF0[0x4];
    ConfigState state_EF4;            /* 0xEF4 */
    ConfigState state_F04;            /* 0xF04 */
    ConfigState state_F14;            /* 0xF14 */
    ConfigState state_F24;            /* 0xF24 */
    ConfigState state_F34;            /* 0xF34 */
    ConfigNextState state_F44;        /* 0xF44 */
    ConfigState state_F58;            /* 0xF58 */
    ConfigState state_F68;            /* 0xF68 */
    ConfigState state_F78;            /* 0xF78 */
} PLAYER;

typedef struct Rotation {
    float cosine;
    float sine;
} Rotation;

extern Rotation D_L01_003B1878;
extern const JumpConfig D_L01_002AB1F0[3];
extern const char D_L01_002AAC90[];
extern const char D_L01_002AACC8[];
extern const char D_L01_002AACD8[];
extern const char D_L01_002AACF0[];
extern const char D_L01_002AAD10[];
extern const char D_L01_002AAD20[];
extern const char D_L01_002AAD28[];
extern const char D_L01_002AAD40[];
extern const char D_L01_002AAD60[];
extern const char D_L01_002AAD70[];
extern const char D_L01_002AAD80[];
extern const char D_L01_002AAD98[];
extern const char D_L01_002AADB8[];
extern const char D_L01_002AADD0[];
extern const char D_L01_002AADE0[];
extern const char D_L01_002AADF8[];
extern const char D_L01_002AAE18[];
extern const char D_L01_002AAE28[];
extern const char D_L01_002AAE40[];
extern const char D_L01_002AAE60[];
extern const char D_L01_002AAE78[];
extern const char D_L01_002AAE98[];
extern const char D_L01_002AAEA8[];
extern const char D_L01_002AAEC0[];
extern const char D_L01_002AAED0[];
extern const char D_L01_002AAEE8[];
extern const char D_L01_002AAF08[];
extern const char D_L01_002AAF18[];
extern const char D_L01_002AAF30[];
extern const char D_L01_002AAF48[];
extern const char D_L01_002AAF60[];
extern const char D_L01_002AAF78[];
extern const char D_L01_002AAFD0[];
extern const char D_L01_002AB058[];
extern const char D_L01_002AB0E0[];
extern const char D_L01_002AB168[];
extern float cosf(float x);
extern float sqrtf(float x);
extern void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern void Init__5PunchPC11PunchConfigP5StateT2(Punch *self, const void *config, State *next, State *end);
extern void Init__11WeaponPunchPC17WeaponPunchConfigP5StateT2(WeaponPunch *self, const void *config, State *next,
    State *end);

static __inline__ void SetOwner(StateMachine *machine, PLAYER *owner)
{
    machine->owner = owner;
}

static __inline__ void InitJump(JumpState *state, const JumpConfig *config)
{
    state->config = config;
}

static __inline__ void InitConfigNext(ConfigNextState *state, const void *config, State *next)
{
    state->config = config;
    state->next = next;
}

static __inline__ void InitGetHit(GetHit *state, const void *config, State *next)
{
    state->config = config;
    state->next = next;
}

static __inline__ void InitConfig(ConfigState *state, const void *config)
{
    state->config = config;
}

static __inline__ void InitWeaponPunch(WeaponPunch *state, const void *config, State *next, State *idle, State *end)
{
    Init__11WeaponPunchPC17WeaponPunchConfigP5StateT2(state, config, next, idle);
    state->end = end;
}

static __inline__ void SetCosine(Rotation *rotation, float cosine)
{
    float rest = 1.0f - cosine * cosine;

    rotation->sine = sqrtf(rest);
    rotation->cosine = cosine;
}

void CLANK_FirstInit__FP6PLAYER(PLAYER *self)
{
    int i;

    SetOwner(&self->states, self);
    Add__12StateMachineP5State(&self->states, &self->waitForAnim);
    Add__12StateMachineP5State(&self->states, &self->state_C10.base);
    Add__12StateMachineP5State(&self->states, &self->hidden);
    Add__12StateMachineP5State(&self->states, &self->knucklePunchBody);
    Add__12StateMachineP5State(&self->states, &self->state_CDC);
    Add__12StateMachineP5State(&self->states, &self->state_CE8);
    Add__12StateMachineP5State(&self->states, &self->state_CD0);
    Add__12StateMachineP5State(&self->states, &self->state_AD8);
    Add__12StateMachineP5State(&self->states, &self->state_AF4);
    Add__12StateMachineP5State(&self->states, &self->state_AE8);
    Add__12StateMachineP5State(&self->states, &self->state_C3C);
    Add__12StateMachineP5State(&self->states, &self->state_C48);
    Add__12StateMachineP5State(&self->states, &self->state_C54);
    Add__12StateMachineP5State(&self->states, &self->state_C24);
    Add__12StateMachineP5State(&self->states, &self->state_C30);
    Add__12StateMachineP5State(&self->states, &self->punch2.base);
    Add__12StateMachineP5State(&self->states, &self->punch3.base);
    Add__12StateMachineP5State(&self->states, &self->punch4.base);
    Add__12StateMachineP5State(&self->states, &self->punchLand);
    Add__12StateMachineP5State(&self->states, &self->state_B80);
    Add__12StateMachineP5State(&self->states, &self->state_BB4.base);
    Add__12StateMachineP5State(&self->states, &self->state_CF4);
    Add__12StateMachineP5State(&self->states, &self->state_BA8);
    Add__12StateMachineP5State(&self->states, &self->state_D28);
    Add__12StateMachineP5State(&self->states, &self->idle);
    Add__12StateMachineP5State(&self->states, &self->state_BF8);
    Add__12StateMachineP5State(&self->states, &self->state_C04);
    Add__12StateMachineP5State(&self->states, &self->punch1.base);
    for (i = 0; i < 3; i++)
        Add__12StateMachineP5State(&self->states, &self->jumps[i].base);
    Add__12StateMachineP5State(&self->states, &self->state_AC8);
    Add__12StateMachineP5State(&self->states, &self->state_B98);
    Add__12StateMachineP5State(&self->states, &self->state_D00);
    Add__12StateMachineP5State(&self->states, &self->state_D10);
    InitConfigNext(&self->state_C10, D_L01_002AAC90, &self->state_BF8);
    Init__5PunchPC11PunchConfigP5StateT2(&self->punch1, D_L01_002AAFD0, &self->punch2.base, &self->idle);
    Init__5PunchPC11PunchConfigP5StateT2(&self->punch2, D_L01_002AB058, &self->punch3.base, &self->idle);
    Init__5PunchPC11PunchConfigP5StateT2(&self->punch3, D_L01_002AB0E0, &self->punch4.base, &self->idle);
    Init__5PunchPC11PunchConfigP5StateT2(&self->punch4, D_L01_002AB168, &self->punchLand, &self->idle);
    InitGetHit(&self->state_BB4, D_L01_002AAF78, &self->state_B98);
    for (i = 0; i < 3; i++)
        InitJump(&self->jumps[i], &D_L01_002AB1F0[i]);
    SetOwner(&self->weaponStates, self);
    Add__12StateMachineP5State(&self->weaponStates, &self->weaponPunch2.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->punchEnd);
    Add__12StateMachineP5State(&self->weaponStates, &self->noWeapon);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_D60);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_D7C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_D6C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_D8C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DAC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DBC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_D9C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DCC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DDC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DFC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_DEC.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E0C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E1C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F34.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F24.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F44.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E3C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E2C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E4C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E6C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E5C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_E7C.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->weaponIdle.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->weaponPunch1.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_EF4.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F04.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F14.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F58.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F68.base);
    Add__12StateMachineP5State(&self->weaponStates, &self->state_F78.base);
    InitConfig(&self->state_D7C, D_L01_002AACC8);
    InitConfig(&self->state_D6C, D_L01_002AACD8);
    InitConfig(&self->state_D8C, D_L01_002AACF0);
    InitConfig(&self->state_DAC, D_L01_002AAD10);
    InitConfig(&self->state_DBC, D_L01_002AAD20);
    InitConfig(&self->state_D9C, D_L01_002AAD28);
    InitConfig(&self->state_DCC, D_L01_002AAD40);
    InitConfig(&self->state_DDC, D_L01_002AAD60);
    InitConfig(&self->state_DFC, D_L01_002AAD70);
    InitConfig(&self->state_DEC, D_L01_002AAD80);
    InitConfig(&self->state_E0C, D_L01_002AAD98);
    InitConfig(&self->state_E1C, D_L01_002AADB8);
    InitConfig(&self->state_F34, D_L01_002AADD0);
    InitConfig(&self->state_F24, D_L01_002AADE0);
    InitConfigNext(&self->state_F44, D_L01_002AADF8, &self->state_F34.base);
    InitConfig(&self->state_E3C, D_L01_002AAE18);
    InitConfig(&self->state_E2C, D_L01_002AAE28);
    InitConfig(&self->state_E4C, D_L01_002AAE40);
    InitConfig(&self->state_F58, D_L01_002AAE60);
    InitConfig(&self->state_F68, D_L01_002AAE78);
    InitConfig(&self->state_F78, D_L01_002AAE98);
    InitConfig(&self->state_E6C, D_L01_002AAEC0);
    InitConfig(&self->state_E5C, D_L01_002AAEA8);
    InitConfig(&self->state_E7C, D_L01_002AAF18);
    InitConfig(&self->weaponIdle, D_L01_002AAF30);
    InitWeaponPunch(&self->weaponPunch1, D_L01_002AAF48, &self->weaponPunch2.base, &self->weaponIdle.base, &self->punchEnd);
    InitWeaponPunch(&self->weaponPunch2, D_L01_002AAF60, &self->weaponPunch1.base, &self->weaponIdle.base, 0);
    InitConfig(&self->state_EF4, D_L01_002AAED0);
    InitConfig(&self->state_F04, D_L01_002AAF08);
    InitConfig(&self->state_F14, D_L01_002AAEE8);
    SetCosine(&D_L01_003B1878, cosf(12.566371f / 25.0f));
}
