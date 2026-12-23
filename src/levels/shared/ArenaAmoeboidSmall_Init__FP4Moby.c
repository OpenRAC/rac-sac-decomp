/* ArenaAmoeboidSmall_Init__FP4Moby -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the small arena amoeboid's content, registers and configures its
 * behaviour states, starts the state machine and drops the moby to the floor.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)();         /* 0xB0 */
} Sub;

typedef struct ApeObj {
    char pad_00[0x118];
    unsigned int unk_118;       /* 0x118 */
} ApeObj;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x8];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[0x4];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;   /* 0x74 */
    char pad_76[0x2];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

typedef struct State {
    char pad_00[0x10];
} State;

typedef struct ArenaIdle {
    State base;                 /* 0x0 */
    const void *config;         /* 0x10 */
} ArenaIdle;

typedef struct ArenaPlayAnim {
    State base;                 /* 0x0 */
    char pad_10[0x4];
} ArenaPlayAnim;

typedef struct ArenaSwarm {
    State base;                 /* 0x0 */
    char pad_10[0x14];
} ArenaSwarm;

typedef struct ArenaMelee {
    State base;                 /* 0x0 */
    char pad_10[0xC];
} ArenaMelee;

typedef struct ArenaGetHit {
    State base;                 /* 0x0 */
    const void *config;         /* 0x10 */
    char pad_14[0x4];
} ArenaGetHit;

typedef struct ArenaEnter {
    State base;                 /* 0x0 */
    char pad_10[0x1C];
} ArenaEnter;

typedef struct ArenaStateMachine {
    char pad_00[0x8C];
} ArenaStateMachine;

typedef struct NavMeshUserData {
    char pad_00[0x3];
    unsigned char unk_03;       /* 0x3 */
    char pad_04[0x4];
    int unk_08;                 /* 0x8 */
} NavMeshUserData;

typedef struct DamageInfo {
    int unk_00;                 /* 0x0 */
    char pad_04[0xA];
    unsigned char unk_0E;       /* 0xE */
    char pad_0F[0x1];
    Moby *moby;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    int unk_18;                 /* 0x18 */
    char pad_1C[0x1C];
} DamageInfo;

typedef struct ArenaAmoeboidSmallContent {
    float health;               /* 0x0 */
    const void *vtable;         /* 0x4 */
    DamageInfo info;            /* 0x8 */
    int unk_40;                 /* 0x40 */
    NavMeshUserData navData;    /* 0x44 */
    ArenaStateMachine machine;  /* 0x50 */
    ArenaPlayAnim playAnim;     /* 0xDC */
    ArenaSwarm swarm;           /* 0xF0 */
    ArenaMelee melee;           /* 0x114 */
    State state_130;            /* 0x130 */
    State state_140;            /* 0x140 */
    ArenaGetHit flinch;         /* 0x150 */
    ArenaGetHit knockback;      /* 0x168 */
    ArenaGetHit death;          /* 0x180 */
    ArenaIdle idle;             /* 0x198 */
    ArenaEnter enter_1AC;       /* 0x1AC */
    ArenaEnter enter_1D8;       /* 0x1D8 */
    ArenaEnter enter_204;       /* 0x204 */
    ArenaEnter enter_230;       /* 0x230 */
    State state_25C;            /* 0x25C */
    ArenaIdle taunt;            /* 0x26C */
    int unk_280;                /* 0x280 */
    int unk_284;                /* 0x284 */
    char owner[1];              /* 0x288 */
} ArenaAmoeboidSmallContent;

extern const char _vt$25ArenaAmoeboidSmallContent[];
extern int G_levelId;
extern const char D_L03_002D4680[];
extern const char D_L03_002D4668[];
extern const char D_L03_002D45E0[];
extern const char D_L03_003D5D90[];
extern const char D_L03_002D4650[];
extern const char D_L03_002D4620[];
extern const char D_L03_002D4638[];
extern const char D_L03_002D46D8[];
extern int D_L03_00294A68;

extern ArenaStateMachine *func_L03_0C1AA8(ArenaStateMachine *self);
extern void ArenaAmoeboidSmall_PostAnimCallback__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern int NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
extern void Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(void *nav, Moby *moby, int type, void *data);
extern void Add__12StateMachineP5State(ArenaStateMachine *self, State *state);
extern void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const void *config, void *nav, State *next, int flag);
extern void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const void *config, int flag);
extern void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const void *config, State *next, int flag);
extern void Init__10ArenaSwarmPC16ArenaSwarmConfigP8NavigateP5Stateb(ArenaSwarm *self, const void *config, void *nav, State *next, int flag);
extern void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self, const void *config, int flag);
extern void Init__17ArenaStateMachineP4Moby(ArenaStateMachine *self, Moby *moby);
extern void Setup__12StateMachinePvi(ArenaStateMachine *self, void *owner, int count);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

static __inline__ ArenaAmoeboidSmallContent *Content_Construct(ArenaAmoeboidSmallContent *self)
{
    if (self != 0) {
        self->vtable = _vt$25ArenaAmoeboidSmallContent;
        func_L03_0C1AA8(&self->machine);
        self->unk_284 = 0;
    }
    return self;
}

static __inline__ void Idle_Init(ArenaIdle *self, const void *config)
{
    self->config = config;
}

static __inline__ void DamageInfo_Init(DamageInfo *self, Moby *moby)
{
    self->unk_0E = 2;
    self->moby = moby;
    self->unk_14 = 0;
}

int ArenaAmoeboidSmall_Init__FP4Moby(Moby *moby)
{
    ArenaAmoeboidSmallContent *content = moby->state;
    void *nav = moby->params;

    Content_Construct(content);
    moby->flags |= 0x41030;
    moby->unk_78_16 = 2;
    moby->sub->postAnim = ArenaAmoeboidSmall_PostAnimCallback__FP4Moby;
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xF1B2B8B2, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &moby->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(nav, moby, 1, &content->navData);

    Add__12StateMachineP5State(&content->machine, &content->enter_1AC.base);
    Add__12StateMachineP5State(&content->machine, &content->enter_1D8.base);
    Add__12StateMachineP5State(&content->machine, &content->state_25C);
    Add__12StateMachineP5State(&content->machine, &content->enter_204.base);
    Add__12StateMachineP5State(&content->machine, &content->enter_230.base);
    Add__12StateMachineP5State(&content->machine, &content->state_130);
    Add__12StateMachineP5State(&content->machine, &content->state_140);
    Add__12StateMachineP5State(&content->machine, &content->flinch.base);
    Add__12StateMachineP5State(&content->machine, &content->knockback.base);
    Add__12StateMachineP5State(&content->machine, &content->death.base);
    Add__12StateMachineP5State(&content->machine, &content->idle.base);
    Add__12StateMachineP5State(&content->machine, &content->taunt.base);
    Add__12StateMachineP5State(&content->machine, &content->melee.base);
    Add__12StateMachineP5State(&content->machine, &content->playAnim.base);
    Add__12StateMachineP5State(&content->machine, &content->swarm.base);

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->enter_1AC, D_L03_002D4680, nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->enter_1D8, D_L03_002D4680, nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->enter_204, D_L03_002D4680, nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->enter_230, D_L03_002D4680, nav, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->playAnim, D_L03_002D4668, 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->melee, D_L03_002D45E0, &content->swarm.base, 1);
    Init__10ArenaSwarmPC16ArenaSwarmConfigP8NavigateP5Stateb(&content->swarm, D_L03_003D5D90, nav, &content->melee.base, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->flinch, D_L03_002D4650, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->knockback, D_L03_002D4620, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->death, D_L03_002D4638, 0);
    Idle_Init(&content->idle, 0);
    Idle_Init(&content->taunt, D_L03_002D46D8);

    Init__17ArenaStateMachineP4Moby(&content->machine, moby);
    Setup__12StateMachinePvi(&content->machine, content->owner, D_L03_00294A68);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);

    DamageInfo_Init(&content->info, moby);
    content->navData.unk_08 = 1;
    content->info.unk_00 = 0;
    content->navData.unk_03 = 0;
    content->unk_284 = 0;
    content->unk_280 = 0;
    content->info.unk_18 = 0;
    content->unk_40 = 0xFF;
    if (moby->object != 0) {
        moby->drawFlags = 0xFFFE;
        moby->object->unk_118 = 0xFFFF0001;
    }
    return 1;
}
