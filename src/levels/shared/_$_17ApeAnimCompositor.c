/* _$_17ApeAnimCompositor -- 716 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the animation compositor: destroys its nodes, releases its
 * channels, points the animated objects back at the unit matrix, frees the
 * matrix block and tears down the maps and arrays. A deleting destructor also
 * hands the object back to the class allocator.
 */

typedef unsigned int u32;
typedef unsigned short u16;

typedef struct VtEntry {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*fn)();                           /* 0x04 */
} VtEntry;

typedef struct AnimAllocator {
    char pad_00[0x38];
    VtEntry *vtable;                        /* 0x38 */
} AnimAllocator;

typedef struct ApeAnimTreeNode {
    char pad_00[0x24];
    VtEntry *vtable;                        /* 0x24 */
} ApeAnimTreeNode;

typedef struct ApeAnimChannel {
    char pad_00[0x2C];
    VtEntry *vtable;                        /* 0x2C */
} ApeAnimChannel;

struct ApeAnimMtx;

typedef struct ApeObj {
    char pad_00[0xA0];
    struct ApeAnimMtx *animMtx;             /* 0xA0 */
} ApeObj;

typedef struct ApeArrayBase {
    void **items;                           /* 0x00 */
    u16 count;                              /* 0x04 */
    char pad_06[0xE];
} ApeArrayBase;

typedef struct BinMapEntry {
    void *key;                              /* 0x00 */
    void *value;                            /* 0x04 */
} BinMapEntry;

typedef struct BinMap {
    u16 count;                              /* 0x00 */
    u16 capacity;                           /* 0x02 */
    char pad_04[0xC];
    BinMapEntry *entries;                   /* 0x10 */
    char pad_14[0x8];
    int current;                            /* 0x1C */
} BinMap;

typedef struct ApeAnimCompositor {
    char pad_00[0x4];
    struct ApeAnimCompositor *owner;        /* 0x04 */
    char pad_08[0x1C];
    const void *vtable;                     /* 0x24 */
    char pad_28[0x4];
    void *matrices;                         /* 0x2C */
    BinMap objects;                         /* 0x30 */
    BinMap labels;                          /* 0x50 */
    char pad_70[0x4];
    BinMap map_74;                          /* 0x74 */
    ApeArrayBase channels;                  /* 0x94 */
    char pad_A8[0x4];
    ApeArrayBase nodes;                     /* 0xAC */
    u32 matricesSize;                       /* 0xC0 */
    char pad_C4[0x2];
    unsigned char isShared;                 /* 0xC6 */
} ApeAnimCompositor;

extern const char _vt$17ApeAnimCompositor[];
/* The static profiler bar of the node class. */
typedef struct ProfileBarRef {
    void *bar;                              /* 0x00 */
} ProfileBarRef;

extern ProfileBarRef _15ApeAnimTreeNode$s_profileBar;
extern struct ApeAnimMtx _6ApeObj$s_unitAnimMtx;
extern void Sort__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtx(BinMap *self);
extern void Delete__t9ApeTArray1ZP14ApeAnimChanneli(ApeArrayBase *self, int index);
extern void BucketFree__6ApeMemPvUi(void *block, u32 size);
extern void Destroy__12ApeArrayBase(ApeArrayBase *self);
extern void Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(BinMap *map);
extern void _$_15ApeAnimTreeNode(ApeAnimCompositor *self, int flags);
extern AnimAllocator *GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96(void);

static __inline__ void ProfileBegin(void)
{
    if (_15ApeAnimTreeNode$s_profileBar.bar == 0)
        _15ApeAnimTreeNode$s_profileBar.bar = 0;
}

static __inline__ int Count(const ApeArrayBase *array) { return array->count; }
static __inline__ void **At(ApeArrayBase *array, int index) { return &array->items[index]; }
static __inline__ void First(BinMap *map)
{
    map->current = 0;
    Sort__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtx(map);
}
static __inline__ int IsDone(const BinMap *map) { return !(map->current < map->count); }
static __inline__ void Next(BinMap *map)
{
    if (map->current < map->count)
        map->current++;
}
static __inline__ ApeObj *CurrentKey(BinMap *map)
{
    ApeObj *key = map->entries[map->current].key;

    if (map->current < map->count)
        Sort__t10ApeTBinMap2ZP6ApeObjZP10ApeAnimMtx(map);
    return key;
}

static __inline__ void DestroyMap(BinMap *map)
{
    u32 size = map->capacity * sizeof(BinMapEntry);

    if (map->entries != 0) {
        BucketFree__6ApeMemPvUi(map->entries, size);
        map->entries = 0;
    }
    Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

void _$_17ApeAnimCompositor(ApeAnimCompositor *self, int flags)
{
    u32 i;

    self->vtable = _vt$17ApeAnimCompositor;
    ProfileBegin();

    for (i = 0; i < Count(&self->nodes); i++) {
        ApeAnimTreeNode *node = *At(&self->nodes, i);

        if (node != 0)
            node->vtable[2].fn((char *)node + node->vtable[2].delta, 3);
    }

    while (Count(&self->channels) != 0) {
        ApeAnimChannel *channel = *At(&self->channels, Count(&self->channels) - 1);

        if (self->owner == 0 && self->isShared == 0)
            channel->vtable[18].fn((char *)channel + channel->vtable[18].delta);
        Delete__t9ApeTArray1ZP14ApeAnimChanneli(&self->channels, Count(&self->channels) - 1);
    }

    if (self->owner == 0) {
        for (First(&self->objects); !IsDone(&self->objects); Next(&self->objects))
            CurrentKey(&self->objects)->animMtx = &_6ApeObj$s_unitAnimMtx;
        if (self->matrices != 0)
            BucketFree__6ApeMemPvUi(self->matrices, self->matricesSize);
    }
    self->matrices = 0;
    ProfileBegin();

    Destroy__12ApeArrayBase(&self->nodes);
    Destroy__12ApeArrayBase(&self->channels);
    DestroyMap(&self->map_74);
    DestroyMap(&self->labels);
    DestroyMap(&self->objects);
    _$_15ApeAnimTreeNode(self, 0);
    if (flags & 1) {
        AnimAllocator *alloc = GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96();

        alloc->vtable[4].fn((char *)alloc + alloc->vtable[4].delta, self);
    }
}
