/* QWARK_FirstInit__FP6PLAYER -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the two state machines of the player as Qwark: links the punches of the
 * combo, adds every state to its machine, assigns the state settings and looks up
 * the sounds.
 */

typedef struct State {
    struct State *next;                     /* 0x00 */
    struct StateMachine *machine;           /* 0x04 */
    const void *vtbl;                       /* 0x08 */
} State;

typedef struct StateMachine {
    State *first;                           /* 0x00 */
    State *current;                         /* 0x04 */
    State *previous;                        /* 0x08 */
    int unk_0C;                             /* 0x0C */
    struct PLAYER *owner;                   /* 0x10 */
} StateMachine;

typedef struct Punch {
    State base;                             /* 0x00 */
    char pad_0C[0x10];
} Punch;

/* a state with its settings */
typedef struct ConfigState {
    State base;                             /* 0x00 */
    const void *config;                     /* 0x0C */
} ConfigState;

/* a state with its settings that leads to another state */
typedef struct LinkedState {
    State base;                             /* 0x00 */
    const void *config;                     /* 0x0C */
    State *next;                            /* 0x10 */
} LinkedState;

typedef struct PLAYER {
    char pad_000[0xAB8];
    StateMachine states;                    /* 0xAB8 */
    State state_ACC;                        /* 0xACC */
    State state_AD8;                        /* 0xAD8 */
    State state_AE4;                        /* 0xAE4 */
    State state_AF0;                        /* 0xAF0 */
    State state_AFC;                        /* 0xAFC */
    State state_B08;                        /* 0xB08 */
    State state_B14;                        /* 0xB14 */
    State state_B20;                        /* 0xB20 */
    Punch punch1;                           /* 0xB2C */
    Punch punch2;                           /* 0xB48 */
    Punch punch3;                           /* 0xB64 */
    LinkedState state_B80;                  /* 0xB80 */
    State state_B94;                        /* 0xB94 */
    State state_BA0;                        /* 0xBA0 */
    char pad_BAC[0x18];
    State state_BC4;                        /* 0xBC4 */
    State state_BD0;                        /* 0xBD0 */
    ConfigState state_BDC;                  /* 0xBDC */
    ConfigState state_BEC;                  /* 0xBEC */
    ConfigState state_BFC;                  /* 0xBFC */
    LinkedState state_C0C;                  /* 0xC0C */
    ConfigState state_C20;                  /* 0xC20 */
    ConfigState state_C30;                  /* 0xC30 */
    StateMachine upperStates;               /* 0xC40 */
} PLAYER;

struct PunchConfig;
struct SOUND_ASSET_HANDLE;

extern const struct PunchConfig D_L11_002C6CE0;
extern const struct PunchConfig D_L11_002C6D68;
extern const struct PunchConfig D_L11_002C6DF0;
extern const char D_L11_002C6CA8[];
extern const char D_L11_002C6E78[];
extern const char D_L11_002C6E88[];
extern const char D_L11_002C6EA8[];
extern const char D_L11_002C6EB8[];
extern const char D_L11_002C6ED8[];
extern const char D_L11_002C6EF0[];
extern const unsigned int D_L11_002C6F10[];
extern struct SOUND_ASSET_HANDLE D_L11_003CADF0;

extern void Init__5PunchPC11PunchConfigP5StateT2(Punch *self, const struct PunchConfig *config, State *next, State *end);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(struct SOUND_ASSET_HANDLE *h, unsigned int id,
    const unsigned int *list, int count);

static __inline__ void SetOwner(StateMachine *self, PLAYER *owner)
{
    self->owner = owner;
}

static __inline__ void SetConfig(ConfigState *self, const void *config)
{
    self->config = config;
}

static __inline__ void InitLinked(LinkedState *self, const void *config, State *next)
{
    self->config = config;
    self->next = next;
}

void QWARK_FirstInit__FP6PLAYER(PLAYER *player)
{
    SetOwner(&player->states, player);
    Init__5PunchPC11PunchConfigP5StateT2(&player->punch1, &D_L11_002C6CE0, &player->punch2.base, &player->state_ACC);
    Init__5PunchPC11PunchConfigP5StateT2(&player->punch2, &D_L11_002C6D68, &player->punch3.base, &player->state_ACC);
    Init__5PunchPC11PunchConfigP5StateT2(&player->punch3, &D_L11_002C6DF0, 0, &player->state_ACC);
    InitLinked(&player->state_B80, D_L11_002C6CA8, &player->state_AD8);
    Add__12StateMachineP5State(&player->states, &player->state_B08);
    Add__12StateMachineP5State(&player->states, &player->state_B14);
    Add__12StateMachineP5State(&player->states, &player->state_B20);
    Add__12StateMachineP5State(&player->states, &player->state_B80.base);
    Add__12StateMachineP5State(&player->states, &player->state_AF0);
    Add__12StateMachineP5State(&player->states, &player->punch2.base);
    Add__12StateMachineP5State(&player->states, &player->punch3.base);
    Add__12StateMachineP5State(&player->states, &player->state_B94);
    Add__12StateMachineP5State(&player->states, &player->state_BA0);
    Add__12StateMachineP5State(&player->states, &player->state_ACC);
    Add__12StateMachineP5State(&player->states, &player->state_AD8);
    Add__12StateMachineP5State(&player->states, &player->punch1.base);
    Add__12StateMachineP5State(&player->states, &player->state_AFC);
    Add__12StateMachineP5State(&player->states, &player->state_AE4);

    SetOwner(&player->upperStates, player);
    Add__12StateMachineP5State(&player->upperStates, &player->state_BC4);
    Add__12StateMachineP5State(&player->upperStates, &player->state_BD0);
    Add__12StateMachineP5State(&player->upperStates, &player->state_BDC.base);
    Add__12StateMachineP5State(&player->upperStates, &player->state_BEC.base);
    Add__12StateMachineP5State(&player->upperStates, &player->state_BFC.base);
    Add__12StateMachineP5State(&player->upperStates, &player->state_C0C.base);
    Add__12StateMachineP5State(&player->upperStates, &player->state_C20.base);
    Add__12StateMachineP5State(&player->upperStates, &player->state_C30.base);
    SetConfig(&player->state_BDC, D_L11_002C6E78);
    SetConfig(&player->state_BEC, D_L11_002C6E88);
    SetConfig(&player->state_BFC, D_L11_002C6EA8);
    SetConfig(&player->state_C20, D_L11_002C6EB8);
    InitLinked(&player->state_C0C, D_L11_002C6EF0, &player->state_BFC.base);
    SetConfig(&player->state_C30, D_L11_002C6ED8);

    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L11_003CADF0, 0x8D506644, D_L11_002C6F10, 1);
}
