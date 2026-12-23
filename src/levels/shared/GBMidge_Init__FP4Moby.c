/* GBMidge_Init__FP4Moby -- 804 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a midge: constructs its content, signs it up with the target and
 * collision controllers, builds its state machine and starts it either in the
 * world grid or in its scripted state.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;                     /* 0x0E */
    unsigned char grid;                     /* 0x0F */
    const struct Moby *owner;               /* 0x10 */
    struct WorldGridTransientLink **previous; /* 0x14 */
} WorldGridTransientLink;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct State {
    char pad_00[0xC];
} State;

/* A state with a table of callbacks. */
typedef struct CallbackState {
    State base;                             /* 0x00 */
    const void *callbacks;                  /* 0x0C */
} CallbackState;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct GBMidgeContent {
    char pad_00[8];
    WorldGridTransientLink link;            /* 0x08 */
    StateMachine machine;                   /* 0x20 */
    CallbackState state_34;                 /* 0x34 */
    CallbackState state_44;                 /* 0x44 */
    State state_54;                         /* 0x54 */
    State state_60;                         /* 0x60 */
    State state_6C;                         /* 0x6C */
    State state_78;                         /* 0x78 */
    unsigned int collisionId;               /* 0x84 */
    int unk_88;                             /* 0x88 */
    void *effects;                          /* 0x8C */
    char extra[4];                          /* 0x90 */
} GBMidgeContent;

typedef struct GBMidgeParams {
    char navigate[0x34];                    /* 0x00 */
    struct Moby *targetController;          /* 0x34 */
    struct Moby *collisionController;       /* 0x38 */
    int unk_3C;                             /* 0x3C */
    int unk_40;                             /* 0x40 */
    int unk_44;                             /* 0x44 */
} GBMidgeParams;

typedef struct MobyForm {
    char pad_00[0xC];
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[0x43];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct AnimSet {
    char pad_00[0xB0];
    void (*postAnim)(struct Moby *);        /* 0xB0 */
    void (*modifyJoints)(struct Moby *);    /* 0xB4 */
} AnimSet;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    char pad_46[2];
    AnimSet *anim;                          /* 0x48 */
    char pad_4C[8];
    GBMidgeParams *params;                  /* 0x54 */
    GBMidgeContent *state;                  /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int unk_78 : 16;               /* 0x78 */
    unsigned int unk_7A : 4;
    unsigned int unk_7A_4 : 12;
} Moby;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern WorldGrid G_dynaGrid[];
extern const char D_L20_0023E248[];
extern const char D_L20_0023E258[];
extern const char D_L20_0023E268[];
extern const char D_L20_0023E278[];
extern int D_L20_00206AF0;

extern GBMidgeContent *__14GBMidgeContent(GBMidgeContent *self);
extern int Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(void *navigate, Moby *moby, int interfaceType, void *data);
extern int TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(Moby *controller, Moby *moby, const void *handlers);
extern int CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(Moby *controller, Moby *moby, void *navigate, const void *handlers);
extern void GBMidge_PostAnimCallback__FP4Moby(Moby *self);
extern void GBMidge_ModifyJointsCallback__FP4Moby(Moby *self);
extern void Add__12StateMachineP5State(StateMachine *self, State *state);
extern void Setup__12StateMachinePvi(StateMachine *self, void *extra, int size);
extern void SetActiveState__12StateMachineP5State(StateMachine *self, State *state);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int flag, float start);
extern int MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(VEC4 *min, VEC4 *max, const Moby *moby);
extern void WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(WorldGrid *grid, WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes);

/* Placement construction: nothing is built without memory. */
static __inline__ GBMidgeContent *Construct(GBMidgeContent *memory)
{
    if (memory != 0) {
        __14GBMidgeContent(memory);
    }
    return memory;
}

static __inline__ void InitLink(WorldGridTransientLink *link, const Moby *owner, int kind)
{
    link->kind = kind;
    link->owner = owner;
    link->previous = 0;
    link->next = 0;
}

static __inline__ int SelectGrid(const VEC4 *min, const VEC4 *max)
{
    float dx = max->x - min->x;
    float dz = max->z - min->z;

    if (dx > 8.0f || dz > 8.0f) {
        return 1;
    }
    return 0;
}

static __inline__ void AddToGrid(WorldGridTransientLink *link, const VEC4 *min, const VEC4 *max, unsigned int attributes, int grid)
{
    link->grid = grid;
    WORLDGRID_Add__FP9WorldGridP22WorldGridTransientLinkPC4VEC3T2i(&G_dynaGrid[grid], link, min, max, attributes);
}

static __inline__ unsigned int GetGridAttributes(const Moby *moby)
{
    const MobyForm *form = &moby->type->forms[moby->form];
    unsigned int base = moby->flags & 0x1420;
    unsigned int plain = base | 1;
    unsigned int attributes = base | 0x81;

    if (form->unk_0C == 0) {
        attributes = plain;
    }
    if (form->unk_10 != 0) {
        attributes |= 0x100;
    }
    if (form->unk_14 != 0) {
        attributes |= 0x200;
    }
    if (moby->type->category == 1) {
        attributes |= 0x800;
    }
    if ((moby->flags >> 3) & 1) {
        attributes |= 0x400;
    }
    return attributes | 0x1010;
}

static __inline__ void LinkMoby(WorldGridTransientLink *link, unsigned int attributes)
{
    VEC4 min;
    VEC4 max;

    if (MOBY_GetCollisionAABB__FP4VEC3T0PC4Moby(&min, &max, link->owner)) {
        AddToGrid(link, &min, &max, attributes, SelectGrid(&min, &max));
    }
}

int GBMidge_Init__FP4Moby(Moby *self)
{
    GBMidgeParams *params = self->params;
    GBMidgeContent *content = Construct(self->state);
    WorldGridTransientLink *link;
    StateMachine *machine;
    CallbackState *state34;
    CallbackState *state44;
    State *state54;

    if (!Navigate_Setup__FP8NavigateP4Moby21NavigateInterfaceTypePv(params->navigate, self, 0, 0)) {
        return 0;
    }
    if (params->targetController == 0) {
        return 0;
    }
    if (params->collisionController == 0) {
        return 0;
    }
    if (params->unk_3C == 0) {
        return 0;
    }
    if (params->unk_40 == 0) {
        return 0;
    }
    if (!TargetController_AddEntry__FP4MobyT0PC12TEntryVTable(params->targetController, self, D_L20_0023E268)) {
        return 0;
    }
    content->collisionId = CollisionController_Add__FP4MobyT0P8NavigatePC15CollisionVTable(params->collisionController, self, params->navigate, D_L20_0023E278);
    if (content->collisionId == 0xFF) {
        return 0;
    }
    self->anim->postAnim = GBMidge_PostAnimCallback__FP4Moby;
    self->anim->modifyJoints = GBMidge_ModifyJointsCallback__FP4Moby;
    link = &content->link;
    InitLink(link, self, 2);
    machine = &content->machine;
    state34 = &content->state_34;

    machine->moby = self;
    state54 = &content->state_54;
    state44 = &content->state_44;
    Add__12StateMachineP5State(machine, &state34->base);
    state34->callbacks = D_L20_0023E258;
    Add__12StateMachineP5State(machine, state54);
    Add__12StateMachineP5State(machine, &state44->base);
    state44->callbacks = D_L20_0023E248;
    Add__12StateMachineP5State(machine, &content->state_78);
    Add__12StateMachineP5State(machine, &content->state_60);
    Add__12StateMachineP5State(machine, &content->state_6C);
    Setup__12StateMachinePvi(machine, content->extra, D_L20_00206AF0);
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self, 0, 0.125f, 0, 1, 0.0f);
    if (self->mode == 1) {
        LinkMoby(link, GetGridAttributes(self));
    } else if (self->mode == 2) {
        if (params->unk_44 == 0) {
            return 0;
        }
        SetActiveState__12StateMachineP5State(machine, state54);
    }
    content->unk_88 = 0;
    self->unk_7A = 2;
    content->effects = 0;
    self->drawDistance = 70;
    return 1;
}
