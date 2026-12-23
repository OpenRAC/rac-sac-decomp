/* Reset__11ApeLevelDef -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the map of loaded level definitions, removes each entry by the hash
 * of its name and deletes it, then empties the map.
 */

typedef struct ApeLevelDef {
    char name[0x40];            /* 0x00 */
} ApeLevelDef;

struct MapEntry {
    unsigned int key;           /* 0x00 */
    ApeLevelDef *value;         /* 0x04 */
};

typedef struct ApeBinMap {
    unsigned short count;       /* 0x00 */
    unsigned short capacity;    /* 0x02 */
    char pad_04[0x0C];
    struct MapEntry *items;     /* 0x10 */
    int flags;                  /* 0x14 */
    int field_18;               /* 0x18 */
    int cursor;                 /* 0x1C */
} ApeBinMap;

extern ApeBinMap _11ApeLevelDef$s_levelDef;
extern void Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(ApeBinMap *self);
extern void Remove__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUi(ApeBinMap *self, const unsigned int *key);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void _$_11ApeLevelDef(ApeLevelDef *self, int flags);

static __inline__ void First(ApeBinMap *map)
{
    map->cursor = 0;
    Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(map);
}

static __inline__ int IsDone(ApeBinMap *map)
{
    return map->cursor >= map->count;
}

static __inline__ ApeLevelDef *Current(ApeBinMap *map)
{
    if (map->cursor < map->count) {
        Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(map);
        return map->items[map->cursor].value;
    }
    return 0;
}

static __inline__ void Next(ApeBinMap *map)
{
    if (map->cursor < map->count) {
        map->cursor++;
    }
}

static __inline__ void Clear(ApeBinMap *map)
{
    map->count = 0;
    map->cursor = 0;
}

void Reset__11ApeLevelDef(void)
{
    First(&_11ApeLevelDef$s_levelDef);
    while (!IsDone(&_11ApeLevelDef$s_levelDef)) {
        ApeLevelDef *def = Current(&_11ApeLevelDef$s_levelDef);
        unsigned int key = GenerateHash32__7ApeHashPCc(def->name);

        Next(&_11ApeLevelDef$s_levelDef);
        Remove__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUi(&_11ApeLevelDef$s_levelDef, &key);
        if (def != 0) {
            _$_11ApeLevelDef(def, 3);
        }
    }
    Clear(&_11ApeLevelDef$s_levelDef);
}
