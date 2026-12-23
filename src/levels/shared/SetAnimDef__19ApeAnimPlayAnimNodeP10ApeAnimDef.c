/* SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef -- 1788 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Binds an animation definition to the node: every track is matched with the
 * channel of the same object and gets a stream instance. When all tracks drive
 * one object and the node has a single channel, no search is needed.
 */

#define KEY_TYPE_SCALE      0x04B1112A
#define KEY_TYPE_OLD        0x87208BC1
#define KEY_TYPE_NEW        0x0026DD0A

typedef struct ApeLList {
    void *head;                 /* 0x00 */
    void *tail;                 /* 0x04 */
    int count;                  /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;              /* 0x00 */
    ApeLList free;              /* 0x0C */
    ApeLList blocks;            /* 0x18 */
    int field_24;               /* 0x24 */
    char pad_28[0x0C];
    const char *name;           /* 0x34 */
    unsigned char *vtable;      /* 0x38 */
} ApeFreeList;

typedef struct AglGlobals {
    char pad_00[0x8A];
    short maxAnimStreams;       /* 0x8A */
} AglGlobals;

typedef struct ApeAnimChannel ApeAnimChannel;

typedef struct ApeAnimChannelVtable {
    char pad_00[0x30];
    short findDelta;            /* 0x30 */
    short findIndex;
    ApeAnimChannel *(*findChannel)(void *self, unsigned int type);  /* 0x34 */
} ApeAnimChannelVtable;

struct ApeAnimChannel {
    char pad_00[0x24];
    unsigned int objectId;      /* 0x24 */
    char pad_28[4];
    ApeAnimChannelVtable *vtable;   /* 0x2C */
};

typedef struct ApeAnimTreeNodeVtable {
    char pad_00[0x40];
    short getNumChannelsDelta;  /* 0x40 */
    short getNumChannelsIndex;
    int (*getNumChannels)(void *self);      /* 0x44 */
    short getChannelDelta;      /* 0x48 */
    short getChannelIndex;
    ApeAnimChannel *(*getChannel)(void *self, int index);   /* 0x4C */
} ApeAnimTreeNodeVtable;

typedef struct ApeAnimTreeNode ApeAnimTreeNode;

struct ApeAnimTreeNode {
    int field_00;               /* 0x00 */
    ApeAnimTreeNode *parent;    /* 0x04 */
    char pad_08[0x1C];
    ApeAnimTreeNodeVtable *vtable;  /* 0x24 */
};

typedef struct ApeAnimKeyStream {
    char pad_00[8];
    unsigned int objectId;      /* 0x08 */
    unsigned int type;          /* 0x0C */
    char pad_10[0x0C];
} ApeAnimKeyStream;

typedef struct ApeAnimDef {
    char pad_00[4];
    unsigned int streamCount;   /* 0x04 */
    char pad_08[4];
    ApeAnimKeyStream *streams;  /* 0x0C */
} ApeAnimDef;

typedef struct ApeAnimStreamInstance {
    ApeAnimChannel *channel;    /* 0x00 */
    int key;                    /* 0x04 */
    ApeAnimKeyStream *stream;   /* 0x08 */
} ApeAnimStreamInstance;

typedef struct StreamInstanceArray {
    ApeAnimStreamInstance **items;  /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
} StreamInstanceArray;

typedef struct ApeAnimPlayAnimNode {
    int field_00;               /* 0x00 */
    ApeAnimTreeNode node;       /* 0x04 */
    char pad_2C[0x14];
    ApeAnimDef *animDef;        /* 0x40 */
    StreamInstanceArray instances;  /* 0x44 */
} ApeAnimPlayAnimNode;

extern AglGlobals gaglGlobals;
extern ApeFreeList *_21ApeAnimStreamInstance$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z21ApeAnimStreamInstance[];
extern const char D_FE_0012E0F8[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeAnimStreamInstance *New__t12ApeTFreeList1Z21ApeAnimStreamInstance(ApeFreeList *self);
extern int Append__t9ApeTArray1ZP21ApeAnimStreamInstanceRCP21ApeAnimStreamInstance(StreamInstanceArray *self, ApeAnimStreamInstance *const *value);
extern void Grow__12ApeArrayBaseUi(StreamInstanceArray *self, unsigned int capacity);
extern void AddScaleChannel__17ApeAnimCompositorP14ApeAnimChannel(void *self, ApeAnimChannel *channel);

typedef struct ApeAnimStreamInstancePtr {
    ApeAnimStreamInstance *instance;
} ApeAnimStreamInstancePtr;

static __inline__ int GetNumChannels(ApeAnimPlayAnimNode *self)
{
    ApeAnimTreeNode *node = &self->node;

    return self->node.vtable->getNumChannels((char *)node + self->node.vtable->getNumChannelsDelta);
}

static __inline__ ApeAnimChannel *GetChannel(ApeAnimPlayAnimNode *self, int index)
{
    ApeAnimTreeNode *node = &self->node;

    return self->node.vtable->getChannel((char *)node + self->node.vtable->getChannelDelta, index);
}

static __inline__ ApeAnimChannel *FindChannel(ApeAnimChannel *channel, unsigned int type)
{
    return channel->vtable->findChannel((char *)channel + channel->vtable->findDelta, type);
}

static __inline__ unsigned int GetObjectId(ApeAnimKeyStream *stream)
{
    return stream->objectId;
}

static __inline__ void ReplaceType(ApeAnimKeyStream *stream, unsigned int from, unsigned int to)
{
    if (stream->type == from)
        stream->type = to;
}

/* The compositor is the root of the tree. */
static __inline__ ApeAnimTreeNode *GetRoot(ApeAnimTreeNode *node)
{
    while (node->parent != 0)
        node = node->parent;
    return node;
}

static __inline__ void InitFreeList(ApeFreeList *list)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
}

static __inline__ void ConstructFreeList(ApeFreeList *list, unsigned int count, const char *name)
{
    InitFreeList(list);
    list->vtable = _vt$t12ApeTFreeList1Z21ApeAnimStreamInstance;
    list->field_24 = 0;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x10, count, 0, 0);
}

static __inline__ int GetMaxStreams(void)
{
    if (gaglGlobals.maxAnimStreams != 0)
        return gaglGlobals.maxAnimStreams > 0 ? gaglGlobals.maxAnimStreams : 0;
    return 1000;
}

static __inline__ void ResetKey(ApeAnimStreamInstance *instance)
{
    instance->key = 0;
}

static __inline__ void SetStream(ApeAnimStreamInstance *instance, ApeAnimKeyStream *stream)
{
    instance->stream = stream;
}

static __inline__ void SetChannel(ApeAnimStreamInstance *instance, ApeAnimChannel *channel)
{
    instance->channel = channel;
}

/* Takes an instance from the free list of the class, created on first use. */
static __inline__ ApeAnimStreamInstance *NewStreamInstance(void)
{
    if (_21ApeAnimStreamInstance$s_pAllocator == 0) {
        int count = GetMaxStreams();
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeFreeList), 0, 16);

        ConstructFreeList(list, count, D_FE_0012E0F8);
        _21ApeAnimStreamInstance$s_pAllocator = list;
    }
    return New__t12ApeTFreeList1Z21ApeAnimStreamInstance(_21ApeAnimStreamInstance$s_pAllocator);
}


void SetAnimDef__19ApeAnimPlayAnimNodeP10ApeAnimDef(ApeAnimPlayAnimNode *self, ApeAnimDef *def)
{
    unsigned int i;
    int index;
    int count;
    ApeAnimChannel *channel;

    if (GetNumChannels(self) == 0)
        return;

    if (GetNumChannels(self) == 1 && def->streamCount != 0) {
        int single = 1;
        unsigned int objectId = def->streams[0].objectId;

        for (i = 1; i < def->streamCount; i++) {
            if (def->streams[i].objectId != objectId) {
                single = 0;
                break;
            }
        }
        if (single) {
            self->animDef = def;
            for (i = 0; i < def->streamCount; i++) {
                ApeAnimKeyStream *stream = &def->streams[i];

                GetChannel(self, 0);
                channel = FindChannel(GetChannel(self, 0), stream->type);
                if (channel != 0) {
                    ApeAnimStreamInstancePtr entry;

                    entry.instance = NewStreamInstance();
                    ResetKey(entry.instance);
                    SetStream(entry.instance, stream);
                    SetChannel(entry.instance, channel);
                    Append__t9ApeTArray1ZP21ApeAnimStreamInstanceRCP21ApeAnimStreamInstance(&self->instances, &entry.instance);
                } else if (stream->type == KEY_TYPE_SCALE) {
                    AddScaleChannel__17ApeAnimCompositorP14ApeAnimChannel(GetRoot(&self->node), GetChannel(self, 0));
                }
            }
            return;
        }
    }

    count = 0;
    index = 0;
    for (i = 0; i < def->streamCount; i++) {
        ApeAnimKeyStream *stream = &def->streams[i];

        GetChannel(self, index);
        ReplaceType(stream, KEY_TYPE_OLD, KEY_TYPE_NEW);
        while (GetObjectId(stream) > GetChannel(self, index)->objectId) {
            index++;
            if (index >= GetNumChannels(self))
                break;
            GetChannel(self, index);
        }
        if (index >= GetNumChannels(self))
            break;
        if (GetObjectId(stream) == GetChannel(self, index)->objectId) {
            if (FindChannel(GetChannel(self, index), stream->type) != 0) {
                count++;
            } else if (stream->type == KEY_TYPE_SCALE) {
                AddScaleChannel__17ApeAnimCompositorP14ApeAnimChannel(GetRoot(&self->node), GetChannel(self, index));
                count++;
            }
        }
    }

    if (count > 0)
        Grow__12ApeArrayBaseUi(&self->instances, count);

    index = 0;
    for (i = 0; i < def->streamCount; i++) {
        ApeAnimKeyStream *stream = &def->streams[i];

        GetChannel(self, index);
        while (GetObjectId(stream) > GetChannel(self, index)->objectId) {
            index++;
            if (index >= GetNumChannels(self))
                break;
            GetChannel(self, index);
        }
        if (index >= GetNumChannels(self))
            break;
        if (GetObjectId(stream) == GetChannel(self, index)->objectId) {
            channel = FindChannel(GetChannel(self, index), stream->type);

            if (channel != 0) {
                ApeAnimStreamInstancePtr entry;

                entry.instance = NewStreamInstance();
                ResetKey(entry.instance);
                SetStream(entry.instance, stream);
                SetChannel(entry.instance, channel);
                Append__t9ApeTArray1ZP21ApeAnimStreamInstanceRCP21ApeAnimStreamInstance(&self->instances, &entry.instance);
            }
        }
    }
    self->animDef = def;
}
