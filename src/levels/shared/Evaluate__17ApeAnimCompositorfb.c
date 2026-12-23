/* Evaluate__17ApeAnimCompositorfb -- 1048 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the animation tree and writes its channels and modifiers to the
 * instance. An instance of two object types that is not on screen only adds up the time,
 * except for one evaluation every few frames.
 */

/* One virtual method: the adjustment of the object pointer, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeSkeleton {
    char pad_00[0x28];
    unsigned long long field_28 : 56;       /* 0x28 */
    unsigned long long dirty : 1;
    unsigned long long field_2F : 7;
} ApeSkeleton;

typedef struct ApeInstance {
    unsigned int field_00 : 16;             /* 0x00 */
    unsigned int type : 6;
    unsigned int field_02 : 10;
    char pad_04[8];
    const VMethod *vtbl;                    /* 0x0C */
} ApeInstance;

typedef struct ApeAnimChannel ApeAnimChannel;

typedef struct ChannelArray {
    ApeAnimChannel **items;                 /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    char pad_08[0xC];
} ChannelArray;

struct ApeAnimChannel {
    char pad_00[0x10];
    ChannelArray siblings;                  /* 0x10 */
    char pad_24[8];
    const VMethod *vtbl;                    /* 0x2C */
};

typedef struct ApeAnimTreeNode {
    unsigned int label;                     /* 0x00 */
    struct ApeAnimTreeNode *parent;         /* 0x04 */
    char pad_08[0x1C];
    const VMethod *vtbl;                    /* 0x24 */
} ApeAnimTreeNode;

typedef struct NodeArray {
    ApeAnimTreeNode **items;                /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    char pad_08[0xC];
} NodeArray;

typedef struct ApeAnimCompositor {
    ApeAnimTreeNode node;                   /* 0x00 */
    char pad_28[0x48];
    ApeInstance *instance;                  /* 0x70 */
    char pad_74[0x20];
    ChannelArray channels;                  /* 0x94 */
    float skippedTime;                      /* 0xA8 */
    NodeArray modifiers;                    /* 0xAC */
    char pad_C0[4];
    unsigned char framesToSkip;             /* 0xC4 */
    unsigned char animateOffscreen;         /* 0xC5 */
    unsigned char field_C6;                 /* 0xC6 */
    unsigned char enabled;                  /* 0xC7 */
} ApeAnimCompositor;

/* The number of frames between two evaluations off screen; zero evaluates always. */
extern unsigned char D_FE_0022540A;

typedef struct ProfileBarHolder {
    void *bar;                              /* 0x00 */
} ProfileBarHolder;

extern ProfileBarHolder _15ApeAnimTreeNode$s_profileBar;

extern int QueryRendered__C11ApeInstance(const ApeInstance *self);
extern void Evaluate__15ApeAnimTreeNodef(ApeAnimTreeNode *self, float dt);
extern void Dirty__6ApeObj(ApeInstance *self);

#define OBJ_TYPE_6 6
#define OBJ_TYPE_8 8

/* Calls virtual method N of an object. */
#define VTHIS(obj, n) ((char *)(obj) + (obj)->vtbl[n].delta)
#define VCALL0(obj, n) ((obj)->vtbl[n].func(VTHIS(obj, n)))
#define VCALLF(obj, n, f) (((void (*)(void *, float))(obj)->vtbl[n].func)(VTHIS(obj, n), f))
#define GetSkeleton(inst) (((ApeSkeleton *(*)())(inst)->vtbl[7].func)(VTHIS(inst, 7)))

static __inline__ void ProfileBegin(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

static __inline__ void ProfileEnd(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

static __inline__ int GetObjType(const ApeInstance *obj)
{
    return obj->type;
}

static __inline__ unsigned int ChannelCount(const ChannelArray *self)
{
    return self->count;
}

static __inline__ ApeAnimChannel **ChannelAt(const ChannelArray *self, unsigned int i)
{
    return &self->items[i];
}

static __inline__ unsigned int NodeCount(const NodeArray *self)
{
    return self->count;
}

static __inline__ ApeAnimTreeNode **NodeAt(const NodeArray *self, unsigned int i)
{
    return &self->items[i];
}

static __inline__ unsigned char Min(unsigned char a, unsigned char b)
{
    return a > b ? b : a;
}

/* Counts the skipped frames down; true when an evaluation is due. */
static __inline__ unsigned char IsDue(ApeAnimCompositor *self)
{
    unsigned char interval = D_FE_0022540A;
    unsigned char elapsed = 1;
    int left;

    if (interval == 0)
        return 1;
    left = self->framesToSkip - Min(interval, elapsed);
    if (left >= 0) {
        self->framesToSkip = left;
        return 0;
    }
    self->framesToSkip = interval + left;
    return 1;
}

static __inline__ void DirtyInstance(ApeAnimCompositor *self)
{
    Dirty__6ApeObj(self->instance);
    if (GetSkeleton(self->instance) != 0)
        GetSkeleton(self->instance)->dirty = 1;
}

/* Lets every channel and its siblings write their values. */
static __inline__ void WriteChannels(ApeAnimCompositor *self)
{
    unsigned int i;

    for (i = 0; i < ChannelCount(&self->channels); i++) {
        unsigned int j;

        VCALL0((*ChannelAt(&self->channels, i)), 9);
        for (j = 0; j < ChannelCount(&(*ChannelAt(&self->channels, i))->siblings); j++)
            VCALL0((*ChannelAt(&(*ChannelAt(&self->channels, i))->siblings, j)), 9);
    }
}

static __inline__ void ApplyModifiers(ApeAnimCompositor *self, float dt)
{
    unsigned int i;

    for (i = 0; i < NodeCount(&self->modifiers); i++) {
        VCALLF((*NodeAt(&self->modifiers, i)), 7, dt);
        DirtyInstance(self);
    }
}

void Evaluate__17ApeAnimCompositorfb(ApeAnimCompositor *self, float dt, int force)
{
    if (!self->enabled)
        return;

    if (self->node.parent == 0 && !self->field_C6
        && (GetObjType(self->instance) == OBJ_TYPE_6 || GetObjType(self->instance) == OBJ_TYPE_8)
        && !self->animateOffscreen && !QueryRendered__C11ApeInstance(self->instance) && !force && !IsDue(self)) {
        self->skippedTime += dt;
        VCALLF(&self->node, 6, dt);
        return;
    }

    self->skippedTime = 0.0f;
    ProfileBegin();

    if (self->node.parent == 0 && !self->field_C6) {
        unsigned int i;

        for (i = 0; i < ChannelCount(&self->channels); i++) {
            unsigned int j;

            VCALL0((*ChannelAt(&self->channels, i)), 19);
            for (j = 0; j < ChannelCount(&(*ChannelAt(&self->channels, i))->siblings); j++)
                VCALL0((*ChannelAt(&(*ChannelAt(&self->channels, i))->siblings, j)), 19);
        }
    }

    Evaluate__15ApeAnimTreeNodef(&self->node, dt);
    WriteChannels(self);
    DirtyInstance(self);
    ApplyModifiers(self, dt);
    VCALL0(&self->node, 16);
    ProfileEnd();
}
