/* FreeAllLibraries__19ApeAnimationLibrary -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the animation libraries held in the static library map one at a
 * time, re-sorting the map after each removal, until the map is empty.
 */

struct MapEntry {
    unsigned int key;            /* 0x00 */
    void *value;                 /* 0x04 */
};

/* Sorted key/value map used for the animation library table. */
struct AnimLibMap {
    unsigned short count;        /* 0x00 */
    unsigned short capacity;     /* 0x02 */
    unsigned char pad_04[0x0C];  /* 0x04 */
    struct MapEntry *items;      /* 0x10 */
    unsigned char pad_14[0x08];  /* 0x14 */
    int index;                   /* 0x1C */
};

extern struct AnimLibMap _19ApeAnimationLibrary$m_library;

extern void FreeAnimationLibrary__19ApeAnimationLibraryUi(unsigned int key);
extern void Sort__t10ApeTBinMap2ZUiZP19ApeAnimationLibrary(struct AnimLibMap *map);

static __inline__ void First(struct AnimLibMap *map)
{
    map->index = 0;
    Sort__t10ApeTBinMap2ZUiZP19ApeAnimationLibrary(map);
}

static __inline__ int AtEnd(const struct AnimLibMap *map)
{
    return map->index >= map->count;
}

static __inline__ unsigned int CurrentKey(const struct AnimLibMap *map)
{
    return map->items[map->index].key;
}

void FreeAllLibraries__19ApeAnimationLibrary(void)
{
    for (First(&_19ApeAnimationLibrary$m_library); !AtEnd(&_19ApeAnimationLibrary$m_library);
         First(&_19ApeAnimationLibrary$m_library)) {
        FreeAnimationLibrary__19ApeAnimationLibraryUi(CurrentKey(&_19ApeAnimationLibrary$m_library));
    }
}
