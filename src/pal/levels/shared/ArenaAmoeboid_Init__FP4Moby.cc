/* ArenaAmoeboid_Init__FP4Moby -- 1984 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Prepares an arena amoeboid. The size follows from the kind of moby (large, medium or small) and
 * selects the health, the parts shown and the settings of some behaviours. The throw is always
 * there; the spew and the bud are added only to the large and the medium one, when the placement
 * asks for them, and the path only when the placement has one. Always returns 1.
 * As in the retail code, one field of the content (unk_3D8) is cleared twice, by the construction
 * and again at the end.
 */

/* Construction at a given place. */
inline void *operator new(unsigned int, void *place) throw()
{
    return place;
}

struct VEC4 {
    float x, y, z, w;
};

struct VEC3 {
    float x, y, z;
};

struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *moby);        /* 0xB0 */
};

struct MobyType {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
};

struct MobyTypes {
    int unk_00;
    MobyType *entries;          /* 0x04 */
};

/* The settings of the placement. */
struct Placement {
    char pad_00[0x34];
    float throwDelay[2];        /* 0x34 */
    float throwRange[2];        /* 0x3C */
    float throwAttack[2];       /* 0x44 */
    unsigned char spews;        /* 0x4C */
    unsigned char buds;         /* 0x4D */
    char pad_4E[0x2];
    unsigned char spewFlag;     /* 0x50 */
    char pad_51[0x3];
    float spewDelay[2];         /* 0x54 */
    float spewAttack[2];        /* 0x5C */
    unsigned char budFlag;      /* 0x64 */
    char pad_65[0x3];
    float budDelay[2];          /* 0x68 */
    float budAttack[2];         /* 0x70 */
    unsigned char hasPath;      /* 0x78 */
    unsigned char pathKind;     /* 0x79 */
};

struct ApeObj {
    char pad_00[0x118];
    unsigned int unk_118;       /* 0x118 */
};

struct Moby {
    char pad_00[0x30];
    VEC4 pos;                   /* 0x30 */
    struct MobyTypes *types;    /* 0x40 */
    unsigned char type;         /* 0x44 */
    char pad_45[0x3];
    Sub *sub;                   /* 0x48 */
    ApeObj *object;             /* 0x4C */
    char pad_50[0x4];
    Placement *params;          /* 0x54 */
    void *state;                /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xC];
    unsigned short drawFlags;   /* 0x74 */
    char pad_76[0x2];
    unsigned int unk_78_0 : 16; /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

struct State {
    char pad_00[0x10];
};

struct ArenaIdle {
    State base;                 /* 0x0 */
    const void *config;         /* 0x10 */
};

struct ArenaPlayAnim {
    State base;                 /* 0x0 */
    char pad_10[0x4];
};

struct ArenaFireProjectile {
    State base;                 /* 0x0 */
    char pad_10[0x10];
};

struct ArenaThrow {
    ArenaFireProjectile base;   /* 0x0 */
    char pad_20[0xC];
};

struct ArenaMoveAndFight {
    State base;                 /* 0x0 */
    char pad_10[0x74];
};

struct ArenaPursue {
    State base;                 /* 0x0 */
    char pad_10[0x8];
};

struct ArenaPathFollow {
    State base;                 /* 0x0 */
    char pad_10[0x14];
};

/* What one projectile behaviour is allowed to do. */
struct FireLimits {
    int unk_00;                 /* 0x0 */
    float minDelay;             /* 0x4 */
    float maxDelay;             /* 0x8 */
    float minRange;             /* 0xC */
    float maxRange;             /* 0x10 */
    unsigned char unk_14;       /* 0x14 */
    unsigned char unk_15;       /* 0x15 */
    unsigned char unk_16;       /* 0x16 */
    unsigned char unk_17;       /* 0x17 */
    int unk_18;                 /* 0x18 */
};

struct ArenaMelee {
    State base;                 /* 0x0 */
    char pad_10[0xC];
};

struct ArenaGetHit {
    State base;                 /* 0x0 */
    const void *config;         /* 0x10 */
    char pad_14[0x4];
};

struct ArenaEnter {
    State base;                 /* 0x0 */
    char pad_10[0x1C];
};

struct ArenaStateMachine {
    char pad_00[0x8C];
};

struct NavMeshUserData {
    int unk_00;
};

struct DamageInfo {
    int unk_00;                 /* 0x0 */
    char pad_04[0xA];
    unsigned char unk_0E;       /* 0xE */
    char pad_0F[0x1];
    Moby *moby;                 /* 0x10 */
    int unk_14;                 /* 0x14 */
    int unk_18;                 /* 0x18 */
    char pad_1C[0x1C];
};

struct ArenaAmoeboidStates;
extern "C" ArenaAmoeboidStates *func_L03_0BE980(ArenaAmoeboidStates *self);

/* The state machine and every behaviour it can be in. */
struct ArenaAmoeboidStates {
    ArenaAmoeboidStates() { func_L03_0BE980(this); }

    ArenaStateMachine machine;  /* 0x0 */
    ArenaPlayAnim roar;         /* 0x8C */
    ArenaPlayAnim taunt;        /* 0xA0 */
    ArenaMelee melee;           /* 0xB4 */
    ArenaThrow throwing;        /* 0xD0 */
    ArenaFireProjectile spew;   /* 0xFC */
    ArenaFireProjectile bud;    /* 0x11C */
    ArenaMoveAndFight fight;    /* 0x13C */
    ArenaPursue pursue;         /* 0x1C0 */
    ArenaPursue retreat;        /* 0x1D8 */
    ArenaGetHit flinch;         /* 0x1F0 */
    ArenaGetHit knockback;      /* 0x208 */
    ArenaGetHit death;          /* 0x220 */
    ArenaIdle idle;             /* 0x238 */
    ArenaPathFollow path;       /* 0x24C */
    ArenaEnter enter_270;       /* 0x270 */
    ArenaEnter enter_29C;       /* 0x29C */
    ArenaEnter enter_2C8;       /* 0x2C8 */
    ArenaEnter enter_2F4;       /* 0x2F4 */
    ArenaIdle porked;           /* 0x320 */
};

class MobyStateMachine;

/* What the content of every enemy begins with. */
class EnemyContent {
public:
    EnemyContent() {}
    virtual MobyStateMachine *GetEnemyStateMachine();
    virtual void SetCollisionFilter(int keep, int add);
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);

    float health;               /* 0x0 */
};

/* The content of an enemy of the arena. */
class ArenaEnemyContent : public EnemyContent {
public:
    ArenaEnemyContent() {}
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();
    virtual unsigned char IsSwarmer();
};

class ArenaAmoeboidContent : public ArenaEnemyContent {
public:
    ArenaAmoeboidContent() { unk_3D8 = 0; }
    virtual unsigned int KickoffMoby(Moby *moby, Moby *source, Moby *target, void *data);
    virtual ArenaStateMachine *GetArenaStateMachine();
    unsigned char IsBig() const { return size == 1 || size == 2; }

    DamageInfo info;            /* 0x8 */
    int unk_40;                 /* 0x40 */
    NavMeshUserData navData;    /* 0x44 */
    FireLimits throwLimits;     /* 0x48 */
    FireLimits spewLimits;      /* 0x64 */
    FireLimits budLimits;       /* 0x80 */
    int unk_9C;                 /* 0x9C */
    int size;                   /* 0xA0 */
    ArenaAmoeboidStates states; /* 0xA4 */
    int unk_3D8;                /* 0x3D8 */
    VEC3 home;                  /* 0x3DC */
    int unk_3E8;                /* 0x3E8 */
    int unk_3EC;                /* 0x3EC */
    char owner[1];              /* 0x3F0 */
};

struct ArenaPathFollowConfig { char bytes[0x20]; };
struct ArenaEnterConfig { char bytes[0x18]; };
struct ArenaMeleeConfig { char bytes[0x3C]; };
struct ArenaPursueConfig { char bytes[0x18]; };
struct ArenaRetreatConfig { char bytes[0x14]; };
struct ArenaGetHitConfig { char bytes[0x14]; };
struct ArenaMoveAndFightConfig { char bytes[0x20]; };

extern "C" {
extern int G_levelId;
extern const ArenaPathFollowConfig D_L03_002D44E0[];
extern const ArenaPathFollowConfig D_L03_002D44A0[];
extern const ArenaEnterConfig D_L03_002D4458[];
extern const char D_L03_002D4310[];
extern const char D_L03_003D5BC0[];
extern const ArenaMeleeConfig D_L03_003D5BF0[];
extern const ArenaPursueConfig D_L03_003D5CA8[];
extern const ArenaRetreatConfig D_L03_003D5CF0[];
extern const char D_L03_003D5BA8[];
extern const ArenaGetHitConfig D_L03_003D5B28[];
extern const ArenaGetHitConfig D_L03_003D5B68[];
extern const char D_L03_002D4558[];
extern const ArenaMoveAndFightConfig D_L03_003D5D30[];
extern const char D_L03_002D4328[];
extern const char D_L03_002D4360[];
extern const char D_L03_002D4398[];
extern const char D_L03_002D43D0[];
extern int D_L03_00294A64;

void ArenaAmoeboid_PostAnimCallback__FP4Moby(Moby *moby);
void ArenaAmoeboid_SetupBangles__FPUs13AmoeboidSizes(unsigned short *bangles, int size);
void Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(ArenaPathFollow *self, const ArenaPathFollowConfig *config, void *nav);
void Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(ArenaPursue *self, const void *config, void *nav, int flag);
void Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(ArenaPursue *self, const void *config, void *nav, int flag);
void Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(ArenaMoveAndFight *self, const void *config, void *nav, int flag);
void AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(ArenaMoveAndFight *self, State *attack, float low, float high, int flag);
void Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(ArenaFireProjectile *self, const void *config, const FireLimits *limits, int flag);
int GLOBALVARS_IsInReplayMode__Fv(void);
float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
void NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(NavMeshUserData *data, VEC4 *pos);
int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(void *nav, Moby *moby, int type, void *data);
void Add__12StateMachineP5State(ArenaStateMachine *self, State *state);
void Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(ArenaEnter *self, const void *config, void *nav, State *next, int flag);
void Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(ArenaPlayAnim *self, const void *config, int flag);
void Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(ArenaMelee *self, const void *config, State *next, int flag);
void Init__11ArenaGetHitPC17ArenaGetHitConfigb(ArenaGetHit *self, const void *config, int flag);
void Init__17ArenaStateMachineP4Moby(ArenaStateMachine *self, Moby *moby);
void Setup__12StateMachinePvi(ArenaStateMachine *self, void *owner, int count);
int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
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
    self->unk_00 = 0;
}

static __inline__ void VEC_Copy(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

extern "C" int ArenaAmoeboid_Init__FP4Moby(Moby *moby)
{
    Placement *nav = moby->params;
    ApeObj *object;
    ArenaAmoeboidContent *content = (ArenaAmoeboidContent *)moby->state;

    new (content) ArenaAmoeboidContent;
    moby->flags |= 0x41030;
    moby->unk_78_16 = 2;
    moby->sub->postAnim = ArenaAmoeboid_PostAnimCallback__FP4Moby;
    switch (moby->types->entries[moby->type].id) {
    case 0xDA8A5F6D:
        content->health = ENEMYSTATS_GetHealth__FUiUib(0xDA8A5F6D, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        content->size = 1;
        break;
    case 0xAD8D6FFB:
        content->health = ENEMYSTATS_GetHealth__FUiUib(0xAD8D6FFB, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        content->size = 0;
        break;
    case 0xEBDE9250:
        content->health = ENEMYSTATS_GetHealth__FUiUib(0xEBDE9250, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
        content->size = 2;
        break;
    }
    object = moby->object;
    if (object != 0) {
        moby->drawFlags = 0xFFFE;
        object->unk_118 = 0xFFFF0001;
    }
    ArenaAmoeboid_SetupBangles__FPUs13AmoeboidSizes(&moby->drawFlags, content->size);
    NAVMESH_InitUserData__FP15NavMeshUserDataP4VEC4(&content->navData, &moby->pos);
    Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(nav, moby, 1, &content->navData);

    Add__12StateMachineP5State(&content->states.machine, &content->states.enter_270.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enter_29C.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enter_2C8.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.enter_2F4.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.flinch.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.knockback.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.idle.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.porked.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.throwing.base.base);
    if (content->IsBig()) {
        if (nav->spews) {
            Add__12StateMachineP5State(&content->states.machine, &content->states.spew.base);
        }
        if (nav->buds) {
            Add__12StateMachineP5State(&content->states.machine, &content->states.bud.base);
        }
    }
    Add__12StateMachineP5State(&content->states.machine, &content->states.roar.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.fight.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.taunt.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.pursue.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.melee.base);
    Add__12StateMachineP5State(&content->states.machine, &content->states.retreat.base);
    if (nav->hasPath) {
        Add__12StateMachineP5State(&content->states.machine, &content->states.path.base);
        if (nav->pathKind) {
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.path, &D_L03_002D44E0[content->size], nav);
        } else {
            Init__15ArenaPathFollowPC21ArenaPathFollowConfigP8Navigate(&content->states.path, &D_L03_002D44A0[content->size], nav);
        }
    }

    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enter_270, &D_L03_002D4458[content->size], nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enter_29C, &D_L03_002D4458[content->size], nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enter_2C8, &D_L03_002D4458[content->size], nav, 0, 1);
    Init__10ArenaEnterPC16ArenaEnterConfigP8NavigateP5Stateb(&content->states.enter_2F4, &D_L03_002D4458[content->size], nav, 0, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.roar, D_L03_002D4310, 1);
    Init__13ArenaPlayAnimPC19ArenaPlayAnimConfigb(&content->states.taunt, D_L03_003D5BC0, 1);
    Init__10ArenaMeleePC16ArenaMeleeConfigP13ArenaBehaviorb(&content->states.melee, &D_L03_003D5BF0[content->size], &content->states.retreat.base, 1);
    Init__11ArenaPursuePC17ArenaPursueConfigP8Navigateb(&content->states.pursue, &D_L03_003D5CA8[content->size], nav, 1);
    Init__12ArenaRetreatPC18ArenaRetreatConfigP8Navigateb(&content->states.retreat, &D_L03_003D5CF0[content->size], nav, 1);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.flinch, D_L03_003D5BA8, 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.knockback, &D_L03_003D5B28[content->size], 0);
    Init__11ArenaGetHitPC17ArenaGetHitConfigb(&content->states.death, &D_L03_003D5B68[content->size], 0);
    Idle_Init(&content->states.idle, 0);
    Idle_Init(&content->states.porked, D_L03_002D4558);
    Init__17ArenaMoveAndFightPC23ArenaMoveAndFightConfigP8Navigateb(&content->states.fight, &D_L03_003D5D30[content->size], nav, 1);

    content->throwLimits.unk_00 = 0;
    content->throwLimits.minDelay = nav->throwDelay[0];
    content->throwLimits.maxDelay = nav->throwDelay[1];
    content->throwLimits.minRange = nav->throwRange[0];
    content->throwLimits.maxRange = nav->throwRange[1];
    content->throwLimits.unk_14 = 1;
    content->throwLimits.unk_15 = 1;
    content->throwLimits.unk_16 = 1;
    content->throwLimits.unk_17 = 0;
    content->throwLimits.unk_18 = 0;
    if (content->IsBig()) {
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.throwing.base, D_L03_002D4328, &content->throwLimits, 1);
    } else {
        Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.throwing.base, D_L03_002D4360, &content->throwLimits, 1);
    }
    AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.fight, &content->states.throwing.base.base, nav->throwAttack[0], nav->throwAttack[1], 0);
    if (content->IsBig()) {
        if (nav->spews) {
            content->spewLimits.unk_00 = 0;
            content->spewLimits.minDelay = nav->spewDelay[0];
            content->spewLimits.maxDelay = nav->spewDelay[1];
            content->spewLimits.minRange = 100.0f;
            content->spewLimits.maxRange = 0.0f;
            content->spewLimits.unk_14 = nav->spewFlag;
            content->spewLimits.unk_15 = 0;
            content->spewLimits.unk_16 = 0;
            content->spewLimits.unk_17 = 0;
            content->spewLimits.unk_18 = 0;
            Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.spew, D_L03_002D4398, &content->spewLimits, 1);
            AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.fight, &content->states.spew.base, nav->spewAttack[0], nav->spewAttack[1], 0);
        }
        if (nav->buds) {
            content->budLimits.unk_00 = 0;
            content->budLimits.minDelay = nav->budDelay[0];
            content->budLimits.maxDelay = nav->budDelay[1];
            content->budLimits.minRange = 100.0f;
            content->budLimits.maxRange = 0.0f;
            content->budLimits.unk_14 = nav->budFlag;
            content->budLimits.unk_15 = 0;
            content->budLimits.unk_16 = 0;
            content->budLimits.unk_17 = 0;
            content->budLimits.unk_18 = 0;
            Init__19ArenaFireProjectilePC25ArenaFireProjectileConfigPC25ArenaFireProjectileParamsb(&content->states.bud, D_L03_002D43D0, &content->budLimits, 1);
            AddAttack__17ArenaMoveAndFightP13ArenaBehaviorffb(&content->states.fight, &content->states.bud.base, nav->budAttack[0], nav->budAttack[1], 0);
        }
    }

    Init__17ArenaStateMachineP4Moby(&content->states.machine, moby);
    Setup__12StateMachinePvi(&content->states.machine, content->owner, D_L03_00294A64);
    content->unk_3E8 = 30;
    if (content->size == 2) {
        content->unk_3EC = 0;
    } else {
        content->unk_3EC = 200;
    }
    VEC_Copy(&content->home, &moby->pos);
    GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);

    DamageInfo_Init(&content->info, moby);
    content->unk_3D8 = 0;
    return 1;
}
