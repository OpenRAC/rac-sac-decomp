/* JackOfAllTrades_Init__FP4Moby -- 1092 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the Jack of All Trades boss up: builds and starts his state machine, attaches
 * his animation hooks, and scales the damage of his weapons by the number of retries.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x14];
    float scale;                    /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby Moby;

typedef struct Sub {
    char pad_00[0x98];
    char blendInfo[0x18];           /* 0x98 */
    void (*postAnim)(Moby *self);   /* 0xB0 */
    void (*modifyJoints)(Moby *self);   /* 0xB4 */
} Sub;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    Sub *sub;                       /* 0x48 */
    char pad_4C[8];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

/* One behaviour of a character; every kind of state has its own vtable. */
typedef struct State {
    int f0;                         /* 0x00 */
    int f4;                         /* 0x04 */
    const void *vtbl;               /* 0x08 */
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *owner;                    /* 0x10 */
} StateMachine;

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

typedef struct Quat {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} Quat;

typedef struct JackOfAllTradesParams {
    char navigate[0x34];            /* 0x00 */
    void *arena;                    /* 0x34 */
    char pad_38[0x28];
    float health;                   /* 0x60 */
    float cardDamage;               /* 0x64 */
    float hatDamage;                /* 0x68 */
    float bombDamage;               /* 0x6C */
    float missileDamage;            /* 0x70 */
} JackOfAllTradesParams;

/* The objects of all the states the boss can be in. */
typedef struct JackStates {
    State state_00;                 /* 0x00 */
    char pad_0C[8];
    State state_14;                 /* 0x14 */
    State state_20;                 /* 0x20 */
    State state_2C;                 /* 0x2C */
    State state_38;                 /* 0x38 */
    char pad_44[8];
    State state_4C;                 /* 0x4C */
    char pad_58[4];
    State state_5C;                 /* 0x5C */
    State state_68;                 /* 0x68 */
    State state_74;                 /* 0x74 */
    char pad_80[0x18];
    State death;                    /* 0x98 */
    char pad_A4[0xC];
    StateMachine machine;           /* 0xB0 */
} JackStates;

typedef struct JackOfAllTradesContent {
    float health;                   /* 0x000 */
    const void *vtbl;               /* 0x004 */
    WorldGridTransientLink link;    /* 0x008 */
    VEC3 velocity;                  /* 0x020 */
    char pad_2C[8];
    int unk_34;                     /* 0x034 */
    unsigned char unk_38;           /* 0x038 */
    float unk_3C;                   /* 0x03C */
    float scale;                    /* 0x040 */
    int unk_44;                     /* 0x044 */
    int unk_48;                     /* 0x048 */
    int unk_4C;                     /* 0x04C */
    int unk_50;                     /* 0x050 */
    int unk_54;                     /* 0x054 */
    unsigned char unk_58;           /* 0x058 */
    JackStates states;              /* 0x05C */
    int currentAnim;                /* 0x120 */
    char pad_124[4];
    char secondary[0x18];           /* 0x128 */
    char manipulator[0x14];         /* 0x140 */
    Quat rotation;                  /* 0x154 */
    char pad_164[0x10];
    Quat rotation2;                 /* 0x174 */
    char pad_184[0xC];
    unsigned char unk_190;          /* 0x190 */
    int setup;                      /* 0x194 */
} JackOfAllTradesContent;

/* How often the player has come back to this fight. */
typedef struct RetryCounter {
    int count;                      /* 0x00 */
} RetryCounter;

extern unsigned char g_moby_firstInit;
extern unsigned char D_L11_003339AD;
extern unsigned char D_L11_003339AE;
extern RetryCounter D_L11_00284EAC;
extern int D_L11_00284EB0;
extern const float D_L11_002C5BA8[];
extern const char D_L11_002C5C50[];
extern const char _vt$22JackOfAllTradesContent[];

extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(void *self, Moby *moby,
                                                                    int type, void *data);
extern int LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(MATRIX4 *matrix, unsigned int *id,
                                                    unsigned char *kind);
extern JackStates *func_L11_0EE510(JackStates *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *data, int count);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void Init__10BasicDeathPC17BasicGetHitConfig(State *self, const void *config);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);
extern void ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(void *manipulator, unsigned int bone,
                                                           unsigned int mode);
extern void ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(void *mixer, void *manipulator);
extern void ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(Moby *moby, void *secondary,
                                                           unsigned int bone);
extern void ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(void *info, int on, float time);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *matrix, float x,
                                                              float y, float z);
extern void JackOfAllTrades_PostAnimCB__FP4Moby(Moby *self);
extern void JackOfAllTrades_ModifyJointsCB__FP4Moby(Moby *self);
extern void JackCard_SetDamage__Ff(float damage);
extern void JackBomb_SetDamage__Ff(float damage);
extern void JackHat_SetDamage__Ff(float damage);
extern void JackMissile_SetDamage__Ff(float damage);

static __inline__ const int *Min(const int *a, const int *b)
{
    return *a < *b ? a : b;
}

static __inline__ void InitQuat(Quat *self)
{
    self->x = 0.0f;
    self->y = 0.0f;
    self->z = 0.0f;
    self->w = 1.0f;
}

/* Builds the content in the memory the moby came with. */
static __inline__ void ConstructContent(JackOfAllTradesContent *self)
{
    if (self != 0) {
        self->vtbl = _vt$22JackOfAllTradesContent;
        self->unk_54 = 0;
        func_L11_0EE510(&self->states);
        InitQuat(&self->rotation);
        InitQuat(&self->rotation2);
    }
}

static __inline__ void PlayAnim(Moby *self, int anim, float blend)
{
    ((JackOfAllTradesContent *)self->state)->currentAnim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, anim, blend, 0, 1, 0.0f);
}

static __inline__ void SetOwner(StateMachine *self, Moby *owner)
{
    self->owner = owner;
}

/* Prepares the boss's movement; true when it could not be set up. */
static __inline__ int NavigateFailed(JackOfAllTradesParams *params, Moby *self)
{
    return Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params->navigate, self, 0, 0)
           != 1;
}

int JackOfAllTrades_Init__FP4Moby(Moby *self)
{
    JackOfAllTradesParams *params = self->params;
    JackOfAllTradesContent *content = self->state;
    unsigned int continuePoint;

    HUDHELP_ForgetHelpWasShown__Fi(-0x124);
    HUDHELP_ForgetHelpWasShown__Fi(-0x125);
    HUDHELP_ForgetHelpWasShown__Fi(-0x126);
    HUDHELP_ForgetHelpWasShown__Fi(-0x127);
    if (!GLOBAL_GetFlagBit__FUiUc(0x1A, 7))
        D_L11_003339AD = 1;
    if (!GLOBAL_GetFlagBit__FUiUc(0x1B, 0))
        D_L11_003339AE = 1;
    if (params->arena == 0 || NavigateFailed(params, self))
        return 0;
    if (!g_moby_firstInit && LEVEL_GetContinuePoint__FP7MATRIX4PUiPUc(0, &continuePoint, 0)
        && continuePoint == 0x8D506644) {
        int retries = D_L11_00284EAC.count + 1;
        int most = 3;

        D_L11_00284EAC.count = *Min(&retries, &most);
    }
    ConstructContent(content);
    SetOwner(&content->states.machine, self);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_00);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_14);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_20);
    Add__12StateMachineP5State(&content->states.machine, &content->states.death);
    Init__10BasicDeathPC17BasicGetHitConfig(&content->states.death, D_L11_002C5C50);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_2C);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_38);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_5C);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_68);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_74);
    Add__12StateMachineP5State(&content->states.machine, &content->states.state_4C);
    Setup__12StateMachinePvi(&content->states.machine, &content->setup, D_L11_00284EB0);
    SetActiveState__12StateMachineP5State(&content->states.machine, &content->states.state_20);
    PlayAnim(self, 0, 0.15f);
    self->sub->postAnim = JackOfAllTrades_PostAnimCB__FP4Moby;
    self->sub->modifyJoints = JackOfAllTrades_ModifyJointsCB__FP4Moby;
    ANIM_InitManipulator__FP16ANIM_ManipulatorUiUi(content->manipulator, 0xD, 1);
    ANIM_AddManipulator__FP10ANIM_MixerP16ANIM_Manipulator(self->sub, content->manipulator);
    content->velocity.x = 0.0f;
    content->velocity.y = 0.0f;
    content->velocity.z = 0.0f;
    content->health = params->health;
    content->unk_38 = 0;
    content->unk_34 = 0;
    content->unk_48 = 0;
    content->unk_44 = 0;
    content->unk_58 = 1;
    ANIM_InitSecondary__FP4MobyP14ANIM_SecondaryUi(self, content->secondary, 0xD);
    ANIM_SetAutoBlend__FP14ANIM_BlendInfobf(self->sub->blendInfo, 0, 0.0f);
    content->unk_4C = 0;
    content->unk_50 = 0;
    content->scale = 2.0f;
    self->type->forms[self->form].scale = 2.0f;
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, &self->matrix, content->scale,
                                                      content->scale, content->scale);
    content->unk_190 = 0;
    self->flags |= 0x800020;
    self->flags |= 0x40000;
    InitTransient(&content->link, self);
    content->unk_54 = 0;
    self->flags &= ~0x40;
    content->unk_3C = 1.0f;
    self->color = 0xFFFFFFFF;
    JackCard_SetDamage__Ff(params->cardDamage * D_L11_002C5BA8[D_L11_00284EAC.count]);
    JackBomb_SetDamage__Ff(params->bombDamage * D_L11_002C5BA8[D_L11_00284EAC.count]);
    JackHat_SetDamage__Ff(params->hatDamage * D_L11_002C5BA8[D_L11_00284EAC.count]);
    JackMissile_SetDamage__Ff(params->missileDamage * D_L11_002C5BA8[D_L11_00284EAC.count]);
    self->flags |= 0x8000000;
    return 1;
}
