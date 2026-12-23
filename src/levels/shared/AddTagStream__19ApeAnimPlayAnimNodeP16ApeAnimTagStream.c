/* AddTagStream__19ApeAnimPlayAnimNodeP16ApeAnimTagStream -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a tag stream instance for a play node and appends it to the
 * node's instance list. The instance free list is created on first use.
 */

typedef struct ApeLList {
    void *head;                   /* 0x00 */
    void *tail;                   /* 0x04 */
    int count;                    /* 0x08 */
} ApeLList;

typedef struct ApeFreeList {
    ApeLList used;                /* 0x00 */
    ApeLList free;                /* 0x0C */
    ApeLList blocks;              /* 0x18 */
    int field_24;                 /* 0x24 */
    char pad_28[0x0C];
    const char *name;             /* 0x34 */
    const void *vtable;           /* 0x38 */
} ApeFreeList;

typedef struct VEntry {
    short delta;
    short index;
    int (*fn)(void *self);
} VEntry;

typedef struct ApeAnimTreeNode {
    char pad_00[0x04];
    struct ApeAnimTreeNode *parent; /* 0x04 */
    char pad_08[0x1C];
    VEntry *vtable;               /* 0x24 */
    char pad_28[0x48];
    void *field_70;               /* 0x70, compositor nodes only */
} ApeAnimTreeNode;

typedef struct ApeTArray {
    void **items;                 /* 0x00 */
    unsigned short count;         /* 0x04 */
    unsigned short capacity;      /* 0x06 */
} ApeTArray;

typedef struct ApeAnimPlayAnimNode {
    char pad_00[0x04];
    char node[0x40];              /* 0x04, ApeAnimTreeNode part */
    ApeTArray instances;          /* 0x44 */
} ApeAnimPlayAnimNode;

typedef struct ApeAnimStreamInstanceTag {
    char pad_00[0x04];
    int field_04;                 /* 0x04 */
    char pad_08[0x08];
    void *field_10;               /* 0x10 */
    ApeAnimPlayAnimNode *owner;   /* 0x14 */
    void *stream;                 /* 0x18 */
} ApeAnimStreamInstanceTag;

#define COMPOSITOR_TYPE 0x652C7E4A

extern ApeFreeList *_24ApeAnimStreamInstanceTag$s_pAllocator;
extern unsigned char _vt$11ApeFreeList[];
extern unsigned char _vt$t12ApeTFreeList1Z24ApeAnimStreamInstanceTag[];
extern short D_FE_002253E2;
extern char D_FE_0012E158[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Reset__8ApeLList(ApeLList *self);
extern void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern ApeAnimStreamInstanceTag *New__t12ApeTFreeList1Z24ApeAnimStreamInstanceTag(ApeFreeList *self);
extern void Append__t9ApeTArray1ZP21ApeAnimStreamInstanceRCP21ApeAnimStreamInstance(ApeTArray *self, ApeAnimStreamInstanceTag *const *item);

static __inline__ void ApeFreeList_ctor(ApeFreeList *list, const char *name)
{
    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->used);
    Reset__8ApeLList(&list->free);
    Reset__8ApeLList(&list->blocks);
    list->name = name;
    list->field_24 = 0;
}

static __inline__ ApeAnimTreeNode *GetRoot(ApeAnimTreeNode *node)
{
    while (node->parent != 0) {
        node = node->parent;
    }
    return node;
}

static __inline__ int GetType(ApeAnimTreeNode *node)
{
    VEntry *e = &node->vtable[4];

    return e->fn((char *)node + e->delta);
}

static __inline__ ApeAnimStreamInstanceTag *NewInstance(void)
{
    if (_24ApeAnimStreamInstanceTag$s_pAllocator == 0) {
        int count = D_FE_002253E2 != 0 ? (D_FE_002253E2 > 0 ? D_FE_002253E2 : 0) : 64;
        ApeFreeList *list = _Alloc__6ApeMemUi10ApeMemPooli(0x3C, 0, 0x10);

        ApeFreeList_ctor(list, D_FE_0012E158);
        list->vtable = _vt$t12ApeTFreeList1Z24ApeAnimStreamInstanceTag;
        Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0x1C, count, 0, 0);
        _24ApeAnimStreamInstanceTag$s_pAllocator = list;
    }
    return New__t12ApeTFreeList1Z24ApeAnimStreamInstanceTag(_24ApeAnimStreamInstanceTag$s_pAllocator);
}

void AddTagStream__19ApeAnimPlayAnimNodeP16ApeAnimTagStream(ApeAnimPlayAnimNode *self, void *stream)
{
    ApeAnimStreamInstanceTag *instance = NewInstance();
    ApeAnimTreeNode *root;

    instance->field_04 = 0;
    instance->owner = self;
    root = GetRoot((ApeAnimTreeNode *)self->node);
    if (GetType(root) == COMPOSITOR_TYPE) {
        instance->field_10 = root->field_70;
        instance->stream = stream;
    }
    {
        ApeAnimStreamInstanceTag *item = instance;

        Append__t9ApeTArray1ZP21ApeAnimStreamInstanceRCP21ApeAnimStreamInstance(&self->instances, &item);
    }
}
