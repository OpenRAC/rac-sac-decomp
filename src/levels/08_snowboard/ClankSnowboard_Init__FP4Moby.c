/* ClankSnowboard_Init__FP4Moby -- 2328 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up Clank's snowboard: the common vehicle part, the three animation
 * instances of the board, the snow trail and spray, and the tree of
 * compositors that mixes the ground animations.
 */

/* The array of the engine. */
typedef struct ApeTArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    unsigned int size : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned int unk_08_31 : 1;
    unsigned short itemSize;        /* 0x0C */
    void *allocator;                /* 0x10 */
} ApeTArray;

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeAnimTreeNode {
    unsigned int label;             /* 0x00 */
    struct ApeAnimTreeNode *parent; /* 0x04 */
    void *instance;                 /* 0x08 */
    ApeTArray children;             /* 0x0C */
    int activeChild;                /* 0x20 */
    const VMethod *vtable;          /* 0x24 */
} ApeAnimTreeNode;

typedef struct LabelEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimTreeNode *value;         /* 0x04 */
} LabelEntry;

typedef struct LabelMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0xC];
    LabelEntry *items;              /* 0x10 */
    int flags;                      /* 0x14 */
    char pad_18[4];
    int lastIndex;                  /* 0x1C */
} LabelMap;

typedef struct ApeAnimCompositor {
    ApeAnimTreeNode node;           /* 0x00 */
    char pad_28[0x28];
    LabelMap labels;                /* 0x50 */
    void *instance;                 /* 0x70 */
} ApeAnimCompositor;

typedef struct ApeAnimMergeOperatorNode {
    ApeAnimTreeNode node;           /* 0x00 */
    ApeTArray weights;              /* 0x28 */
    unsigned char field_3C;         /* 0x3C */
} ApeAnimMergeOperatorNode;

typedef struct ANIM_Instance {
    char pad_00[8];
    float time;                     /* 0x08 */
    float weight;                   /* 0x0C */
    char pad_10[0x10];
} ANIM_Instance;

typedef struct VEC2 { float x, y; } VEC2;

typedef struct SOUND_HANDLE {
    unsigned int value;
} SOUND_HANDLE;

typedef struct SnowTrail { char data[0x1C]; } SnowTrail;

typedef struct SnowboardState {
    char pad_000[0xD0];
    const void *vehicleConfig;      /* 0x0D0 */
    char pad_0D4[0x1C];
    const VMethod *vtable;          /* 0x0F0 */
    float dashPos;                  /* 0x0F4 */
    float dashVel;                  /* 0x0F8 */
    ANIM_Instance idle;             /* 0x0FC */
    ANIM_Instance side;             /* 0x11C */
    ANIM_Instance front;            /* 0x13C */
    int anim;                       /* 0x15C */
    VEC2 mix;                       /* 0x160 */
    float mixSpeed;                 /* 0x168 */
    unsigned int dashing : 1;       /* 0x16C */
    unsigned int mixing : 1;
    unsigned int flag_2 : 1;
    unsigned int flag_3 : 1;
    unsigned int flag_4 : 1;
    unsigned int flags_5 : 27;
    int mines;                      /* 0x170 */
    int invulnerable;               /* 0x174 */
    char spray[8];                  /* 0x178 */
    SnowTrail trail;                /* 0x180 */
    SOUND_HANDLE slideSound;        /* 0x19C */
    ApeAnimMergeOperatorNode *groundBlend; /* 0x1A0 */
    ApeAnimMergeOperatorNode *frontBlend; /* 0x1A4 */
    ApeAnimMergeOperatorNode *sideBlend; /* 0x1A8 */
    ApeAnimCompositor *baseCompositor; /* 0x1AC */
    ApeAnimCompositor *idleCompositor; /* 0x1B0 */
    ApeAnimCompositor *frontCompositor; /* 0x1B4 */
    ApeAnimCompositor *sideCompositor; /* 0x1B8 */
    char *idleNode;                 /* 0x1BC */
    char *frontNode;                /* 0x1C0 */
    char *sideNode;                 /* 0x1C4 */
} SnowboardState;

typedef struct GDE_AnimationHeader GDE_AnimationHeader;
struct GDE_Animation;

typedef struct MobyForm {
    char pad_00[8];
    const GDE_AnimationHeader *anims; /* 0x08 */
    char pad_0C[0x28];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby Moby;

typedef struct ANIM_Mixer {
    ApeAnimCompositor *compositor;  /* 0x00 */
    char pad_04[0xA4];
    void (*specialAnimate)(Moby *moby, void *data); /* 0xA8 */
} ANIM_Mixer;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[3];
    ANIM_Mixer *mixer;              /* 0x48 */
    char pad_4C[0xC];
    SnowboardState *state;          /* 0x58 */
};

extern const VMethod _vt$21ClankSnowboardContent[];
extern const VMethod _vt$15ApeAnimTreeNode[];
extern const VMethod _vt$24ApeAnimMergeOperatorNode[];
extern SOUND_HANDLE G_invalidSoundHandle;
extern const char D_L08_001EFE80[];
extern const char D_L08_003218F8[];
extern const char D_L08_00224350[];
extern int ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig(Moby *self, const void *config);
extern void ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(const GDE_AnimationHeader *anims, unsigned int index, void *skeleton, ANIM_Instance *instance);
extern void ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(struct GDE_Animation *animation, ANIM_Instance *instance);
extern int MOBY_GetNumMobyAnimations__FPC4Moby(const Moby *moby);
extern void ClankSnowboard_SpecialAnimateCallback__FP4MobyPv(Moby *moby, void *data);
extern void SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(SnowTrail *trail, const void *config);
extern void SnowSpray_Reset__FP9SnowSpray(void *spray);
extern int FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(LabelMap *map, const unsigned int *key, int *index);
extern void Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(LabelMap *map, const unsigned int *key, ApeAnimTreeNode *node);
extern int Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(ApeTArray *self, ApeAnimTreeNode *const *value);
extern void RemoveLabel__17ApeAnimCompositorUi(ApeAnimCompositor *self, unsigned int label);
extern ApeAnimCompositor *CreateAnimCompositor__17ApeAnimCompositor(ApeAnimCompositor *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity, void *allocator, int clear);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimTreeNode *self, ApeAnimTreeNode *source);
extern unsigned int AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(ApeAnimMergeOperatorNode *self, ApeAnimTreeNode *node, float weight);
extern char *ClankSnowboard_SetMixCompositor__FP4MobyP17ApeAnimCompositorUif(Moby *moby, ApeAnimCompositor *compositor, unsigned int anim, float time);

/* The object pointer adjusted for virtual method n. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtable[n].delta)

static __inline__ ApeAnimTreeNode *Find(LabelMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiRi(map, key, &map->lastIndex);

    if (index == -1)
        return 0;
    map->lastIndex = index;
    return map->items[index].value;
}

static __inline__ ApeAnimTreeNode *FindNode(ApeAnimCompositor *self, unsigned int label)
{
    return Find(&self->labels, &label);
}

static __inline__ void AddLabel(ApeAnimCompositor *self, unsigned int label, ApeAnimTreeNode *node)
{
    RemoveLabel__17ApeAnimCompositorUi(self, label);
    Add__t10ApeTBinMap2ZUiZP15ApeAnimTreeNodeRCUiP15ApeAnimTreeNode(&self->labels, &label, node);
    node->label = label;
}

static __inline__ void AddChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child)
{
    Append__t9ApeTArray1ZP15ApeAnimTreeNodeRCP15ApeAnimTreeNode(&self->children, &child);
    if (child != 0)
        child->parent = self;
}

static __inline__ void RemoveChild(ApeAnimTreeNode *self, ApeAnimTreeNode *child, int destroy)
{
    self->vtable[5].func(VTHIS(self, 5), child, destroy);
}

static __inline__ unsigned int GetNumChildren(const ApeAnimTreeNode *self)
{
    return self->children.count;
}

static __inline__ ApeAnimTreeNode *const *GetItem(const ApeAnimTreeNode *self, unsigned int index)
{
    return &((ApeAnimTreeNode *const *)self->children.items)[index];
}

static __inline__ ApeAnimTreeNode *GetChild(const ApeAnimTreeNode *self, unsigned int index)
{
    return *GetItem(self, index);
}

static __inline__ void CreateArray(ApeTArray *self, unsigned int capacity)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->size = 0;
    self->clear = 0;
    self->unk_08_31 = 0;
    self->allocator = 0;
    self->itemSize = 4;
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, capacity, 0, 0);
}

static __inline__ void CreateTreeNode(ApeAnimTreeNode *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->label = 0;
    self->parent = 0;
    self->instance = 0;
    CreateArray(&self->children, 0);
    self->activeChild = 0;
}

static __inline__ ApeAnimMergeOperatorNode *CreateMergeOperatorNode(ApeAnimMergeOperatorNode *self)
{
    CreateTreeNode(&self->node);
    self->node.vtable = _vt$24ApeAnimMergeOperatorNode;
    CreateArray(&self->weights, 2);
    self->field_3C = 0;
    return self;
}

static __inline__ const MobyForm *GetForm(const Moby *moby)
{
    return &moby->type->forms[moby->form];
}

static __inline__ void Construct(SnowboardState *state)
{
    state->vtable = _vt$21ClankSnowboardContent;
}

/* Takes the animation off an instance and sets its time, if the moby has that many animations. */
static __inline__ void ResetInstance(Moby *moby, ANIM_Instance *instance, int anim, float time)
{
    if (anim < MOBY_GetNumMobyAnimations__FPC4Moby(moby)) {
        ANIM_SetInstanceAnimation__FP13GDE_AnimationP13ANIM_Instance(0, instance);
        instance->time = time;
    }
}

static __inline__ ApeAnimMergeOperatorNode *NewMergeOperatorNode(void)
{
    return CreateMergeOperatorNode(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeAnimMergeOperatorNode), 0, 0x10));
}

int ClankSnowboard_Init__FP4Moby(Moby *self)
{
    SnowboardState *state = self->state;
    const GDE_AnimationHeader *anims;

    if (state != 0)
        Construct(state);
    ClankVehicle_Init__FP4MobyPC18ClankVehicleConfig(self, D_L08_001EFE80);
    state->dashing = 0;
    state->mixing = 1;
    state->flag_3 = 0;
    state->flag_4 = 0;
    state->mines = 8;
    state->anim = 17;
    state->dashPos = 0.0f;
    state->dashVel = 0.0f;
    state->mix.x = 0.0f;
    state->mix.y = 0.0f;
    state->mixSpeed = 0.0f;
    state->slideSound = G_invalidSoundHandle;
    state->vehicleConfig = D_L08_003218F8;
    state->invulnerable = 0;

    anims = GetForm(self)->anims;
    ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(anims, -1, 0, &state->idle);
    ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(anims, -1, 0, &state->side);
    ANIM_CreateInstance__FPC19GDE_AnimationHeaderUiPP16GDE_SkeletonInfoP13ANIM_Instance(anims, -1, 0, &state->front);
    ResetInstance(self, &state->idle, 4, 0.0f);
    self->mixer->specialAnimate = ClankSnowboard_SpecialAnimateCallback__FP4MobyPv;
    SnowTrail_Init__FP9SnowTrailPC15SnowTrailConfig(&state->trail, D_L08_00224350);
    SnowSpray_Reset__FP9SnowSpray(state->spray);

    /* Each part of the mix has a compositor of its own under a label of the moby's
     * compositor. A new one takes over children of the moby's compositor; as in the retail
     * code the index goes up while each removal shortens the list, so only half of them move. */
    state->baseCompositor = (ApeAnimCompositor *)FindNode(self->mixer->compositor, 1);
    if (state->baseCompositor == 0) {
        unsigned int i;

        state->baseCompositor = CreateAnimCompositor__17ApeAnimCompositor(self->mixer->compositor);
        for (i = 0; i < GetNumChildren(&self->mixer->compositor->node); i++) {
            ApeAnimTreeNode *child = GetChild(&self->mixer->compositor->node, i);

            AddChild(&state->baseCompositor->node, child);
            RemoveChild(&self->mixer->compositor->node, child, 0);
        }
        AddLabel(self->mixer->compositor, 1, &state->baseCompositor->node);
    }
    state->idleCompositor = (ApeAnimCompositor *)FindNode(self->mixer->compositor, 2);
    if (state->idleCompositor == 0) {
        unsigned int i;

        state->idleCompositor = CreateAnimCompositor__17ApeAnimCompositor(self->mixer->compositor);
        for (i = 0; i < GetNumChildren(&self->mixer->compositor->node); i++) {
            ApeAnimTreeNode *child = GetChild(&self->mixer->compositor->node, i);

            AddChild(&state->idleCompositor->node, child);
            RemoveChild(&self->mixer->compositor->node, child, 0);
        }
        AddLabel(self->mixer->compositor, 2, &state->idleCompositor->node);
    }
    state->frontCompositor = (ApeAnimCompositor *)FindNode(self->mixer->compositor, 4);
    if (state->frontCompositor == 0) {
        unsigned int i;

        state->frontCompositor = CreateAnimCompositor__17ApeAnimCompositor(self->mixer->compositor);
        for (i = 0; i < GetNumChildren(&self->mixer->compositor->node); i++) {
            ApeAnimTreeNode *child = GetChild(&self->mixer->compositor->node, i);

            AddChild(&state->frontCompositor->node, child);
            RemoveChild(&self->mixer->compositor->node, child, 0);
        }
        AddLabel(self->mixer->compositor, 4, &state->frontCompositor->node);
    }
    state->sideCompositor = (ApeAnimCompositor *)FindNode(self->mixer->compositor, 3);
    if (state->sideCompositor == 0) {
        unsigned int i;

        state->sideCompositor = CreateAnimCompositor__17ApeAnimCompositor(self->mixer->compositor);
        for (i = 0; i < GetNumChildren(&self->mixer->compositor->node); i++) {
            ApeAnimTreeNode *child = GetChild(&self->mixer->compositor->node, i);

            AddChild(&state->sideCompositor->node, child);
            RemoveChild(&self->mixer->compositor->node, child, 0);
        }
        AddLabel(self->mixer->compositor, 3, &state->sideCompositor->node);
    }

    state->frontBlend = NewMergeOperatorNode();
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&state->frontBlend->node, &self->mixer->compositor->node);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->frontBlend, &state->idleCompositor->node, 1.0f);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->frontBlend, &state->frontCompositor->node, 0.0f);

    state->sideBlend = NewMergeOperatorNode();
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&state->sideBlend->node, &self->mixer->compositor->node);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->sideBlend, &state->frontBlend->node, 1.0f);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->sideBlend, &state->sideCompositor->node, 0.0f);

    state->groundBlend = NewMergeOperatorNode();
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(&state->groundBlend->node, &self->mixer->compositor->node);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->groundBlend, &state->baseCompositor->node, 0.0f);
    AddNode__24ApeAnimMergeOperatorNodeP15ApeAnimTreeNodef(state->groundBlend, &state->sideBlend->node, 1.0f);
    AddChild(&self->mixer->compositor->node, &state->groundBlend->node);

    state->idleNode = ClankSnowboard_SetMixCompositor__FP4MobyP17ApeAnimCompositorUif(self, state->idleCompositor, 4, 0.0f);
    state->frontNode = 0;
    state->sideNode = 0;
    return 1;
}
