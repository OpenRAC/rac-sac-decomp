/* GetAnimationLibrary__19ApeAnimationLibraryUi -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds the animation library with a name, and creates an empty one when there is none.
 *
 * The retail code also keeps the other bits of the flag word of the new map as the
 * memory held them.
 */

typedef struct ApeAnimationLibrary ApeAnimationLibrary;

typedef struct MapEntry {
    unsigned int key;               /* 0x00 */
    ApeAnimationLibrary *value;     /* 0x04 */
} MapEntry;

typedef struct ApeTBinMapBase {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    MapEntry *items;                /* 0x10 */
    unsigned int fixed : 1;         /* 0x14 */
    int field_18;                   /* 0x18 */
} ApeTBinMapBase;

typedef struct BinMap {
    ApeTBinMapBase base;            /* 0x00 */
    int cursor;                     /* 0x1C */
} BinMap;

struct ApeAnimationLibrary {
    unsigned int hash;              /* 0x00 */
    BinMap motions;                 /* 0x04 */
    void *buffer;                   /* 0x24 */
    unsigned int bufferSize;        /* 0x28 */
};

extern BinMap _19ApeAnimationLibrary$m_library;
extern const char D_FE_0012E228[];
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(BinMap *self, const unsigned int *key, int *index);
extern void Add__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiP19ApeAnimationLibrary(BinMap *self, const unsigned int *key, ApeAnimationLibrary *value);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeTBinMapBase *map);

static __inline__ unsigned char Contains(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->cursor);

    if (index < 0)
        return 0;
    map->cursor = index;
    return 1;
}

static __inline__ ApeAnimationLibrary *Get(BinMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(map, key, &map->cursor);

    if (index == -1)
        return 0;
    map->cursor = index;
    return map->base.items[index].value;
}

static __inline__ void ConstructMapBase(ApeTBinMapBase *self, const void *vtable, int itemSize)
{
    self->count = 0;
    self->capacity = 0;
    self->itemSize = itemSize;
    self->field_08 = 0;
    self->items = 0;
    self->fixed = 0;
    self->field_18 = 0;
    self->vtable = vtable;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(self);
}

static __inline__ void ConstructMap(BinMap *self, const void *vtable)
{
    ConstructMapBase(&self->base, vtable, 8);
    self->cursor = 0;
}

static __inline__ ApeAnimationLibrary *CreateLibrary(void)
{
    ApeAnimationLibrary *library = _Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeAnimationLibrary), 0, 16);

    ConstructMap(&library->motions, D_FE_0012E228);
    library->buffer = 0;
    library->bufferSize = 0;
    return library;
}

ApeAnimationLibrary *GetAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash)
{
    if (!Contains(&_19ApeAnimationLibrary$m_library, &hash)) {
        ApeAnimationLibrary *library = CreateLibrary();

        Add__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiP19ApeAnimationLibrary(&_19ApeAnimationLibrary$m_library, &hash, library);
        library->hash = hash;
    }
    return Get(&_19ApeAnimationLibrary$m_library, &hash);
}
