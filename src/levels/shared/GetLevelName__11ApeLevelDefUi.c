/* GetLevelName__11ApeLevelDefUi -- 252 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the name of the level definition at a position in the sorted map, or 0
 * when there is none.
 */

typedef struct ApeLevelDef {
    char name[0x80];                        /* 0x00 */
} ApeLevelDef;

typedef struct LevelDefEntry {
    unsigned int key;                       /* 0x00 */
    ApeLevelDef *value;                     /* 0x04 */
} LevelDefEntry;

typedef struct LevelDefMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    LevelDefEntry *items;                   /* 0x10 */
    int flags;                              /* 0x14 */
    int f18;                                /* 0x18 */
    int current;                            /* 0x1C */
} LevelDefMap;

extern LevelDefMap _11ApeLevelDef$s_levelDef;

extern void Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(LevelDefMap *self);

static __inline__ void First(LevelDefMap *map)
{
    map->current = 0;
    Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(map);
}

static __inline__ int IsDone(LevelDefMap *map)
{
    return map->current >= map->count;
}

static __inline__ void Next(LevelDefMap *map)
{
    if (map->current < map->count) {
        map->current++;
    }
}

static __inline__ ApeLevelDef *Current(LevelDefMap *map)
{
    if (map->current >= map->count) {
        return 0;
    }
    Sort__t10ApeTBinMap2ZUiZP11ApeLevelDef(map);
    return map->items[map->current].value;
}

const char *GetLevelName__11ApeLevelDefUi(unsigned int index)
{
    unsigned int i = 0;
    const char *name = 0;

    for (First(&_11ApeLevelDef$s_levelDef); !IsDone(&_11ApeLevelDef$s_levelDef); Next(&_11ApeLevelDef$s_levelDef)) {
        if (index == i++) {
            ApeLevelDef *def = Current(&_11ApeLevelDef$s_levelDef);

            name = def->name;
            break;
        }
    }
    return name;
}
