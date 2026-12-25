/* RenameAnimationLibrary__19ApeAnimationLibraryUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers an existing animation library under a new hash; returns whether the old
 * hash was known. The old hash is looked up twice, once to test for the library and once
 * to get it.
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
extern void Add__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiP19ApeAnimationLibrary(BinMap *self, const unsigned int *key, ApeAnimationLibrary *value);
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

int RenameAnimationLibrary__19ApeAnimationLibraryUiUi(unsigned int oldHash, unsigned int newHash)
{
    ApeAnimationLibrary *library;

    if (!Contains(&_19ApeAnimationLibrary$m_library, &oldHash))
        return 0;
    library = Get(&_19ApeAnimationLibrary$m_library, &oldHash);
    library->hash = newHash;
    Remove__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUi(&_19ApeAnimationLibrary$m_library, &oldHash);
    Add__t10ApeTBinMap2ZUiZP19ApeAnimationLibraryRCUiP19ApeAnimationLibrary(
        &_19ApeAnimationLibrary$m_library, &newHash, library);
    return 1;
}
