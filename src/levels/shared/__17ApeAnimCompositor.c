/* __17ApeAnimCompositor -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor: builds the tree node base, the empty maps and arrays of the
 * compositor, and picks its slot in the load balancing of updates.
 */

typedef struct ApeTArray {
    void *items;                    /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    void *allocator;                /* 0x08 */
    short itemSize;                 /* 0x0C */
    int flags;                      /* 0x10 */
} ApeTArray;

typedef struct ApeTBinMapBase {
    short count;                    /* 0x00 */
    short capacity;                 /* 0x02 */
    short elemSize;                 /* 0x04 */
    void *data;                     /* 0x08 */
    const void *vtable;             /* 0x0C */
    int field_10;                   /* 0x10 */
    int flags;                      /* 0x14 */
    int field_18;                   /* 0x18 */
} ApeTBinMapBase;

typedef struct ApeTBinMap {
    ApeTBinMapBase base;            /* 0x00 */
    int field_1C;                   /* 0x1C */
} ApeTBinMap;

typedef struct ApeAnimCompositor {
    void *parent;                   /* 0x00 */
    int flags;                      /* 0x04 */
    ApeTBinMap *channelMap;         /* 0x08 */
    ApeTArray children;             /* 0x0C */
    ApeTArray *channelList;         /* 0x20 */
    const void *vtable;             /* 0x24 */
    int field_28;                   /* 0x28 */
    void *animMtx;                  /* 0x2C */
    ApeTBinMap map_30;              /* 0x30 */
    ApeTBinMap labels;              /* 0x50 */
    void *field_70;                 /* 0x70 */
    ApeTBinMap channels;            /* 0x74 */
    ApeTArray channelArray;         /* 0x94 */
    void *field_A8;                 /* 0xA8 */
    ApeTArray array_AC;             /* 0xAC */
    char pad_C0[4];
    unsigned char balanceSlot;      /* 0xC4 */
    unsigned char field_C5;         /* 0xC5 */
    unsigned char flag_C6;          /* 0xC6 */
    unsigned char flag_C7;          /* 0xC7 */
} ApeAnimCompositor;

extern const char _vt$15ApeAnimTreeNode[];
extern const char _vt$17ApeAnimCompositor[];
extern const char D_FE_0012E390[];
extern const char D_FE_0012E3F0[];
extern const char D_FE_0012E458[];
extern unsigned char D_FE_0022540A;     /* number of load balancing slots */

extern void Create__12ApeArrayBaseUiP12ApeAllocatorb(ApeTArray *self, unsigned int capacity,
                                                     void *allocator, int fixedSize);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map);
extern void *__t17ApeLoadBalanceCnt1Z17ApeAnimCompositor(unsigned char *self);

static __inline__ void InitArray(ApeTArray *self)
{
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->allocator = 0;
    self->flags = 0;
    self->itemSize = 4;
}

static __inline__ void CreateArray(ApeTArray *self)
{
    InitArray(self);
    Create__12ApeArrayBaseUiP12ApeAllocatorb(self, 0, 0, 0);
}

static __inline__ void CreateTreeNode(ApeAnimCompositor *self)
{
    self->vtable = _vt$15ApeAnimTreeNode;
    self->parent = 0;
    self->flags = 0;
    self->channelMap = 0;
    CreateArray(&self->children);
    self->channelList = 0;
}

static __inline__ void ConstructMap(ApeTBinMap *map, const void *vtable)
{
    map->base.count = 0;
    map->base.capacity = 0;
    map->base.elemSize = 8;
    map->base.flags &= ~1;
    map->base.data = 0;
    map->base.field_10 = 0;
    map->base.field_18 = 0;
    map->base.vtable = vtable;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(&map->base);
    map->field_1C = 0;
}

ApeAnimCompositor *__17ApeAnimCompositor(ApeAnimCompositor *self)
{
    unsigned char slots;

    CreateTreeNode(self);
    self->animMtx = 0;
    self->vtable = _vt$17ApeAnimCompositor;
    ConstructMap(&self->map_30, D_FE_0012E390);
    ConstructMap(&self->labels, D_FE_0012E3F0);
    self->field_70 = 0;
    ConstructMap(&self->channels, D_FE_0012E458);
    CreateArray(&self->channelArray);
    self->field_A8 = 0;
    InitArray(&self->array_AC);
    __t17ApeLoadBalanceCnt1Z17ApeAnimCompositor(&self->balanceSlot);
    self->flag_C6 = 0;
    self->flag_C7 = 1;
    slots = D_FE_0022540A;
    if (slots > 1) {
        int slot = self->balanceSlot;

        self->balanceSlot = slot % slots;
    } else {
        self->balanceSlot = 0;
    }
    self->channelMap = &self->channels;
    self->channelList = &self->channelArray;
    return self;
}
