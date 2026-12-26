/* Kingpin_Init__FP4Moby -- 2060 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the kingpin, who walks through the carnival with his guards. It builds his content, hands
 * him to every guard of his group, turns him along the first stretch of his path and stands him on its
 * first point, sets his spotlight and creates, once, the additive material the light is drawn with,
 * takes his health from the enemy table, moves the guards behind him, lists the states he can be in
 * and puts him in the world grid. Returns 0 when his path or his trigger is missing, else 1. The
 * retail code clears the fourth components of the left and up axes twice.
 *
 * When the first loop over the guards ends, our code takes the last guard once more, which nothing
 * reads. No instruction is left of it. The constant that stays inside the loop and the order of the
 * stack slots show that the loop had an exit with a body of its own there, not what stood in it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

/* The points of a path. */
typedef struct Curve {
    int unk_00;
    VEC4 *points;                           /* 0x04 */
} Curve;

typedef struct GuardGroup {
    char pad_00[0x45];
    unsigned char count;                    /* 0x45 */
    char pad_46[0xE];
    Moby **guards;                          /* 0x54 */
} GuardGroup;

typedef struct KingpinParams {
    Curve *curve;                           /* 0x00 */
    int unk_04;
    GuardGroup *group;                      /* 0x08 */
    void *trigger;                          /* 0x0C */
} KingpinParams;

typedef struct Sub {
    char pad_00[0xB0];
    void (*postAnim)(Moby *moby);           /* 0xB0 */
} Sub;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char category;                 /* 0x4B */
} MobyType;

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    char pad_45[3];
    Sub *sub;                               /* 0x48 */
    char pad_4C[8];
    KingpinParams *params;                  /* 0x54 */
    struct KingpinContent *content;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xE];
    unsigned char unk_76;                   /* 0x76 */
    unsigned char unk_77;                   /* 0x77 */
    unsigned int field_78_0 : 16;           /* 0x78 */
    unsigned int field_78_16 : 4;
    unsigned int field_78_20 : 12;
};

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const Moby *owner;                      /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern "C" WorldGrid G_dynaGrid[];
extern "C" int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *moby);
extern "C" void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(
    WorldGrid *grid, WorldGridTransientLink *link, const VEC3 *min, const VEC3 *max,
    unsigned int attributes);

/* Collision attribute word of a moby, from its form, its type and its flags. */
static __inline__ unsigned int GetFormAttributes(const Moby *moby, int seeThrough)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int attributes = (moby->flags & 0x1420) | 1 | (form->solidMesh != 0 ? 0x80 : 0);

    if (form->blocksPlayer != 0) {
        attributes |= 0x100;
    }
    if (form->blocksCamera != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if (seeThrough) {
        attributes |= 0x400;
    }
    return attributes;
}

static __inline__ unsigned int GetCollisionAttributes(const Moby *moby)
{
    return GetFormAttributes(moby, (moby->flags >> 3) & 1);
}

/* Boxes wider than one small cell go into the coarse grid. */
static __inline__ int SelectGrid(const VEC3 *min, const VEC3 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void InsertTransient(WorldGridTransientLink *link, const VEC3 *min,
                                       const VEC3 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min,
                                                                   max, attributes);
}

static __inline__ void InitTransient(WorldGridTransientLink *link, const Moby *owner)
{
    link->kind = 2;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

/* Puts the entry into the grid that suits the owner's collision box. */
static __inline__ void AddTransient(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC3 min;
    VEC3 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        InsertTransient(link, &min, &max, attributes, SelectGrid(&min, &max));
    }
}

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long flags;               /* 0x00 */
    union {
        unsigned long bits;            /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            int depth;                      /* 0x08 */
            unsigned short cull;            /* 0x0C */
        } part;
    } mode;
    unsigned long alpha;               /* 0x10 */
    unsigned long pad_18;
    unsigned long test;                /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    char pad_00[0x58];
    RenderState state;                      /* 0x58 */
} AglMaterial;

/* The material shared by the spotlights, created on first use. */
typedef struct MaterialRef {
    AglMaterial *material;
} MaterialRef;

struct AglTexture;

extern "C" MaterialRef D_L10_0026E0D0;
extern "C" AglMaterial *CreateMaterial__10AglPrimMgrP10AglTexture(struct AglTexture *texture);
extern "C" void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern "C" unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern "C" void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->test = 0x11001 | (unsigned long)(test & 0xFFFF) << 17;
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->mode.bits &= ~1UL;
    SetDepthTest(state, state->mode.bits >> 1);
}

/* Sets the first pass blending and keeps the second pass. */
static __inline__ void SetAlpha(RenderState *state, unsigned long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

static __inline__ void SetAdditive(RenderState *state)
{
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, 3);
    SetAlpha(state, 0x48);
}

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct AlertData {
    int unk_00;
    int unk_04;
    VEC2 pos;                               /* 0x08 */
    int alerted;                            /* 0x10 */
} AlertData;

/* What the spotlight is made with. */
typedef struct SpotlightParams {
    float tangent;                          /* 0x00 */
    float cosine;                           /* 0x04 */
    float sine;                             /* 0x08 */
    unsigned int color;                     /* 0x0C */
    int unk_10;                             /* 0x10 */
    float length;                           /* 0x14 */
    int unk_18;                             /* 0x18 */
} SpotlightParams;

typedef struct EffectCallbackManager {
    int first;                              /* 0x00 */
} EffectCallbackManager;

typedef struct KingpinContent {
    float health;                           /* 0x000 */
    const void *vtbl;                       /* 0x004 */
    WorldGridTransientLink link;            /* 0x008 */
    int unk_20;
    int unk_24;                             /* 0x024 */
    VEC3 walkPos;                           /* 0x028 */
    MATRIX4 walkMatrix;                     /* 0x034 */
    int unk_74;                             /* 0x074 */
    unsigned char canHear;                  /* 0x078 */
    int deafTime;                           /* 0x07C */
    AlertData alert;                        /* 0x080 */
    int turnAngle;                          /* 0x094 */
    unsigned char guardAlive[4];            /* 0x098 */
    unsigned char unk_9C;                   /* 0x09C */
    unsigned char unk_9D;                   /* 0x09D */
    unsigned char unk_9E;                   /* 0x09E */
    unsigned char unk_9F;
    unsigned char unk_A0;                   /* 0x0A0 */
    unsigned char unk_A1;                   /* 0x0A1 */
    struct Spotlight *light;                /* 0x0A4 */
    VEC3 lightPos;                          /* 0x0A8 */
    VEC3 lightDir;                          /* 0x0B4 */
    int unk_C0;                             /* 0x0C0 */
    unsigned char lightOn;                  /* 0x0C4 */
    SpotlightParams lightParams;            /* 0x0C8 */
    int unk_E4;
    StateMachine machine;                   /* 0x0E8 */
    EffectCallbackManager effects;          /* 0x0FC */
    State idle;                             /* 0x100 */
    State walkPath;                         /* 0x10C */
    State suspicious;                       /* 0x118 */
    State hearNoise;                        /* 0x124 */
    int unk_130;
    State followJack;                       /* 0x134 */
    State capturedClank;                    /* 0x140 */
    int unk_14C;
    char transient[4];                      /* 0x150 */
} KingpinContent;

/* Shared size of the transient state data. */
typedef struct TransientSize {
    int size;                               /* 0x00 */
} TransientSize;

extern "C" int G_levelId;
extern "C" const VEC3 G_UpVector;
extern "C" const VEC3 g_zeroVec3;
extern "C" TransientSize D_L10_0026E0C4;
extern "C" float sqrtf(float x);
extern "C" float cosf(float x);
extern "C" float sinf(float x);
extern "C" float tanf(float x);
extern "C" KingpinContent *__14KingpinContent(KingpinContent *self);
extern "C" void Kingpin_PostAnimCallback__FP4Moby(Moby *self);
extern "C" int ExpatGuard_KingpinInitialization__FP4MobyT0(Moby *guard, Moby *kingpin);
extern "C" void ExpatGuard_MoveBehindKingpin__FP4Moby(Moby *guard);
extern "C" int GLOBALVARS_IsInReplayMode__Fv(void);
extern "C" float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern "C" int HUDHELP_ForgetHelpWasShown__Fi(int help);
extern "C" void Add__12StateMachineP5State(StateMachine *machine, State *state);
extern "C" void Setup__12StateMachinePvi(StateMachine *machine, void *data, int size);
extern "C" void SetActiveState__12StateMachineP5State(StateMachine *machine, State *state);
extern "C" void Init__22KingpinState_HearNoiseP5State(State *self, State *next);
extern "C" void Init__17KingpinState_IdleUiUiP5State(State *self, unsigned int type, unsigned int delay, State *next);
extern "C" int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);

/* Placement new: the constructor runs only for a non-null address. */
static __inline__ void Construct(KingpinContent *content)
{
    if (content != 0) {
        __14KingpinContent(content);
    }
}

static __inline__ void Subtract(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Normalize(VEC4 *v)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float inv;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    inv = 1.0f / Sqrt(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Cross(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

/* Turns the object along a direction, upright. */
static __inline__ void LookAlong(MATRIX4 *matrix)
{
    Normalize(&matrix->forward);
    Cross(&matrix->left, &G_UpVector, &matrix->forward);
    matrix->left.w = 0.0f;
    Normalize(&matrix->left);
    Cross(&matrix->up, (const VEC3 *)&matrix->forward, &matrix->left);
    matrix->up.w = 0.0f;
}

static __inline__ void CopyPos(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->left.x = in->left.x;
    out->left.y = in->left.y;
    out->left.z = in->left.z;
    out->left.w = in->left.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

/* Takes the ground plane part of a position. */
static __inline__ void Flatten(VEC2 *out, const VEC3 *v)
{
    out->x = v->x;
    out->y = v->z;
}

static __inline__ void InitAlert(AlertData *alert, const VEC3 *pos)
{
    alert->alerted = 0;
    Flatten(&alert->pos, pos);
    alert->unk_00 = 0;
    alert->unk_04 = 0;
}

static __inline__ Moby **GetGuard(GuardGroup *group, int index)
{
    return &group->guards[index];
}

extern "C" int Kingpin_Init__FP4Moby(Moby *self)
{
    KingpinContent *content = (KingpinContent *)self->content;
    KingpinParams *params = (KingpinParams *)self->params;
    StateMachine *machine;
    Moby *guard;
    unsigned int i;

    Construct(content);
    if (params->curve == 0) {
        return 0;
    }
    if (params->trigger == 0) {
        return 0;
    }
    self->field_78_16 = 2;
    self->flags |= 0x45000;
    self->unk_76 = 0;
    if (params->group != 0) {
        i = 0;
        while (1) {
            if (i >= params->group->count) {
                guard = *GetGuard(params->group, params->group->count - 1);
                break;
            }
            guard = *GetGuard(params->group, i);
            ExpatGuard_KingpinInitialization__FP4MobyT0(guard, self);
            content->guardAlive[i] = 1;
            i++;
        }
    }

    Subtract(&self->matrix.forward, &params->curve->points[1], &params->curve->points[0]);
    LookAlong(&self->matrix);
    CopyPos(&self->matrix.pos, &params->curve->points[0]);
    CopyPoint(&content->walkPos, &params->curve->points[0]);
    self->matrix.left.w = 0.0f;
    self->matrix.up.w = 0.0f;
    self->matrix.forward.w = 0.0f;
    self->matrix.pos.w = 1.0f;

    content->lightOn = 0;
    content->light = 0;
    content->unk_C0 = 0;
    content->lightParams.cosine = cosf(0.6108653f);
    content->lightParams.sine = sinf(0.6108653f);
    content->lightParams.tangent = tanf(0.6108653f);
    content->lightParams.color = 0x44444490;
    content->lightParams.length = 30.0f;
    content->lightParams.unk_10 = 1;
    content->lightParams.unk_18 = 0;
    if (D_L10_0026E0D0.material == 0) {
        D_L10_0026E0D0.material = CreateMaterial__10AglPrimMgrP10AglTexture(0);
        D_L10_0026E0D0.material->state.mode.part.cull = 2;
        SetAdditive(&D_L10_0026E0D0.material->state);
        DisableDepthWrite(&D_L10_0026E0D0.material->state);
    }

    content->canHear = 1;
    content->unk_9D = 0;
    content->unk_9E = 0;
    content->unk_A1 = 0;
    content->deafTime = 0;
    content->unk_74 = 0;
    content->turnAngle = 0;
    content->unk_9C = 0;
    content->unk_A0 = 0;
    content->unk_24 = 0;
    CopyMatrix(&content->walkMatrix, &self->matrix);
    content->health = ENEMYSTATS_GetHealth__FUiUib(0xCE54959E, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    HUDHELP_ForgetHelpWasShown__Fi(-0x1E);
    if (params->group != 0 && params->group->count != 0) {
        i = 0;
        do {
            guard = *GetGuard(params->group, i);
            ExpatGuard_MoveBehindKingpin__FP4Moby(guard);
        } while (++i < params->group->count);
    }
    InitAlert(&content->alert, &g_zeroVec3);

    machine = &content->machine;
    Add__12StateMachineP5State(machine, &content->idle);
    Add__12StateMachineP5State(machine, &content->followJack);
    Add__12StateMachineP5State(machine, &content->capturedClank);
    Add__12StateMachineP5State(machine, &content->suspicious);
    Add__12StateMachineP5State(machine, &content->hearNoise);
    Init__22KingpinState_HearNoiseP5State(&content->hearNoise, &content->walkPath);
    Add__12StateMachineP5State(machine, &content->walkPath);
    machine->moby = self;
    Setup__12StateMachinePvi(machine, content->transient, D_L10_0026E0C4.size);
    SetActiveState__12StateMachineP5State(machine, &content->idle);
    Init__17KingpinState_IdleUiUiP5State(&content->idle, 0, 0, &content->walkPath);
    self->sub->postAnim = Kingpin_PostAnimCallback__FP4Moby;
    content->effects.first = 0;
    GU_ClampToFloor__FP4VEC3fPfb(&self->matrix.pos, 0.2f, 0, 1);

    InitTransient(&content->link, self);
    AddTransient(&content->link, GetCollisionAttributes(self) | 0x10);
    return 1;
}
