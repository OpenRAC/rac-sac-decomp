/* FreeAnimationLibrary__19ApeAnimationLibraryUi -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the animation library registered under a hash, with all its motions, and
 * removes it from the library map. The hash is looked up twice, once to test for the
 * library and once to get it; the library is tested for null only after its motions were
 * freed, and the item pointer of its map is cleared just before the library is freed.
 */

typedef struct ApeAnimationLibrary ApeAnimationLibrary;

typedef struct {
    unsigned int key;               /* 0x00 */
    void *value;          /* 0x04 */
} MapEntry;

typedef struct {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    short itemSize;                 /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    MapEntry *items;                /* 0x10 */
    unsigned int flags;             /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} BinMap;

struct ApeAnimationLibrary {
    unsigned int hash;              /* 0x00 */
    BinMap motions;                 /* 0x04 */
    void *buffer;                   /* 0x24 */
    unsigned int bufferSize;        /* 0x28 */
};

extern BinMap _19ApeAnimationLibrary$m_library;

extern void Remove__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(BinMap *self, const unsigned int *key);
extern void FreeAllMotions__19ApeAnimationLibrary(ApeAnimationLibrary *self);
extern void BucketFree__6ApeMemPvUi(void *block, unsigned int size);
extern void Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(BinMap *map);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern int FindIndex__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiRi(BinMap *self, const unsigned int *key, int *index);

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
    return map->items[index].value;
}

static __inline__ void DestructMap(BinMap *map)
{
    unsigned int size = map->capacity * sizeof(MapEntry);

    if (map->items != 0) {
        BucketFree__6ApeMemPvUi(map->items, size);
        map->items = 0;
    }
    Unregister__13ApeTBinMapMgrP14ApeTBinMapBase(map);
}

static __inline__ void DestroyLibrary(ApeAnimationLibrary *library)
{
    if (library != 0) {
        if (library->buffer != 0)
            BucketFree__6ApeMemPvUi(library->buffer, library->bufferSize);
        DestructMap(&library->motions);
        _Free__6ApeMemPv10ApeMemPool(library, 0);
    }
}

void FreeAnimationLibrary__19ApeAnimationLibraryUi(unsigned int hash)
{
    if (Contains(&_19ApeAnimationLibrary$m_library, &hash)) {
        ApeAnimationLibrary *library = Get(&_19ApeAnimationLibrary$m_library, &hash);

        FreeAllMotions__19ApeAnimationLibrary(library);
        DestroyLibrary(library);
        Remove__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(&_19ApeAnimationLibrary$m_library, &hash);
    }
}
